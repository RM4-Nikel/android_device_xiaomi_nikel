// Pie gralloc1 ABI. Keep ownership until EGL has released the image.
typedef unsigned long long Q;
struct Module {
  U tag, versions;
  P id, name, author;
  struct Methods { int (*open)(P,const char*,P*); } *methods;
};
struct Device {
  U tag, version;
  P module, reserved[12];
  int (*close)(P);
  P caps;
  P (*get)(P,int);
};
static void ref(P p) { (void)p; }
static struct {
  int magic,version;
  P reserved[4];
  void (*inc)(P),(*dec)(P);
  int width,height,stride,format,usage;
  __UINTPTR_TYPE__ layerCount;
  P padding;
  const int *handle;
  Q usage64;
  P tail[8-sizeof(Q)/sizeof(P)];
} window;
static struct Device *dev;
static int (*releaseHandle)(P,const int *);
#define GET(name,index,...) int (*name)(P,__VA_ARGS__)=dev->get(dev,index); if (!name) return index
#define RUN(op) do { int err=(op); if(err){printf(#op " returned %d\n",err);return err;} } while(0)
static int allocateLocal(void) {
  P so=dlopen("./hw/gralloc.mt6797.so",2);
  struct Module *m=so?dlsym(so,"HMI"):0;
  if (!m) return -1;
  printf("gralloc module %x\n",m->versions);
  P device=0;
  RUN(m->methods->open(m,"gralloc",&device));
  dev=device;
  GET(create,2,Q*);
  GET(destroy,3,Q);
  GET(consumer,4,Q,Q);
  GET(dimensions,5,Q,U,U);
  GET(format,6,Q,int);
  GET(producer,7,Q,Q);
  GET(stride,13,const int*,U*);
  GET(allocate,14,U,Q*,const int**);
  releaseHandle=dev->get(dev,16);
  if (!releaseHandle) return 16;
  Q desc;
  RUN(create(dev,&desc));
  RUN(consumer(dev,desc,0x100));
  RUN(producer(dev,desc,0x200));
  RUN(dimensions(dev,desc,128,128));
  RUN(format(dev,desc,1));
  RUN(allocate(dev,1,&desc,&window.handle));
  RUN(destroy(dev,desc));
  U pitch;
  RUN(stride(dev,window.handle,&pitch));
  window.layerCount=1;
  window.magic=0x5f626672;
  window.version=sizeof(window);
  window.inc=window.dec=ref;
  window.width=window.height=128;
  window.stride=pitch;
  window.format=1;
  window.usage=window.usage64=0x300;
  return 0;
}
