#include "mtk_lbs_utility.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/un.h>
int main(void) {
    char name[64];snprintf(name,sizeof(name),"nikel-gps-host-test-%d",getpid());
    struct sockaddr_un addr={.sun_family=AF_UNIX};memcpy(addr.sun_path+1,name,strlen(name));
    int server=socket(AF_UNIX,SOCK_DGRAM|SOCK_CLOEXEC,0);assert(server>=0);
    /* Independent oracle: the 2019 stock binary passes addrlen=110, NOT a
     * trimmed abstract name. The trailing zero bytes are part of its name. */
    assert(sizeof(addr)==110);assert(!bind(server,(struct sockaddr*)&addr,110));
    const char payload[]={1,0,0,0,101,0,0,0};
    assert(safe_sendto(name,payload,sizeof(payload))==sizeof(payload));
    char buf[128];assert(recv(server,buf,sizeof(buf),0)==sizeof(payload));assert(!memcmp(buf,payload,sizeof(payload)));
    assert(socket_bind_udp(name)==-EADDRINUSE);close(server);
    server=socket_bind_udp(name);assert(server>=0);
    assert(fcntl(server,F_GETFD)&FD_CLOEXEC);assert(fcntl(server,F_GETFL)&O_NONBLOCK);
    struct sockaddr_un actual;socklen_t n=sizeof(actual);assert(!getsockname(server,(struct sockaddr*)&actual,&n));
    assert(n==110 && !memcmp(&actual,&addr,110));
    assert(safe_recvfrom(server,buf,sizeof(buf))==-EAGAIN);
    assert(safe_sendto(name,buf,100)==100);assert(safe_recvfrom(server,buf,20)==-EMSGSIZE);
    assert(safe_sendto(name,payload,sizeof(payload))==sizeof(payload));
    assert(safe_recvfrom(server,buf,sizeof(buf))==sizeof(payload));assert(!memcmp(buf,payload,sizeof(payload)));
    char too_long[200];memset(too_long,'x',sizeof(too_long));too_long[199]=0;
    assert(socket_bind_udp(too_long)==-EINVAL);assert(safe_sendto(name,NULL,10)==-EINVAL);
    close(server);puts("PASS stock full-length abstract sockets, close-on-exec/nonblocking FDs, oversized datagram rejection");return 0;
}
