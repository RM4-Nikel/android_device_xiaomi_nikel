// Standalone Android 9 probe. No APK, EGL loader override or system
// installation. Minimal ABI declarations keep this build independent of
// platform-private C++ headers.
extern int fflush(void *);
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern char *dlerror(void);
extern int printf(const char *, ...);
extern int puts(const char *);
typedef void *P;
typedef unsigned U;
#define FN(r, n, ...)                   \
  r (*n)(__VA_ARGS__) = dlsym(lib, #n); \
  if (!n) {                             \
    puts(#n);                           \
    return 2;                           \
  }
#define CHECK(x)                                     \
  if (!(x)) {                                        \
    printf("failed " #x " EGL=%x\n", eglGetError()); \
    return 3;                                        \
  }
int main(int argc, char **argv) {
  if (argc != 2 && argc != 3) {
    puts("usage: probe LIBRARY [gralloc]");
    return 1;
  }
  P lib = dlopen(argv[1], 2);
  if (!lib) {
    puts(dlerror());
    return 2;
  }
  FN(P, eglGetDisplay, P)
  FN(U, eglInitialize, P, int *, int *)
  FN(U, eglGetError, void)
  FN(U, eglChooseConfig, P, const int *, P *, int, int *)
  FN(P, eglCreateContext, P, P, P, const int *)
  FN(P, eglCreatePbufferSurface, P, P, const int *)
  FN(U, eglMakeCurrent, P, P, P, P)
  FN(U, eglTerminate, P)
  FN(U, eglDestroySurface, P, P)
  FN(U, eglDestroyContext, P, P)
  FN(const char *, glGetString, U)
  FN(void, glClearColor, float, float, float, float)
  FN(void, glClear, U)
  FN(void, glFinish, void)
  FN(U, glGetError, void)
  FN(void, glReadPixels, int, int, int, int, U, U, P)
  P d = eglGetDisplay(0), cfg = 0;
  int major, minor, n;
  CHECK(d && eglInitialize(d, &major, &minor));
  int attr[] = {0x3033, 1, 0x3040, 4, 0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3038};
  CHECK(eglChooseConfig(d, attr, &cfg, 1, &n) && n == 1);
  int ctx[] = {0x3098, 2, 0x3038}, size[] = {0x3057, 128, 0x3056, 128, 0x3038};
  P c = eglCreateContext(d, cfg, 0, ctx);
  CHECK(c);
  P s = eglCreatePbufferSurface(d, cfg, size);
  CHECK(s);
  CHECK(eglMakeCurrent(d, s, s, c));
  printf("EGL %d.%d %s %s\n", major, minor, glGetString(0x1f01),
         glGetString(0x1f02));
  puts("EGL ready");
  fflush(0);

  P buffer = 0, image = 0;
  if (argc == 3) {
    P nw = dlopen("libnativewindow.so", 2);
    CHECK(nw);
    struct Description {
      U width, height, layers, format;
      unsigned long long usage;
      U stride, rfu;
      unsigned long long rfu1;
    };
    struct Description desc = {128, 128, 1, 1, 0x300};
    int (*alloc)(struct Description *, P *) =
        dlsym(nw, "AHardwareBuffer_allocate");
    P (*anb)
    (P) = dlsym(nw,
                "_ZN7android38AHardwareBuffer_to_"
                "ANativeWindowBufferEP15AHardwareBuffer");
    const int *(*handle)(P) = dlsym(nw, "AHardwareBuffer_getNativeHandle");
    CHECK(alloc && anb && handle && !alloc(&desc, &buffer));
    const int *h = handle(buffer);
    printf("gralloc: version=%d fds=%d ints=%d\n", h[0], h[1], h[2]);
    fflush(0);
    FN(P, eglCreateImageKHR, P, P, U, P, const int *)
    image = eglCreateImageKHR(d, 0, 0x3140, anb(buffer), 0);
    CHECK(image);
    puts("EGLImage imported");
    fflush(0);
    FN(void, glGenTextures, int, U *)
    FN(void, glBindTexture, U, U)
    FN(void, glEGLImageTargetTexture2DOES, U, P)
    FN(void, glGenFramebuffers, int, U *)
    FN(void, glBindFramebuffer, U, U)
    FN(void, glFramebufferTexture2D, U, U, U, U, int)
    FN(U, glCheckFramebufferStatus, U)
    U tex, fb;
    glGenTextures(1, &tex);
    glBindTexture(0xde1, tex);
    glEGLImageTargetTexture2DOES(0xde1, image);
    CHECK(!glGetError());
    glGenFramebuffers(1, &fb);
    glBindFramebuffer(0x8d40, fb);
    glFramebufferTexture2D(0x8d40, 0x8ce0, 0xde1, tex, 0);
    CHECK(glCheckFramebufferStatus(0x8d40) == 0x8cd5);
    puts("Framebuffer ready");
    fflush(0);
  }
  for (int i = 0; i < 32; i++) {
    unsigned char px[4] = {0};
    glClearColor(i & 1, 1 - (i & 1), 0, 1);
    glClear(0x4000);
    glFinish();
    glReadPixels(7, 7, 1, 1, 0x1908, 0x1401, px);
    U err = glGetError();
    if (err || px[0] != 255 * (i & 1) || px[1] != 255 * (1 - (i & 1)) ||
        px[2] != 0) {
      printf("frame=%d error=%x rgb=%u,%u,%u\n", i, err, px[0], px[1], px[2]);
      return 4;
    }
  }
  puts("readback finished");
  fflush(0);
  CHECK(eglMakeCurrent(d, 0, 0, 0));
  CHECK(eglDestroySurface(d, s));
  CHECK(eglDestroyContext(d, c));
  if (image) {
    FN(U, eglDestroyImageKHR, P, P)
    CHECK(eglDestroyImageKHR(d, image));
    void (*release)(P) =
        dlsym(dlopen("libnativewindow.so", 2), "AHardwareBuffer_release");
    CHECK(release);
    release(buffer);
  }
  CHECK(eglTerminate(d));
  puts("PASS 32 frames");
  return 0;
}
