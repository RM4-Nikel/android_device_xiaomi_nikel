#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string>

// Native stock msensor/rawdata is exactly three signed board-oriented nT axes.
static inline bool nikel_parse_yas537(const char* data,size_t size,float out[3]) {
    if(!size || size>128)return false;
    std::string text(data,size);
    if(text.find('\0')!=std::string::npos)return false;
    const char* p=text.c_str();int32_t values[3];
    for(int i=0;i<3;++i){
        while(isspace((unsigned char)*p))++p;
        errno=0;char* end=NULL;long long value=strtoll(p,&end,10);
        if(end==p || errno==ERANGE || value<INT32_MIN || value>INT32_MAX ||
            (*end && !isspace((unsigned char)*end)))return false;
        values[i]=(int32_t)value;p=end;
    }
    while(isspace((unsigned char)*p))++p;
    if(*p)return false;
    for(int i=0;i<3;++i)out[i]=values[i]*0.001f;
    return true;
}
