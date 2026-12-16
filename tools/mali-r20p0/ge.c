// The legacy C++ singleton in Nikel libgem queries SHIFT's public C API.
// Bionic statically initialized mutex storage is zero on both ABIs.
extern int gralloc_extra_query(const void *, unsigned, void *);
void *_ZN7android9SingletonINS_18GraphicBufferExtraEE9sInstanceE;
#ifdef __LP64__
long _ZN7android9SingletonINS_18GraphicBufferExtraEE5sLockE[5];
#else
int _ZN7android9SingletonINS_18GraphicBufferExtraEE5sLockE;
#endif
void _ZN7android18GraphicBufferExtraC1Ev(void **self) {
    *self = 0;
}
int _ZN7android18GraphicBufferExtra5queryEPK13native_handle29GRALLOC_EXTRA_ATTRIBUTE_QUERYPv(
        void *self, const void *handle, unsigned attribute, void *out) {
    (void)self;
    return gralloc_extra_query(handle, attribute, out);
}
