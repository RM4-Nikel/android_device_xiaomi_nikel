#include <assert.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <sys/eventfd.h>
#include <string.h>
#include "hal2mnl_interface.h"
#include "nikel_gps_adapter.h"

unsigned char captured[16384];int captured_len,captured_calls;
int test_socket_fail=1,test_send_error;
int safe_sendto(const char *path,const char *data,int len) {
    if(test_send_error)return test_send_error;
    assert(!strcmp(path,"mtk_hal2mnl"));assert(len>0 && len<=16384);
    memcpy(captured,data,len);captured_len=len;captured_calls++;return len;
}
int socket_bind_udp(const char *name){assert(!strcmp(name,"mtk_mnl2hal"));return test_socket_fail?-EMFILE:eventfd(0,EFD_CLOEXEC|EFD_NONBLOCK);}
int safe_recvfrom(int fd,char *data,int len) {(void)fd;(void)data;(void)len;return -EAGAIN;}
const unsigned char *test_packet(void){return captured;}
int test_length(void){return captured_len;}
int test_calls(void){return captured_calls;}
static int callbacks;
static void sv(gnss_sv_info x) {assert(x.num_svs==256);callbacks++;}
static void loc(gps_location x) {assert(x.lat==12.5 && x.lng==-45.25);callbacks++;}
static void nav(gps_nav_msg x) {assert(x.data_length==40 && x.data[0]==42);callbacks++;}
static void meas(gps_data x) {assert(x.measurement_count==32);callbacks++;}
static void nmea(int64_t t,const char *s,int n){assert(t==1234 && n==3 && !memcmp(s,"abc",3));callbacks++;}
static void wake(void){callbacks++;}
static void u32(unsigned char *p,unsigned x){for(int i=0;i<4;i++)p[i]=x>>(i*8);}
static void header(unsigned char *p,int cmd){memset(p,0,16384);u32(p,1);u32(p+4,cmd);}
static void test_decode(void) {
    unsigned char p[16384];mnl2hal_interface h={.gps_sv=sv,.location=loc,.gps_navigation=nav,.gps_measurements=meas,.nmea=nmea,.request_wakelock=wake};
    header(p,103);u32(p+8,5124);u32(p+12,256);
    assert(!mnl2hal_decode(p,5136,&h));assert(callbacks==1);
    for(size_t n=0;n<5136;n++)assert(mnl2hal_decode(p,n,&h)<0);
    assert(callbacks==1);
    u32(p+12,257);assert(mnl2hal_decode(p,5136,&h)<0);
    u32(p+12,0xffffffff);assert(mnl2hal_decode(p,5136,&h)<0);
    u32(p+12,256);p[32]=2;assert(mnl2hal_decode(p,5136,&h)<0);p[32]=0;
    u32(p,2);assert(mnl2hal_decode(p,5136,&h)==-EPROTO);u32(p,1);
    u32(p+8,5125);assert(mnl2hal_decode(p,5136,&h)<0);
    header(p,101);u32(p+8,56);u32(p+12,1);double a=12.5,b=-45.25;
    memcpy(p+20,&a,8);memcpy(p+28,&b,8);assert(!mnl2hal_decode(p,68,&h));
    a=NAN;memcpy(p+20,&a,8);assert(mnl2hal_decode(p,68,&h)<0);
    for(int bytes=52;bytes<=56;bytes+=4){
        header(p,107);u32(p+8,bytes);p[12]=1;u32(p+20,40);p[bytes==52?24:28]=42;
        assert(!mnl2hal_decode(p,12+bytes,&h));u32(p+20,41);assert(mnl2hal_decode(p,12+bytes,&h)<0);
    }
    header(p,106);u32(p+8,7752);u32(p+12,32);assert(!mnl2hal_decode(p,7764,&h));
    u32(p+12,33);assert(mnl2hal_decode(p,7764,&h)<0);
    header(p,104);u32(p+8,1234);p[16]=1;u32(p+17,4);memcpy(p+21,"abc",4);u32(p+25,3);
    assert(!mnl2hal_decode(p,29,&h));p[24]='x';assert(mnl2hal_decode(p,29,&h)<0);p[24]=0;
    u32(p+25,5);assert(mnl2hal_decode(p,29,&h)<0);
    header(p,201);assert(!mnl2hal_decode(p,8,&h));assert(mnl2hal_decode(p,9,&h)<0);
    header(p,108);assert(mnl2hal_decode(p,8,&h)==-ENOTSUP);
    header(p,302);assert(mnl2hal_decode(p,8,&h)<0);
    header(p,1);assert(mnl2hal_decode(p,8,&h)==-ENOSYS);
    int before=callbacks;
    /* Deterministic malformed-frame stress: bounded decoder must not invoke
     * callbacks from arbitrary/truncated data, including length overflow. */
    unsigned state=0x12345678;
    for(int n=0;n<20000;n++) {
        size_t len=n%1000;
        for(size_t i=0;i<len;i++){state=state*1664525+1013904223;p[i]=state>>24;}
        if(len>=8){u32(p,1);u32(p+4,101+n%7);}
        assert(mnl2hal_decode(p,len,&h)<0);
    }
    assert(callbacks==before);
}
static void test_adapter(void) {
    gnss_sv_info x={0};GpsSvStatus out;
    x.num_svs=256;
    for(int i=0;i<256;i++)x.sv_list[i]=(gnss_sv){.prn=65+i%32,.snr=30,.elevation=45,.azimuth=100};
    x.sv_list[255]=(gnss_sv){.prn=32,.snr=40,.elevation=50,.azimuth=200,.has_ephemeris=1,.has_almanac=1,.used_in_fix=1};
    assert(nikel_convert_sv(&x,&out));assert(out.size==sizeof(out));assert(out.num_svs==GPS_MAX_SVS);
    assert(out.sv_list[0].prn==32 && out.sv_list[0].size==sizeof(GpsSvInfo));
    assert(out.used_in_fix_mask==0x80000000 && out.ephemeris_mask==0x80000000);
    x.num_svs=257;assert(!nikel_convert_sv(&x,&out));x.num_svs=-1;assert(!nikel_convert_sv(&x,&out));
    x.num_svs=2;x.sv_list[0].snr=NAN;x.sv_list[1].prn=0;assert(nikel_convert_sv(&x,&out) && !out.num_svs);
    x.num_svs=0;assert(nikel_convert_sv(&x,&out) && !out.num_svs && !out.used_in_fix_mask);
}
#ifndef NIKEL_NO_MAIN
int main(void){test_decode();test_adapter();puts("PASS legacy frames, malformed/truncated frames, 256-to-CM13 SV/mask adapter");return 0;}

#endif
