#include "hal2mnl_interface.h"
#include "mtk_lbs_utility.h"
#include "data_coder.h"
#include <errno.h>
#include <string.h>

#ifdef LOGD
#undef LOGD
#endif
#ifdef LOGW
#undef LOGW
#endif
#ifdef LOGE
#undef LOGE
#endif
#define LOG_TAG "hal2mnl"
#include <cutils/sockets.h>
#include <cutils/log.h>     /*logging in logcat*/
#define LOGD(...) ((void)0)
#define LOGW(fmt, arg ...) ALOGW("%s: " fmt, __FUNCTION__ , ##arg)
#define LOGE(fmt, arg ...) ALOGE("%s: " fmt, __FUNCTION__ , ##arg)

static int send_packet(const char *path, gps_buffer *b) {
    if (!b->valid) return -EMSGSIZE;
    int ret=safe_sendto(path,(const char*)b->data,(int)b->offset);
    return ret==(int)b->offset ? ret : (ret<0 ? ret : -EIO);
}

int hal2mnl_hal_reboot() {
    LOGD("hal2mnl_hal_reboot");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);
    put_int(&packet, HAL2MNL_HAL_REBOOT);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_init() {
    LOGD("hal2mnl_gps_init");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_INIT);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_start() {
    LOGD("hal2mnl_gps_start");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_START);

    return send_packet(MTK_HAL2MNL, &packet);
}
int hal2mnl_gps_stop() {
    LOGD("hal2mnl_gps_stop");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_STOP);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_cleanup() {
    LOGD("hal2mnl_gps_cleanup");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_CLEANUP);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_inject_time(int64_t time, int64_t time_reference, int uncertainty) {
    LOGD("hal2mnl_gps_inject_time  time=%llu time_reference=%llu uncertainty=%d",
        time, time_reference, uncertainty);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_INJECT_TIME);
    put_long(&packet, time);
    put_long(&packet, time_reference);
    put_int(&packet, uncertainty);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_inject_location(double lat, double lng, float acc) {
    LOGD("hal2mnl_gps_inject_location  lat,lng %f,%f acc=%f", lat, lng, acc);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_INJECT_LOCATION);
    put_double(&packet, lat);
    put_double(&packet, lng);
    put_float(&packet, acc);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_delete_aiding_data(int flags) {
    LOGD("hal2mnl_gps_delete_aiding_data  flag=0x%x", flags);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_DELETE_AIDING_DATA);
    put_int(&packet, flags);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_gps_set_position_mode(gps_pos_mode mode, gps_pos_recurrence recurrence,
    int min_interval, int preferred_acc, int preferred_time) {
    LOGD("hal2mnl_gps_set_position_mode  mode=%d recurrence=%d min_interval=%d preferred_acc=%d preferred_time=%d",
        mode, recurrence, min_interval, preferred_acc, preferred_time);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_SET_POSITION_MODE);
    put_int(&packet, mode);
    put_int(&packet, recurrence);
    put_int(&packet, min_interval);
    put_int(&packet, preferred_acc);
    put_int(&packet, preferred_time);


    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_data_conn_open(const char* apn) {
    LOGD("hal2mnl_data_conn_open  apn=[%s]", apn);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_DATA_CONN_OPEN);
    put_string(&packet, apn);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_data_conn_open_with_apn_ip_type(const char* apn, apn_ip_type ip_type) {
    LOGD("hal2mnl_data_conn_open_with_apn_ip_type  apn=[%s] ip_type=%d",
        apn, ip_type);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_DATA_CONN_OPEN_WITH_APN_IP_TYPE);
    put_string(&packet, apn);
    put_int(&packet, ip_type);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_data_conn_closed() {
    LOGD("hal2mnl_data_conn_closed");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_DATA_CONN_CLOSED);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_data_conn_failed() {
    LOGD("hal2mnl_data_conn_failed");
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_DATA_CONN_FAILED);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_set_server(agps_type type, const char* hostname, int port) {
    LOGD("hal2mnl_set_server  type=%d hostname=[%s] port=%d",
        type, hostname, port);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_SET_SERVER);
    put_int(&packet, type);
    put_string(&packet, hostname);
    put_int(&packet, port);

    return send_packet(MTK_HAL2MNL, &packet);
    return 0;
}

int hal2mnl_set_ref_location(cell_type type, int mcc, int mnc, int lac, int cid) {
    LOGD("hal2mnl_set_ref_location  type=%d mcc=%d mnc=%d lac=%d cid=%d",
        type, mcc, mnc, lac, cid);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_SET_REF_LOCATION);
    put_int(&packet, type);
    put_int(&packet, mcc);
    put_int(&packet, mnc);
    put_int(&packet, lac);
    put_int(&packet, cid);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_set_id(agps_id_type type, const char* setid) {
    LOGD("hal2mnl_set_id  type=%d setid=[%s]", type, setid);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_SET_ID);
    put_int(&packet, type);
    put_string(&packet, setid);

    return send_packet(MTK_HAL2MNL, &packet);
}


int hal2mnl_ni_message(char* msg, int len) {
    LOGD("hal2mnl_ni_message  len=%d", len);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_NI_MESSAGE);
    put_binary(&packet, msg, len);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_ni_respond(int notif_id, ni_user_response_type user_response) {
    LOGD("hal2mnl_ni_respond  notif_id=%d user_response=%d",
        notif_id, user_response);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_NI_RESPOND);
    put_int(&packet, notif_id);
    put_int(&packet, user_response);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_update_network_state(int connected, network_type type, int roaming,
    const char* extra_info) {
    LOGD("hal2mnl_update_network_state  connected=%d type=%d roaming=%d extra_info=[%s]",
        connected, type, roaming, extra_info);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_UPDATE_NETWORK_STATE);
    put_int(&packet, connected);
    put_int(&packet, type);
    put_int(&packet, roaming);
    put_string(&packet, extra_info);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_update_network_availability(int available, const char* apn) {
    LOGD("hal2mnl_update_network_availability  available=%d apn=[%s]",
        available, apn);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_UPDATE_NETWORK_AVAILABILITY);
    put_int(&packet, available);
    put_string(&packet, apn);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_set_gps_measurement(bool enabled) {
    LOGD("hal2mnl_set_gps_measurement  enabled=%d", enabled);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_MEASUREMENT);
    put_int(&packet, enabled);

    return send_packet(MTK_HAL2MNL, &packet);
}

int hal2mnl_set_gps_navigation(bool enabled) {
    LOGD("hal2mnl_set_gps_navigation   enabled=%d", enabled);
    char buff[HAL_MNL_BUFF_SIZE] = {0};
    gps_buffer packet = gps_buffer_init(buff, sizeof(buff));
    put_int(&packet, HAL_MNL_INTERFACE_VERSION);

    put_int(&packet, HAL2MNL_GPS_NAVIGATION);
    put_int(&packet, enabled);

    return send_packet(MTK_HAL2MNL, &packet);
}


int create_mnl2hal_fd(void) { return socket_bind_udp(MTK_MNL2HAL); }
