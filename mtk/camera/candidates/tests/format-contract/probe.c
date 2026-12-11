#include <dlfcn.h>
#include <stdio.h>
#include <stddef.h>
#if __LP64__
#define INDEX_SUFFIX "m"
#else
#define INDEX_SUFFIX "j"
#endif
int main(int argc,char**argv){
 if(argc!=2)return 2;
 void*h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!h){puts(dlerror());return 1;}
 size_t(*count)(int)=(size_t(*)(int))dlsym(h,"_ZN5NSCam5Utils6Format15queryPlaneCountEi");
 size_t(*imagebits)(int)=(size_t(*)(int))dlsym(h,"_ZN5NSCam5Utils6Format22queryImageBitsPerPixelEi");
 size_t(*bits)(int,size_t)=(size_t(*)(int,size_t))dlsym(h,"_ZN5NSCam5Utils6Format22queryPlaneBitsPerPixelEi" INDEX_SUFFIX);
 size_t(*width)(int,size_t,size_t)=(size_t(*)(int,size_t,size_t))dlsym(h,"_ZN5NSCam5Utils6Format23queryPlaneWidthInPixelsEi" INDEX_SUFFIX INDEX_SUFFIX);
 size_t(*height)(int,size_t,size_t)=(size_t(*)(int,size_t,size_t))dlsym(h,"_ZN5NSCam5Utils6Format24queryPlaneHeightInPixelsEi" INDEX_SUFFIX INDEX_SUFFIX);
 int(*format)(const char*)=(int(*)(const char*))dlsym(h,"_ZN5NSCam5Utils6Format16queryImageFormatEPKc");
 if(!count||!imagebits||!bits||!width||!height||!format){puts("missing format API");return 1;}
 const int ids[]={1,2,3,4,5,0x10,0x11,0x14,0x20,0x21,0x22,0x101,0x102,0x103,0x104,0x105,0x106,0x107,0x108,0x109,0x10a,0x10b,0x10c,0x10d,0x10e,0x110,0x111,0x112,0x113,0x115,0x118,0x20203859,0x20363159,0x32315659};
 for(size_t i=0;i<sizeof(ids)/sizeof(ids[0]);i++){
  size_t n=count(ids[i]);printf("%x count=%zu bpp=%zu",ids[i],n,imagebits(ids[i]));
  for(size_t p=0;p<n;p++)printf(" p%zu=%zu/%zu/%zu",p,bits(ids[i],p),width(ids[i],p,1024),height(ids[i],p,16));puts("");
 }
 printf("jpeg-string=%x\n",format("jpeg"));dlclose(h);return 0;
}
