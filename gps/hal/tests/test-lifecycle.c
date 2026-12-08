/* Exercise the actual public CM13 HAL and worker adapters with mock transport.
 * create_thread does not start a receiver and no GPS hardware is touched. */
#define NIKEL_NO_MAIN
#include "test-contract.c"
#include "gpshal.h"
#include "../src/gpshal_worker.c"
#include <sys/epoll.h>
#include <unistd.h>
#include <stdarg.h>
extern struct hw_module_t HAL_MODULE_INFO_SYM;
static int threads,fixes,satellites,measurements,navigation,agps_events;
void tag_log(int type,const char *tag,const char *fmt,...){(void)type;(void)tag;(void)fmt;}
int epoll_add_fd(int ep,int fd){struct epoll_event ev={.events=EPOLLIN};ev.data.fd=fd;return epoll_ctl(ep,EPOLL_CTL_ADD,fd,&ev);}
static pthread_t make_thread(const char *name,void(*entry)(void*),void *arg){(void)name;(void)entry;(void)arg;threads++;return (pthread_t)1;}
static void fix_cb(GpsLocation *x){assert(x->size==sizeof(*x));assert(x->latitude==12.5);fixes++;}
static void status_cb(GpsStatus *x){assert(x->size==sizeof(*x));}
static void sv_cb(GpsSvStatus *x){assert(x->size==sizeof(*x));assert(x->num_svs==1);assert(x->used_in_fix_mask==1);satellites++;}
static void meas_cb(GpsData *x){assert(x->size==sizeof(*x));assert(x->measurement_count==1);assert(x->measurements[0].size==sizeof(GpsMeasurement));measurements++;}
static void nav_cb(GpsNavigationMessage *x){assert(x->size==sizeof(*x));assert(x->data_length==40 && x->data[0]==42);navigation++;}
static void agps_cb(AGpsStatus *x){assert(x->size==sizeof(*x));assert(x->addr.ss_family==AF_INET);assert(x->ipaddr==0x12345678);agps_events++;}
int main(void){
    struct hw_device_t *dev=NULL;assert(HAL_MODULE_INFO_SYM.methods->open(&HAL_MODULE_INFO_SYM,"wrong",&dev)<0);
    assert(!HAL_MODULE_INFO_SYM.methods->open(&HAL_MODULE_INFO_SYM,"gps",&dev));
    struct gps_device_t *gps=(struct gps_device_t*)dev;const GpsInterface *api=gps->get_gps_interface(gps);
    assert(api && api->size==sizeof(*api) && !api->get_extension(NULL) && !api->get_extension("unsupported"));
    assert(api->init(NULL)<0);
    GpsCallbacks cb={.size=sizeof(cb),.location_cb=fix_cb,.status_cb=status_cb,.sv_status_cb=sv_cb,.create_thread_cb=make_thread};
    assert(api->init(&cb)<0 && threads==0);assert(g_gpshal_ctx.fd_mnl2hal==-1 && g_gpshal_ctx.fd_worker_epoll==-1);
    test_socket_fail=0;assert(!api->init(&cb) && threads==1);assert(!api->start());
    memset(&cb,0,sizeof(cb)); /* HAL owns a copy, not this caller's storage. */
    gps_location loc={.lat=12.5};update_location(loc);assert(fixes==1);
    gnss_sv_info sv={.num_svs=1};sv.sv_list[0]=(gnss_sv){.prn=1,.snr=40,.elevation=45,.azimuth=90,.used_in_fix=1};
    update_gps_sv(sv);assert(satellites==1);
    const GpsMeasurementInterface *mi=api->get_extension(GPS_MEASUREMENT_INTERFACE);
    GpsMeasurementCallbacks mc={.size=sizeof(mc),.measurement_callback=meas_cb};assert(!mi->init(&mc));memset(&mc,0,sizeof(mc));
    gps_data md={.measurement_count=1};update_gps_measurements(md);assert(measurements==1);
    mi->close();update_gps_measurements(md);assert(measurements==1);
    const GpsNavigationMessageInterface *ni=api->get_extension(GPS_NAVIGATION_MESSAGE_INTERFACE);
    GpsNavigationMessageCallbacks nc={.size=sizeof(nc),.navigation_message_callback=nav_cb};assert(!ni->init(&nc));
    gps_nav_msg nm={.data_length=40};nm.data[0]=42;update_gps_navigation(nm);assert(navigation==1);
    ni->close();update_gps_navigation(nm);assert(navigation==1);
    const AGpsInterface *ai=api->get_extension(AGPS_INTERFACE);AGpsCallbacks ac={.status_cb=agps_cb};ai->init(&ac);memset(&ac,0,sizeof(ac));
    struct sockaddr_storage addr={0};struct sockaddr_in *v4=(struct sockaddr_in*)&addr;v4->sin_family=AF_INET;v4->sin_addr.s_addr=0x12345678;
    request_data_conn(&addr);assert(agps_events==1);
    assert(!api->stop());api->cleanup();update_location(loc);assert(fixes==1);
    test_send_error=-ENOENT;assert(api->start()<0);test_send_error=0;
    update_mnld_reboot();assert(g_gpshal_ctx.gps_state==GPSHAL_STATE_START);update_location(loc);assert(fixes==2);
    cb=(GpsCallbacks){.size=sizeof(cb),.location_cb=fix_cb,.status_cb=status_cb,.sv_status_cb=sv_cb,.create_thread_cb=make_thread};
    assert(!api->init(&cb) && threads==1);assert(!api->start() && !api->stop());api->cleanup();
    close(g_gpshal_ctx.fd_mnl2hal);close(g_gpshal_ctx.fd_worker_epoll);
    puts("PASS real CM13 HAL open/init failure retry, copied callbacks, start/stop/re-init, daemon reboot replay and optional callback cancellation");return 0;
}
