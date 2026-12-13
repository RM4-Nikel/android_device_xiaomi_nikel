// SPDX-License-Identifier: Apache-2.0
// Pie has no MTK VoiceUnlock AudioFlinger protocol. Explicitly reject this
// optional legacy feature, without returning fake audio data, timing or success.
#include <errno.h>
#include <stdint.h>
extern "C" {
bool voice_instance() __asm__("_ZN7android11AudioSystem24getVoiceUnlockDLInstanceEv");
bool voice_instance() { return false; }
int voice_latency() __asm__("_ZN7android11AudioSystem23GetVoiceUnlockDLLatencyEv");
int voice_latency() { return -ENOSYS; }
int voice_src(unsigned int, unsigned int) __asm__("_ZN7android11AudioSystem17SetVoiceUnlockSRCEjj");
int voice_src(unsigned int, unsigned int) { return -ENOSYS; }
bool voice_start() __asm__("_ZN7android11AudioSystem18startVoiceUnlockDLEv");
bool voice_start() { return false; }
int voice_read(void*, uint32_t, void*) __asm__("_ZN7android11AudioSystem15ReadRefFromRingEPvjS1_");
int voice_read(void*, uint32_t, void*) { return -ENOSYS; }
int voice_time(void*) __asm__("_ZN7android11AudioSystem20GetVoiceUnlockULTimeEPv");
int voice_time(void*) { return -ENOSYS; }
void voice_free() __asm__("_ZN7android11AudioSystem25freeVoiceUnlockDLInstanceEv");
void voice_free() {  }
bool voice_stop() __asm__("_ZN7android11AudioSystem17stopVoiceUnlockDLEv");
bool voice_stop() { return false; }
}
