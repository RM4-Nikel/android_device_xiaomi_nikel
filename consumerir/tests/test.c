#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <hardware/consumerir.h>
static int opens,closes,ioctls,writes,allocs,frees,fail_alloc,fail_open,fail_ioctl,fail_write,partial;
static unsigned carrier;static size_t recorded;static uint32_t bitmap[62500];
static void *ir_calloc(size_t n,size_t s){if(fail_alloc)return NULL;allocs++;return calloc(n,s);}
static void ir_free(void *p){if(p)frees++;free(p);}
static int ir_open(const char *path,int flags,...){assert(!strcmp(path,"/dev/irtx"));assert(flags&O_CLOEXEC);opens++;if(fail_open){errno=EACCES;return -1;}return 42;}
static int ir_close(int fd){assert(fd==42);closes++;return 0;}
static int ir_ioctl(int fd,unsigned long req,...){assert(fd==42);assert(req==_IOW('R',0,unsigned int));ioctls++;va_list ap;va_start(ap,req);carrier=*va_arg(ap,unsigned*);va_end(ap);if(fail_ioctl){errno=EPERM;return -1;}return 0;}
static ssize_t ir_write(int fd,const void *p,size_t n){assert(fd==42);assert(n<=sizeof(bitmap));writes++;recorded=n;memcpy(bitmap,p,n);if(fail_write){errno=EIO;return -1;}return partial?(ssize_t)n-1:(ssize_t)n;}
#define calloc(...) ir_calloc(__VA_ARGS__)
#define free(...) ir_free(__VA_ARGS__)
#define open(...) ir_open(__VA_ARGS__)
#define close(...) ir_close(__VA_ARGS__)
#define ioctl(...) ir_ioctl(__VA_ARGS__)
#define write(...) ir_write(__VA_ARGS__)
#include "../consumerir.c"
#undef calloc
#undef free
#undef open
#undef close
#undef ioctl
#undef write
int main(void){
    const hw_module_t *module=&HAL_MODULE_INFO_SYM.common;hw_device_t *common=NULL;
    assert(open_ir(NULL,CONSUMERIR_TRANSMITTER,&common)==-EINVAL);
    assert(open_ir(module,NULL,&common)==-EINVAL);assert(open_ir(module,"wrong",&common)==-EINVAL);
    fail_alloc=1;assert(open_ir(module,CONSUMERIR_TRANSMITTER,&common)==-ENOMEM);fail_alloc=0;
    assert(!open_ir(module,CONSUMERIR_TRANSMITTER,&common));consumerir_device_t *d=(consumerir_device_t*)common;
    assert(d->get_num_carrier_freqs(d)==6);consumerir_freq_range_t ranges[6]={0};
    assert(d->get_carrier_freqs(d,6,ranges)==6);assert(ranges[3].min==38000 && ranges[3].max==38000);
    assert(d->get_carrier_freqs(d,1,ranges)==1);assert(d->get_carrier_freqs(d,0,NULL)==0);assert(d->get_carrier_freqs(d,1,NULL)==-EINVAL);
    int pattern[]={1,1,30,1,33};assert(!d->transmit(d,38000,pattern,5));assert(carrier==38000 && recorded==12);
    assert(bitmap[0]==UINT32_C(0xfffffffd) && bitmap[1]==UINT32_C(0xfffffffe) && bitmap[2]==3);
    int p32[]={32};assert(!d->transmit(d,38000,p32,1));assert(recorded==4 && bitmap[0]==UINT32_MAX);
    int p33[]={33};assert(!d->transmit(d,38000,p33,1));assert(recorded==8 && bitmap[0]==UINT32_MAX && bitmap[1]==1);
    int previous=opens;int bad[]={0},negative[]={-1},overflow[]={2147483647,2147483647};
    assert(d->transmit(d,0,p32,1)==-EINVAL);assert(d->transmit(d,-1,p32,1)==-EINVAL);assert(d->transmit(d,38000,NULL,1)==-EINVAL);
    assert(d->transmit(d,38000,p32,0)==-EINVAL);assert(d->transmit(d,38000,bad,1)==-EINVAL);assert(d->transmit(d,38000,negative,1)==-EINVAL);
    assert(d->transmit(d,38000,overflow,2)==-EINVAL);assert(opens==previous);
    fail_alloc=1;assert(d->transmit(d,38000,p32,1)==-ENOMEM);fail_alloc=0;assert(opens==previous);
    fail_open=1;assert(d->transmit(d,38000,p32,1)==-EACCES);fail_open=0;
    int prior_writes=writes;fail_ioctl=1;assert(d->transmit(d,38000,p32,1)==-EPERM);fail_ioctl=0;assert(writes==prior_writes);
    fail_write=1;assert(d->transmit(d,38000,p32,1)==-EIO);fail_write=0;
    partial=1;prior_writes=writes;assert(d->transmit(d,38000,p32,1)==-EIO);partial=0;assert(writes==prior_writes+1);
    int limit[]={2000000};assert(!d->transmit(d,38000,limit,1));assert(recorded==250000 && bitmap[62499]==UINT32_MAX);
    int beyond[]={2000001};assert(d->transmit(d,38000,beyond,1)==-EINVAL);
    assert(closes==opens-1);assert(!common->close(common));assert(allocs==frees);
    puts("PASS IR API, golden waveform/bit31/padding, length bounds, allocation/open/ioctl/write/partial-write errors and cleanup");return 0;
}
