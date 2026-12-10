#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
static int readable(uintptr_t p,size_t n){char line[256],mode[8];unsigned long a,b;FILE*f=fopen("/proc/self/maps","r");if(!f)return 0;while(fgets(line,sizeof(line),f)){if(sscanf(line,"%lx-%lx %4s",&a,&b,mode)==3&&mode[0]=='r'&&p>=a&&p<=b&&n<=b-p){fclose(f);return 1;}}fclose(f);return 0;}
int main(void){void*h=dlopen("libcameracustom.so",RTLD_NOW|RTLD_LOCAL);if(!h){puts(dlerror());return 1;}int ids[]={1,2,4};for(int i=0;i<3;i++){char symbol[128];snprintf(symbol,sizeof(symbol),"_Z10getAEParamILN11NSIspTuning12ESensorDev_TE%dEERK12AE_PARAMETERv",ids[i]);void*(*get)(void)=(void*(*)(void))dlsym(h,symbol);if(!get){puts(dlerror());return 2;}unsigned char*p=get();uintptr_t ev=0;size_t off=sizeof(void*)==4?288:304;if(!readable((uintptr_t)p,off+sizeof(ev)))return 3;memcpy(&ev,p+off,sizeof(ev));if(!readable(ev,12)){printf("FAIL sensor=%d EV offset=%zu pointer=%lx\n",ids[i],off,(unsigned long)ev);return 4;}unsigned int v[3];memcpy(v,(void*)ev,sizeof(v));printf("PASS sensor=%d EV offset=%zu initial=%u,%u,%u\n",ids[i],off,v[0],v[1],v[2]);}dlclose(h);return 0;}
