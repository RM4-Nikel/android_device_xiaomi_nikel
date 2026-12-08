/* Nikel stock version-1 packet decoder. Reject malformed frames before callbacks. */
#include "hal2mnl_interface.h"
#include "data_coder.h"
#include "mtk_lbs_utility.h"
#include <errno.h>
#include <string.h>
#include <math.h>

_Static_assert(sizeof(gps_location)==56, "Nikel location wire ABI");
_Static_assert(sizeof(gnss_sv)==20, "Nikel SV wire ABI");
_Static_assert(sizeof(gnss_sv_info)==5124, "Nikel SV list wire ABI");
_Static_assert(sizeof(gps_measurement)==240, "Nikel measurement wire ABI");
_Static_assert(sizeof(gps_clock)==64, "Nikel clock wire ABI");
_Static_assert(sizeof(gps_data)==7752, "Nikel measurement list wire ABI");

#define DONE(b) ((b).valid && (b).offset==(b).size)
#define DISPATCH(b, fn, ...) do { \
    if(!DONE(b))return -EBADMSG; \
    if(!h->fn)return -ENOSYS; \
    h->fn(__VA_ARGS__);return 0; \
} while(0)

int mnl2hal_decode(void *data,size_t len,mnl2hal_interface *h) {
    if(!data || !h || len<8 || len>HAL_MNL_BUFF_SIZE)return -EBADMSG;
    gps_buffer b=gps_buffer_init(data,len);
    int version=get_int(&b),cmd=get_int(&b);
    if(version!=HAL_MNL_INTERFACE_VERSION)return -EPROTO;
    switch(cmd) {
    case MNL2HAL_MNLD_REBOOT: DISPATCH(b,mnld_reboot);
    case MNL2HAL_LOCATION: {
        gps_location x={0};get_binary(&b,&x,sizeof(x));
        if ((x.flags&~31) ||
            ((x.flags&1) && (!isfinite(x.lat)||!isfinite(x.lng)||fabs(x.lat)>90||fabs(x.lng)>180)) ||
            ((x.flags&2) && !isfinite(x.alt)) ||
            ((x.flags&4) && (!isfinite(x.speed)||x.speed<0)) ||
            ((x.flags&8) && (!isfinite(x.bearing)||x.bearing<0||x.bearing>360)) ||
            ((x.flags&16) && (!isfinite(x.accuracy)||x.accuracy<0)))return -EBADMSG;
        DISPATCH(b,location,x);
    }
    case MNL2HAL_GPS_STATUS: {
        gps_status x=0;get_binary(&b,&x,sizeof(x));
        if(x<0 || x>4)return -EBADMSG;
        DISPATCH(b,gps_status,x);
    }
    case MNL2HAL_GPS_SV: {
        gnss_sv_info x={0};get_binary(&b,&x,sizeof(x));
        if(x.num_svs<0 || x.num_svs>GNSS_MAX_SVS)return -EBADMSG;
        for(int i=0;i<x.num_svs;i++)if(x.sv_list[i].has_ephemeris>1 ||
            x.sv_list[i].has_almanac>1 || x.sv_list[i].used_in_fix>1)return -EBADMSG;
        DISPATCH(b,gps_sv,x);
    }
    case MNL2HAL_NMEA: {
        int64_t ts=get_long(&b);char *s=get_string(&b);int n=get_int(&b);
        if(!b.valid || !s || n<0 || (size_t)n>strlen(s))return -EBADMSG;
        DISPATCH(b,nmea,ts,s,n);
    }
    case MNL2HAL_GPS_CAPABILITIES: {
        gps_capabilites x=0;get_binary(&b,&x,sizeof(x));DISPATCH(b,gps_capabilities,x);
    }
    case MNL2HAL_GPS_MEASUREMENTS: {
        gps_data x={0};get_binary(&b,&x,sizeof(x));
        if(x.measurement_count>GPS_MAX_MEASUREMENT)return -EBADMSG;
        for(unsigned i=0;i<x.measurement_count;i++)if(x.measurements[i].used_in_fix>1)return -EBADMSG;
        DISPATCH(b,gps_measurements,x);
    }
    case MNL2HAL_GPS_NAVIGATION: {
        /* Legacy daemon is ARM32; accept the known 52-byte layout and the
         * 56-byte ARM64 layout, converting size_t/data offsets explicitly. */
        int bytes=get_int(&b);gps_nav_msg x={0};
        if((bytes!=52 && bytes!=56) || !b.valid || b.size-b.offset!=(size_t)bytes)return -EBADMSG;
        x.prn=get_byte(&b);x.type=get_byte(&b);x.status=get_short(&b);
        x.message_id=get_short(&b);x.submessage_id=get_short(&b);
        uint64_t count=bytes==56?(uint64_t)get_long(&b):(uint32_t)get_int(&b);
        if(count>sizeof(x.data))return -EBADMSG;
        x.data_length=(size_t)count;
        memcpy(x.data,b.data+b.offset,sizeof(x.data));b.offset+=sizeof(x.data);
        DISPATCH(b,gps_navigation,x);
    }
    case MNL2HAL_REQUEST_WAKELOCK: DISPATCH(b,request_wakelock);
    case MNL2HAL_RELEASE_WAKELOCK: DISPATCH(b,release_wakelock);
    case MNL2HAL_REQUEST_UTC_TIME: DISPATCH(b,request_utc_time);
    case MNL2HAL_REQUEST_DATA_CONN: {
        struct sockaddr_storage addr={0};get_binary(&b,&addr,sizeof(addr));
        DISPATCH(b,request_data_conn,&addr);
    }
    case MNL2HAL_RELEASE_DATA_CONN: DISPATCH(b,release_data_conn);
    case MNL2HAL_REQUEST_NI_NOTIFY: {
        int id=get_int(&b),type=get_int(&b);char *who=get_string(&b),*text=get_string(&b);
        int enc1=get_int(&b),enc2=get_int(&b);
        if(!b.valid || (who&&strlen(who)>=256) || (text&&strlen(text)>=2048))return -EBADMSG;
        DISPATCH(b,request_ni_notify,id,type,who,text,enc1,enc2);
    }
    case MNL2HAL_REQUEST_SET_ID: {int flags=get_int(&b);DISPATCH(b,request_set_id,flags);}
    case MNL2HAL_REQUEST_REF_LOC: {int flags=get_int(&b);DISPATCH(b,request_ref_loc,flags);}
    default: return -ENOTSUP; /* New Android GNSS extensions are not advertised. */
    }
}

int mnl2hal_hdlr(int fd,mnl2hal_interface *h) {
    unsigned char data[HAL_MNL_BUFF_SIZE];
    int n=safe_recvfrom(fd,(char*)data,sizeof(data));
    return n>0 ? mnl2hal_decode(data,(size_t)n,h) : -EIO;
}
