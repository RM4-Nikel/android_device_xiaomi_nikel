/* Bounded little-endian MTK version-1 codec; Nikel CM13 adaptation. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef struct { unsigned char *data; size_t size, offset; bool valid; } gps_buffer;
static inline gps_buffer gps_buffer_init(void *data, size_t size) {
    gps_buffer b = {data, size, 0, true}; return b;
}
char get_byte(gps_buffer *b);
short get_short(gps_buffer *b);
int get_int(gps_buffer *b);
long long get_long(gps_buffer *b);
float get_float(gps_buffer *b);
double get_double(gps_buffer *b);
char *get_string(gps_buffer *b);
int get_binary(gps_buffer *b, void *out, size_t expected);
void put_byte(gps_buffer *b, char value);
void put_short(gps_buffer *b, short value);
void put_int(gps_buffer *b, int value);
void put_long(gps_buffer *b, long long value);
void put_float(gps_buffer *b, float value);
void put_double(gps_buffer *b, double value);
void put_string(gps_buffer *b, const char *value);
void put_binary(gps_buffer *b, const char *value, int len);
