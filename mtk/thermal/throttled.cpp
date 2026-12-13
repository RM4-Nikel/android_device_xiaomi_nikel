#define LOG_TAG "nikel-throttled"
#include "throttle_protocol.h"
#include <cutils/sockets.h>
#include <log/log.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <chrono>
#include <sstream>
#include <string>
#include <vector>

// A reserved HTB handle and filter priority keep this helper's rules distinct.
static constexpr const char* kRoot = "4e4b:";
static constexpr const char* kPriority = "21071";
static std::chrono::steady_clock::time_point requestDeadline;

static int tc(const std::vector<std::string>& arguments, std::string* output = nullptr) {
    std::vector<std::string> words = {"/system/bin/tc"};
    words.insert(words.end(), arguments.begin(), arguments.end());
    std::vector<char*> argv;
    for (auto& word : words) argv.push_back(&word[0]);
    argv.push_back(nullptr);
    int pipefd[2];
    if (pipe2(pipefd, O_CLOEXEC)) return -errno;
    pid_t child = fork();
    if (child < 0) { int error = errno; close(pipefd[0]); close(pipefd[1]); return -error; }
    if (child == 0) {
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) < 0 || dup2(pipefd[1], STDERR_FILENO) < 0) _exit(126);
        close(pipefd[1]);
        execv(argv[0], argv.data());
        _exit(127);
    }
    close(pipefd[1]);
    std::string response;
    int failure = 0;
    auto deadline = requestDeadline;
    for (;;) {
        auto left = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - std::chrono::steady_clock::now()).count();
        if (left <= 0) { failure = -ETIMEDOUT; break; }
        pollfd pfd = {pipefd[0], POLLIN, 0};
        int ready = poll(&pfd, 1, left);
        if (ready < 0 && errno == EINTR) continue;
        if (ready < 0) { failure = -errno; break; }
        if (ready == 0) { failure = -ETIMEDOUT; break; }
        char buffer[2048];
        ssize_t n = TEMP_FAILURE_RETRY(read(pipefd[0], buffer, sizeof(buffer)));
        if (n == 0) break;
        if (n < 0) { failure = -errno; break; }
        response.append(buffer, n);
        if (response.size() > 65536) { failure = -EOVERFLOW; break; }
    }
    close(pipefd[0]);
    if (failure) kill(child, SIGKILL);
    int status;
    if (TEMP_FAILURE_RETRY(waitpid(child, &status, 0)) != child) return -errno;
    if (failure) return failure;
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        ALOGE("tc failed: %s", response.c_str());
        return -EIO;
    }
    if (output) *output = response;
    return 0;
}

struct QdiscState { bool ownedRoot = false; bool otherRoot = false; bool ingress = false; };
static int inspect(const std::string& iface, QdiscState* state) {
    std::string output;
    int result = tc({"qdisc", "show", "dev", iface}, &output);
    if (result) return result;
    std::istringstream lines(output);
    std::string line;
    while (std::getline(lines, line)) {
        std::istringstream fields(line);
        std::string marker, kind, handle, field;
        fields >> marker >> kind >> handle;
        if (marker != "qdisc") continue;
        if (kind == "ingress") state->ingress = true;
        while (fields >> field) {
            if (field != "root") continue;
            if (handle == kRoot && kind == "htb") state->ownedRoot = true;
            else if (handle != "0:") state->otherRoot = true;
        }
    }
    return 0;
}

static int resetOwned(const std::string& iface, const QdiscState& state) {
    int result;
    if (state.ownedRoot && (result = tc({"qdisc", "del", "dev", iface, "root"}))) return result;
    if (state.ingress) {
        std::string output;
        result = tc({"filter", "show", "dev", iface, "parent", "ffff:"}, &output);
        if (result) return result;
        std::istringstream fields(output);
        std::string previous, word;
        bool present = false;
        while (fields >> word) { if (previous == "pref" && word == kPriority) present = true; previous = word; }
        if (present) return tc({"filter", "del", "dev", iface, "parent", "ffff:", "protocol", "all", "prio", kPriority});
    }
    return 0;
}

static int apply(const NikelThrottleRequest& request) {
    requestDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    if (!validThrottleRequest(request)) return -EINVAL;
    if (!if_nametoindex(request.iface)) return -ENODEV;
    std::string iface(request.iface);
    QdiscState state;
    int result = inspect(iface, &state);
    if (result) return result;
    if (request.txKbps > 0 && state.otherRoot) return -EBUSY;
    result = resetOwned(iface, state);
    if (result) return result;
    if (request.txKbps > 0) {
        result = tc({"qdisc", "add", "dev", iface, "root", "handle", kRoot, "htb", "default", "1", "r2q", "1000"});
        if (!result) result = tc({"class", "add", "dev", iface, "parent", kRoot,
                "classid", "4e4b:1", "htb", "rate", std::to_string(request.txKbps)+"kbit"});
    }
    if (!result && request.rxKbps > 0) {
        if (!state.ingress) result = tc({"qdisc", "add", "dev", iface, "ingress"});
        if (!result) result = tc({"filter", "add", "dev", iface, "parent", "ffff:",
                "protocol", "all", "prio", kPriority, "u32", "match", "u32", "0", "0",
                "police", "rate", std::to_string(request.rxKbps)+"kbit", "burst", "64k", "drop", "flowid", ":1"});
    }
    if (result) {
        requestDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(1);
        QdiscState current;
        if (!inspect(iface, &current)) resetOwned(iface, current);
    }
    return result;
}

int main() {
    int server = android_get_control_socket("nikel_throttle");
    if (server < 0 || listen(server, 4)) return 1;
    for (;;) {
        int client = TEMP_FAILURE_RETRY(accept4(server, nullptr, nullptr, SOCK_CLOEXEC));
        if (client < 0) { ALOGE("accept failed: %s", strerror(errno)); return 1; }
        ucred peer = {};
        socklen_t length = sizeof(peer);
        int32_t result = -EACCES;
        timeval timeout = {2, 0};
        if (!getsockopt(client, SOL_SOCKET, SO_PEERCRED, &peer, &length) &&
            (peer.uid == 1000 || peer.uid == 0) &&
            !setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout))) {
            NikelThrottleRequest request = {};
            ssize_t n = TEMP_FAILURE_RETRY(recv(client, &request, sizeof(request), MSG_WAITALL));
            result = n == sizeof(request) ? apply(request) : -EPROTO;
        }
        TEMP_FAILURE_RETRY(send(client, &result, sizeof(result), MSG_NOSIGNAL));
        close(client);
    }
}
