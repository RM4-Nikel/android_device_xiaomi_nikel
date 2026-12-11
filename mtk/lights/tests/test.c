#include <assert.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
static char last_path[256], last_value[64];
static int writes;
static int fake_open(const char *p, int flags, ...) { (void)flags; strcpy(last_path,p); return 10; }
static ssize_t fake_write(int fd, const void *b, size_t n) { (void)fd; assert(n<sizeof(last_value)); memcpy(last_value,b,n);last_value[n]=0; writes++;return n; }
static int fake_close(int fd) { (void)fd;return 0; }
static int fake_access(const char *p,int mode) { (void)mode;return strstr(p,"jogball") ? -1 : 0; }
#define open fake_open
#define write fake_write
#define close fake_close
#define access fake_access
#include "lights.c"
int main(void) {
 struct light_state_t s = {.color=0xffffffff};
 assert(rgb_to_brightness(&s)==255); s.color=0;assert(rgb_to_brightness(&s)==0);
 assert(blink_red(10,0,0)==0);assert(strcmp(last_value,"10\n")==0);
 int n=writes;assert(blink_red(90,0,0)==0);assert(writes>n);assert(strcmp(last_value,"90\n")==0);
 assert(blink_red(90,100,200)==0);n=writes;
 assert(blink_red(90,300,400)==0);assert(writes>n);assert(strcmp(last_path,RED_DELAY_ON_FILE)==0);assert(strcmp(last_value,"300\n")==0);
 assert(blink_red(0,0,0)==0);assert(strcmp(last_value,"0\n")==0);
 struct light_state_t rgb = {.color=0x000000ff};
 set_speaker_light_locked(NULL,&rgb);
 assert(strcmp(last_path,BLUE_LED_FILE)==0);assert(strcmp(last_value,"255\n")==0);
 rgb.color=0x00ff0000;set_speaker_light_locked(NULL,&rgb);
 assert(strcmp(last_path,RED_LED_FILE)==0);assert(strcmp(last_value,"255\n")==0);
 rgb.color=0x00ff8000;set_speaker_light_locked(NULL,&rgb);
 assert(strcmp(last_path,YELLOW_LED_FILE)==0);assert(strcmp(last_value,"255\n")==0);
 rgb.color=0;set_speaker_light_locked(NULL,&rgb);assert(strcmp(last_value,"0\n")==0);
 /* Battery survives screen-on; notification wins only with screen-off. */
 struct light_state_t battery = {.color=0xff00ff00};
 struct light_state_t notification = {.color=0xffff0000,
     .flashMode=LIGHT_FLASH_TIMED,.flashOnMS=500,.flashOffMS=1000};
 struct light_state_t display = {.color=0xff808080};
 g_backlight=128;
 set_light_battery(NULL,&battery);
 set_light_notifications(NULL,&notification);
 assert(strcmp(last_path,GREEN_LED_FILE)==0);assert(strcmp(last_value,"255\n")==0);
 display.color=0;set_light_backlight(NULL,&display);
 assert(strcmp(last_path,RED_DELAY_ON_FILE)==0);assert(strcmp(last_value,"500\n")==0);
 display.color=0xff808080;set_light_backlight(NULL,&display);
 assert(strcmp(last_path,GREEN_LED_FILE)==0);assert(strcmp(last_value,"255\n")==0);
 battery.color=0;set_light_battery(NULL,&battery);
 assert(strcmp(last_value,"0\n")==0);
 display.color=0;set_light_backlight(NULL,&display);
 assert(strcmp(last_path,RED_DELAY_ON_FILE)==0);
 notification.color=0;set_light_notifications(NULL,&notification);
 assert(strcmp(last_value,"0\n")==0);
 g_backlight=128;
 struct hw_device_t *dev=NULL;
 assert(open_lights(&HAL_MODULE_INFO_SYM,"unsupported",&dev)==-EINVAL);
 assert(open_lights(&HAL_MODULE_INFO_SYM,LIGHT_ID_BACKLIGHT,&dev)==0);
 s.color=0xff808080;assert(((struct light_device_t*)dev)->set_light((struct light_device_t*)dev,&s)==0);
 assert(strcmp(last_value,"128\n")==0);assert(dev->close(dev)==0);
 return 0;
}
