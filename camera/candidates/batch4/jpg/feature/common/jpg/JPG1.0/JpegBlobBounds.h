#ifndef NIKEL_JPEG_BLOB_BOUNDS_H
#define NIKEL_JPEG_BLOB_BOUNDS_H
#include <stddef.h>

// camera3_jpeg_blob lives at the end of the destination, outside the payload.
static inline bool nikelJpegBlobFits(size_t capacity, size_t footer,
        size_t exif, size_t thumbnail, size_t image) {
    if (capacity < footer) return false;
    size_t available = capacity - footer;
    if (exif > available) return false;
    available -= exif;
    if (thumbnail > available) return false;
    return image <= available - thumbnail;
}
#endif
