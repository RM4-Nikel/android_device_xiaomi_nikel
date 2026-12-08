/* Nikel adaptation of the MTK version-1 data coder. No native struct casts. */
#include "data_coder.h"
#include <string.h>
#include <limits.h>
static bool room(gps_buffer *b, size_t n) {
    if (!b->valid || n > b->size - b->offset) { b->valid=false; return false; }
    return true;
}
static uint64_t read_le(gps_buffer *b, size_t n) {
    uint64_t v=0;
    if (room(b,n)) for (size_t i=0;i<n;i++) v |= (uint64_t)b->data[b->offset++] << (8*i);
    return v;
}
static void write_le(gps_buffer *b, uint64_t v, size_t n) {
    if (room(b,n)) for (size_t i=0;i<n;i++) b->data[b->offset++] = v >> (8*i);
}
char get_byte(gps_buffer *b) { return (char)read_le(b,1); }
short get_short(gps_buffer *b) { return (short)read_le(b,2); }
int get_int(gps_buffer *b) { return (int)read_le(b,4); }
long long get_long(gps_buffer *b) { return (long long)read_le(b,8); }
float get_float(gps_buffer *b) { uint32_t u=read_le(b,4); float v; memcpy(&v,&u,4); return v; }
double get_double(gps_buffer *b) { uint64_t u=read_le(b,8); double v; memcpy(&v,&u,8); return v; }
char *get_string(gps_buffer *b) {
    int present=(unsigned char)get_byte(b);
    if (!b->valid || present==0) return NULL;
    if (present!=1) { b->valid=false; return NULL; }
    int len=get_int(b);
    if (len<=0 || !room(b,(size_t)len)) { b->valid=false; return NULL; }
    char *p=(char*)b->data+b->offset;
    if (p[len-1]!=0 || memchr(p,0,(size_t)len-1)) { b->valid=false; return NULL; }
    b->offset+=len; return p;
}
int get_binary(gps_buffer *b, void *out, size_t expected) {
    int len=get_int(b);
    if (len<0 || (size_t)len!=expected || !room(b,expected)) { b->valid=false; return -1; }
    memcpy(out,b->data+b->offset,expected); b->offset+=expected; return len;
}
void put_byte(gps_buffer *b,char v) { write_le(b,(unsigned char)v,1); }
void put_short(gps_buffer *b,short v) { write_le(b,(uint16_t)v,2); }
void put_int(gps_buffer *b,int v) { write_le(b,(uint32_t)v,4); }
void put_long(gps_buffer *b,long long v) { write_le(b,(uint64_t)v,8); }
void put_float(gps_buffer *b,float v) { uint32_t u;memcpy(&u,&v,4);write_le(b,u,4); }
void put_double(gps_buffer *b,double v) { uint64_t u;memcpy(&u,&v,8);write_le(b,u,8); }
void put_string(gps_buffer *b,const char *v) {
    if (!v) { put_byte(b,0); return; }
    size_t len=strnlen(v,b->size)+1;
    if (len>b->size || len>INT_MAX) { b->valid=false; return; }
    put_byte(b,1);put_int(b,(int)len);
    if (room(b,len)) { memcpy(b->data+b->offset,v,len);b->offset+=len; }
}
void put_binary(gps_buffer *b,const char *v,int len) {
    if (len<0 || (len && !v)) { b->valid=false; return; }
    put_int(b,len);
    if (room(b,(size_t)len)) { if(len)memcpy(b->data+b->offset,v,len);b->offset+=len; }
}
