// Only SHIFT HWC imports nkctl. Other ioctl clients use the native ABI.
typedef unsigned uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
#include "abi.h"
extern int ioctl(int, unsigned, void *);
extern int *__errno(void);
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#define OFF(T, field) __builtin_offsetof(T,field)
#define IO(n,T) (0x40004f00U | (sizeof(T)<<16) | (n))
_Static_assert(sizeof(disp_caps_info)==60,"SHIFT caps");
#ifdef __LP64__
_Static_assert(sizeof(disp_session_input_config)==0x5b0,"SHIFT inputs");
_Static_assert(sizeof(disp_session_output_config)==0x58,"SHIFT output");
#endif
static void input(old_input_config *o, const disp_input_config *s) {
    memcpy(o,s,OFF(disp_input_config,src_fence_fd));
    memcpy(&o->src_color_key,&s->src_color_key,
           OFF(old_input_config,connected_type)+1-OFF(old_input_config,src_color_key));
}
static void output(old_output_config *o,const disp_output_config *s) {
    memcpy(o,s,OFF(disp_output_config,src_fence_fd));
    o->frm_sequence=s->frm_sequence;
}
static int invalid(void) { *__errno()=22; return -1; }
int nkctl(int fd,unsigned cmd,void *arg) {
    unsigned i;
    switch(cmd) {
    case 0x40544fd0: {
        // SHIFT reads refresh at byte 52 and connection at 56.
        disp_session_info info={0};
        info.session_id=*(unsigned *)arg;
        int r=ioctl(fd,IO(208,disp_session_info),&info);
        if (r<0) return r;
        memcpy(arg,&info,52);
        ((unsigned *)arg)[13]=info.vsyncFPS;
        memcpy((unsigned *)arg+14,&info.isConnected,28);
        return r;
    }
    case IO(219,disp_caps_info): {
        disp_caps_info c={0};
        int r=ioctl(fd,0x40184fda,&c);
        if (r<0) return r;
        // Nikel does not accept extended layers or kernel-side fence waits.
        c.disp_feature &= DISP_FEATURE_TIME_SHARING;
        *(disp_caps_info *)arg=c;
        return r;
    }
    case IO(217,disp_present_fence): return ioctl(fd,IO(216,disp_present_fence),arg);
    case IO(218,unsigned): return ioctl(fd,IO(217,unsigned),arg);
    case IO(206,disp_session_input_config): {
        disp_session_input_config *s=arg;
        old_session_input_config o={0};
        if (s->config_layer_num>8) return invalid();
        o.setter=s->setter; o.session_id=s->session_id;
        o.config_layer_num=s->config_layer_num;
        for(i=0;i<o.config_layer_num;i++) input(&o.config[i],&s->config[i]);
        return ioctl(fd,IO(206,old_session_input_config),&o);
    }
    case IO(207,disp_session_output_config): {
        disp_session_output_config *s=arg;
        old_session_output_config o={0};
        o.session_id=s->session_id;
        output(&o.config,&s->config);
        return ioctl(fd,IO(207,old_session_output_config),&o);
    }
    // Both kernels encode session_output_config but take a full frame.
    case IO(221,disp_session_output_config): {
        struct disp_frame_cfg_t *s=arg;
        struct old_frame_cfg_t o={0};
        if (s->input_layer_num>8 || s->const_layer_num>1) return invalid();
        o.setter=s->setter; o.session_id=s->session_id;
        o.input_layer_num=s->input_layer_num;
        for(i=0;i<o.input_layer_num;i++) input(&o.input_cfg[i],&s->input_cfg[i]);
        o.overlap_layer_num=s->overlap_layer_num;
        o.const_layer_num=s->const_layer_num;
        if (o.const_layer_num) input(o.const_layer,s->const_layer);
        o.output_en=s->output_en;
        if (o.output_en) output(&o.output_cfg,&s->output_cfg);
        o.mode=s->mode; o.present_fence_idx=s->present_fence_idx;
        o.tigger_mode=s->tigger_mode; o.user=s->user;
        return ioctl(fd,IO(220,old_session_output_config),&o);
    }
    default:
        if ((cmd&0xff00)==0x4f00 && (cmd&255)>=215) return invalid();
        return ioctl(fd,cmd,arg);
    }
}
