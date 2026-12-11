/* Copyright Statement:
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein
 * is confidential and proprietary to MediaTek Inc. and/or its licensors.
 * Without the prior written permission of MediaTek inc. and/or its licensors,
 * any reproduction, modification, use or disclosure of MediaTek Software,
 * and information contained herein, in whole or in part, shall be strictly prohibited.
 *
 * MediaTek Inc. (C) 2016. All rights reserved.
 *
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("MEDIATEK SOFTWARE")
 * RECEIVED FROM MEDIATEK AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER ON
 * AN "AS-IS" BASIS ONLY. MEDIATEK EXPRESSLY DISCLAIMS ANY AND ALL WARRANTIES,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR NONINFRINGEMENT.
 * NEITHER DOES MEDIATEK PROVIDE ANY WARRANTY WHATSOEVER WITH RESPECT TO THE
 * SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY, INCORPORATED IN, OR
 * SUPPLIED WITH THE MEDIATEK SOFTWARE, AND RECEIVER AGREES TO LOOK ONLY TO SUCH
 * THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO. RECEIVER EXPRESSLY ACKNOWLEDGES
 * THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES
 * CONTAINED IN MEDIATEK SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK
 * SOFTWARE RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK'S ENTIRE AND
 * CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE RELEASED HEREUNDER WILL BE,
 * AT MEDIATEK'S OPTION, TO REVISE OR REPLACE THE MEDIATEK SOFTWARE AT ISSUE,
 * OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE CHARGE PAID BY RECEIVER TO
 * MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
 *
 * The following software/firmware and/or related documentation ("MediaTek Software")
 * have been modified by MediaTek Inc. All revisions are subject to any receiver's
 * applicable license agreements with MediaTek Inc.
 */
#include "gpshal.h"
#include "hal2mnl_interface.h"
#include "mtk_lbs_utility.h"
#include <sys/epoll.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

gpshal_context_t g_gpshal_ctx={.fd_mnl2hal=-1,.fd_worker_epoll=-1,
    .mutex_gps_state_intent=PTHREAD_MUTEX_INITIALIZER,
    .gps_state_intent=GPSHAL_STATE_UNKNOWN,.gps_state=GPSHAL_STATE_UNKNOWN};
static pthread_mutex_t resources=PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t commands=PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t callback_lock=PTHREAD_MUTEX_INITIALIZER;
static gpshal_callback_snapshot_t callbacks;

const char *gpshal_state_to_string(gpshal_state s) {
    static const char *names[]={"UNKNOWN","RESOURCE","CLEANUP","INIT","STOP","START"};
    return s>=0 && s<=GPSHAL_STATE_START?names[s]:"INVALID";
}
void gpshal_get_callbacks(gpshal_callback_snapshot_t *out) {
    pthread_mutex_lock(&callback_lock);*out=callbacks;pthread_mutex_unlock(&callback_lock);
}
int gpshal_save_callback(int kind,const void *src,size_t bytes) {
    void *dest;size_t expected;
    switch(kind) {
    case 0: dest=&callbacks.gps;expected=sizeof(callbacks.gps);break;
    case 1: dest=&callbacks.agps;expected=sizeof(callbacks.agps);break;
    case 2: dest=&callbacks.ni;expected=sizeof(callbacks.ni);break;
    case 3: dest=&callbacks.ril;expected=sizeof(callbacks.ril);break;
    case 4: dest=&callbacks.meas;expected=sizeof(callbacks.meas);break;
    case 5: dest=&callbacks.nav;expected=sizeof(callbacks.nav);break;
    default:return -EINVAL;
    }
    if(bytes!=expected)return -EINVAL;
    pthread_mutex_lock(&callback_lock);
    if(src)memcpy(dest,src,bytes);else memset(dest,0,bytes);
    pthread_mutex_unlock(&callback_lock);return 0;
}
gpshal_state gpshal_get_state_intent(void) {
    pthread_mutex_lock(&g_gpshal_ctx.mutex_gps_state_intent);
    gpshal_state s=g_gpshal_ctx.gps_state_intent;
    pthread_mutex_unlock(&g_gpshal_ctx.mutex_gps_state_intent);return s;
}
void gpshal_set_gps_state_intent(gpshal_state s) {
    pthread_mutex_lock(&g_gpshal_ctx.mutex_gps_state_intent);
    g_gpshal_ctx.gps_state_intent=s;
    pthread_mutex_unlock(&g_gpshal_ctx.mutex_gps_state_intent);
}
int gpshal_gpscbs_save(GpsCallbacks *src) {
    if(!src || src->size!=sizeof(*src) || !src->create_thread_cb || !src->location_cb || !src->status_cb)return -EINVAL;
    pthread_mutex_lock(&resources);
    if(g_gpshal_ctx.thd_worker) {gpshal_save_callback(0,src,sizeof(*src));pthread_mutex_unlock(&resources);return 0;}
    gpshal_save_callback(0,src,sizeof(*src));
    int error=-EIO;
    int fd=create_mnl2hal_fd();if(fd<0){error=fd;goto fail;}
    g_gpshal_ctx.fd_mnl2hal=fd;
    fd=epoll_create1(EPOLL_CLOEXEC);if(fd<0){error=-errno;goto fail;}
    g_gpshal_ctx.fd_worker_epoll=fd;
    if(epoll_add_fd(fd,g_gpshal_ctx.fd_mnl2hal)<0){error=-errno;goto fail;}
    g_gpshal_ctx.thd_worker=src->create_thread_cb("nikel_gps_worker",gpshal_worker_thread,NULL);
    if(!g_gpshal_ctx.thd_worker)goto fail;
    pthread_mutex_lock(&commands);g_gpshal_ctx.gps_state=GPSHAL_STATE_RESOURCE;pthread_mutex_unlock(&commands);
    pthread_mutex_unlock(&resources);
    if(src->set_capabilities_cb)src->set_capabilities_cb(GPS_CAPABILITY_SCHEDULING|GPS_CAPABILITY_MEASUREMENTS|GPS_CAPABILITY_NAV_MESSAGES);
    return 0;
fail:
    if(g_gpshal_ctx.fd_worker_epoll>=0)close(g_gpshal_ctx.fd_worker_epoll);
    if(g_gpshal_ctx.fd_mnl2hal>=0)close(g_gpshal_ctx.fd_mnl2hal);
    g_gpshal_ctx.fd_worker_epoll=g_gpshal_ctx.fd_mnl2hal=-1;
    pthread_mutex_unlock(&resources);return error;
}
static int transition(int (*send)(void),gpshal_state s) {
    pthread_mutex_lock(&commands);
    gpshal_state intent=gpshal_get_state_intent();
    bool stale=(s==GPSHAL_STATE_START && intent!=GPSHAL_STATE_START) ||
               (s==GPSHAL_STATE_STOP && intent!=GPSHAL_STATE_STOP) ||
               (s==GPSHAL_STATE_CLEANUP && intent!=GPSHAL_STATE_CLEANUP);
    int result=stale?-ECANCELED:(g_gpshal_ctx.gps_state>=GPSHAL_STATE_RESOURCE?send():-ENODEV);
    if(result>=0)g_gpshal_ctx.gps_state=s;
    pthread_mutex_unlock(&commands);return result<0?result:0;
}
int gpshal2mnl_gps_init(void){return transition(hal2mnl_gps_init,GPSHAL_STATE_INIT);}
int gpshal2mnl_gps_start(void){return transition(hal2mnl_gps_start,GPSHAL_STATE_START);}
int gpshal2mnl_gps_stop(void){return transition(hal2mnl_gps_stop,GPSHAL_STATE_STOP);}
int gpshal2mnl_gps_cleanup(void){return transition(hal2mnl_gps_cleanup,GPSHAL_STATE_CLEANUP);}
