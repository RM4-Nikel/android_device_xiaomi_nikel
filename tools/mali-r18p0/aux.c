// MTK gralloc_extra.h: GRALLOC_EXTRA_GET_FORMAT, avoid Sony private handle
// offsets.
extern int gralloc_extra_query(const void *, int, void *);
int GpuAuxIsUIPQFormat(const void *handle) {
  int format = 0;
  return handle && gralloc_extra_query(handle, 15, &format) == 0 &&
         format >= 1 && format <= 4;
}
