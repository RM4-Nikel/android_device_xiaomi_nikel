/* Nikel adaptation of MTK local datagram transport. Keep stock abstract-name size. */
#include "mtk_lbs_utility.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/epoll.h>
#include <cutils/log.h>

void tag_log(int type,const char *tag,const char *fmt,...) {
    (void)type;char msg[1024];va_list ap;va_start(ap,fmt);
    vsnprintf(msg,sizeof(msg),fmt,ap);va_end(ap);
    ALOGE("%s: %s",tag,msg);
}
void msleep(int ms) { if(ms>0)usleep((unsigned)ms*1000); }
time_t get_tick(void) { struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return -1;return t.tv_sec*1000+t.tv_nsec/1000000; }
time_t get_time_in_millisecond(void) { struct timespec t;if(clock_gettime(CLOCK_REALTIME,&t))return -1;return t.tv_sec*1000+t.tv_nsec/1000000; }
int epoll_add_fd2(int epfd,int fd,uint32_t events) {
    struct epoll_event ev={0};ev.data.fd=fd;ev.events=events;return epoll_ctl(epfd,EPOLL_CTL_ADD,fd,&ev);
}
int epoll_add_fd(int epfd,int fd) { return epoll_add_fd2(epfd,fd,EPOLLIN); }
int epoll_del_fd(int epfd,int fd) { return epoll_ctl(epfd,EPOLL_CTL_DEL,fd,NULL); }
int epoll_mod_fd(int epfd,int fd,uint32_t events) {
    struct epoll_event ev={0};ev.data.fd=fd;ev.events=events;return epoll_ctl(epfd,EPOLL_CTL_MOD,fd,&ev);
}
int socket_set_blocking(int fd,int blocking) {
    int f=fcntl(fd,F_GETFL);return f<0?-1:fcntl(fd,F_SETFL,blocking?(f&~O_NONBLOCK):(f|O_NONBLOCK));
}
static int address(const char *name,struct sockaddr_un *addr) {
    if(!name || strlen(name)>sizeof(addr->sun_path)-2)return -EINVAL;
    memset(addr,0,sizeof(*addr));addr->sun_family=AF_UNIX;
    memcpy(addr->sun_path+1,name,strlen(name));
    /* Stock sends sizeof(sockaddr_un), including trailing zero bytes. Using
     * offsetof+strlen here names a DIFFERENT Linux abstract socket. */
    return 0;
}
int socket_bind_udp(const char *name) {
    struct sockaddr_un addr;int err=address(name,&addr);if(err)return err;
    int fd=socket(AF_UNIX,SOCK_DGRAM|SOCK_CLOEXEC|SOCK_NONBLOCK,0);if(fd<0)return -errno;
    if(bind(fd,(struct sockaddr*)&addr,sizeof(addr))) {err=-errno;close(fd);return err;}
    return fd;
}
int safe_sendto(const char *name,const char *data,int len) {
    struct sockaddr_un addr;int err=address(name,&addr);if(err)return err;
    if(!data || len<=0 || len>16384)return -EINVAL;
    int fd=socket(AF_UNIX,SOCK_DGRAM|SOCK_CLOEXEC|SOCK_NONBLOCK,0);if(fd<0)return -errno;
    int result=-EIO;
    for(int retry=0;retry<11;retry++) {
        ssize_t n=sendto(fd,data,(size_t)len,0,(struct sockaddr*)&addr,sizeof(addr));
        if(n>=0) {result=(int)n;break;}
        result=-errno;
        if(errno==EINTR)continue;
        if(errno!=EAGAIN && errno!=EWOULDBLOCK)break;
        usleep(100000);
    }
    close(fd);return result;
}
int safe_recvfrom(int fd,char *data,int len) {
    if(!data || len<=0)return -EINVAL;
    struct iovec vec={data,(size_t)len};struct msghdr msg={0};msg.msg_iov=&vec;msg.msg_iovlen=1;
    ssize_t n;
    do {n=recvmsg(fd,&msg,MSG_DONTWAIT|MSG_TRUNC);} while(n<0 && errno==EINTR);
    if(n<0)return -errno;
    if(n>len || (msg.msg_flags&MSG_TRUNC))return -EMSGSIZE;
    return (int)n;
}
