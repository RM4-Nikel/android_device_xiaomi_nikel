/*
 * Copyright (C) 2013 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#define LOG_TAG "NikelConsumerIr"
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <hardware/consumerir.h>

#define IRTX_IOC_SET_CARRIER_FREQ _IOW('R',0,unsigned int)
#define NIKEL_IR_MAX_US UINT64_C(2000000)
static pthread_mutex_t transmit_lock=PTHREAD_MUTEX_INITIALIZER;
static const consumerir_freq_range_t frequencies[]={
    {30000,30000},{33000,33000},{36000,36000},
    {38000,38000},{40000,40000},{56000,56000}
};

/* MTK PWM consumes a little-endian u32 bitmap, LSB first, one bit per us.
 * Pad the final word with spaces and let the kernel disable the emitter. */
static int consumerir_transmit(consumerir_device_t *dev,int frequency,
        const int *pattern,int count) {
    (void)dev;
    if(!pattern || count<=0 || count>2000000 || frequency<30000 || frequency>56000)return -EINVAL;
    uint64_t total=0;
    for(int i=0;i<count;i++) {
        if(pattern[i]<=0)return -EINVAL;
        total+=(unsigned)pattern[i];
        if(total>NIKEL_IR_MAX_US)return -EINVAL;
    }
    size_t words=(size_t)((total+31)/32),bytes=words*sizeof(uint32_t);
    uint32_t *wave=calloc(words,sizeof(*wave));if(!wave)return -ENOMEM;
    size_t offset=0;
    for(int i=0;i<count;i++) {
        size_t end=offset+(unsigned)pattern[i];
        if(!(i&1))for(size_t bit=offset;bit<end;bit++)
            wave[bit/32]|=UINT32_C(1)<<(bit%32);
        offset=end;
    }
    pthread_mutex_lock(&transmit_lock);
    int result=0,fd=open("/dev/irtx",O_RDWR|O_CLOEXEC);
    if(fd<0) {result=-errno;goto done;}
    unsigned int carrier=(unsigned)frequency;
    if(ioctl(fd,IRTX_IOC_SET_CARRIER_FREQ,&carrier)<0) {result=-errno;goto close_fd;}
    /* Do not retry a partial transfer: it may already have emitted a command. */
    ssize_t written=write(fd,wave,bytes);
    if(written<0)result=-errno;
    else if((size_t)written!=bytes)result=-EIO;
close_fd:
    close(fd);
done:
    pthread_mutex_unlock(&transmit_lock);free(wave);return result;
}
static int get_num_frequencies(consumerir_device_t *dev) {
    (void)dev;return sizeof(frequencies)/sizeof(frequencies[0]);
}
static int get_frequencies(consumerir_device_t *dev,size_t len,consumerir_freq_range_t *out) {
    (void)dev;if(len && !out)return -EINVAL;
    size_t n=sizeof(frequencies)/sizeof(frequencies[0]);if(len<n)n=len;
    if(n)memcpy(out,frequencies,n*sizeof(*out));
    return (int)n;
}
static int close_ir(hw_device_t *dev) {if(!dev)return -EINVAL;free(dev);return 0;}
static int open_ir(const hw_module_t *module,const char *name,hw_device_t **out) {
    if(!module || !name || !out || strcmp(name,CONSUMERIR_TRANSMITTER))return -EINVAL;
    consumerir_device_t *dev=calloc(1,sizeof(*dev));if(!dev)return -ENOMEM;
    dev->common.tag=HARDWARE_DEVICE_TAG;dev->common.module=(hw_module_t*)module;dev->common.close=close_ir;
    dev->transmit=consumerir_transmit;dev->get_num_carrier_freqs=get_num_frequencies;dev->get_carrier_freqs=get_frequencies;
    *out=&dev->common;return 0;
}
static hw_module_methods_t methods={.open=open_ir};
consumerir_module_t HAL_MODULE_INFO_SYM={.common={
    .tag=HARDWARE_MODULE_TAG,.module_api_version=CONSUMERIR_MODULE_API_VERSION_1_0,
    .hal_api_version=HARDWARE_HAL_API_VERSION,.id=CONSUMERIR_HARDWARE_MODULE_ID,
    .name="Nikel ALPS consumer IR",.author="MediaTek / Nikel",.methods=&methods
}};
