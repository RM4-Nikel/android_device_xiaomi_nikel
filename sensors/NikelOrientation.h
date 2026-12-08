#pragma once
#include <math.h>
#include <stdint.h>

// Android SensorManager rotation-matrix convention: East, North, Up rows.
// Outputs legacy azimuth/pitch/roll in degrees; magnetic north, no declination.
static inline bool nikel_orientation(const float a[3],int64_t accTime,
        const float b[3],int64_t now,float out[3]) {
    if(accTime<=0 || now<accTime || now-accTime>250000000LL)return false;
    float an=0,bn=0;
    for(int i=0;i<3;++i){if(!isfinite(a[i]) || !isfinite(b[i]))return false;an+=a[i]*a[i];bn+=b[i]*b[i];}
    // Reject free fall, strong linear acceleration and degenerate field data.
    if(an<36 || an>196 || bn<1 || bn>1000000)return false;
    float up[3];float inv=1.0f/sqrtf(an);
    for(int i=0;i<3;++i)up[i]=a[i]*inv;
    float east[3]={b[1]*up[2]-b[2]*up[1],b[2]*up[0]-b[0]*up[2],b[0]*up[1]-b[1]*up[0]};
    float en=sqrtf(east[0]*east[0]+east[1]*east[1]+east[2]*east[2]);
    if(en<0.1f)return false;
    for(int i=0;i<3;++i)east[i]/=en;
    float northY=up[2]*east[0]-up[0]*east[2];
    const float deg=180.0f/3.14159265358979323846f;
    float yaw=atan2f(east[1],northY)*deg;
    if(yaw<0)yaw+=360.0f;
    if(yaw>=360.0f)yaw-=360.0f;
    float uy=fmaxf(-1.0f,fminf(1.0f,up[1]));
    out[0]=yaw;out[1]=asinf(-uy)*deg;out[2]=atan2f(-up[0],up[2])*deg;
    return true;
}
