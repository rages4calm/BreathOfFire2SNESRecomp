#ifndef BOF2_TOUCH_H
#define BOF2_TOUCH_H
/* The game's half of the Android touch controls (src/bof2_touch.c). No-ops on every other system. */
#include <stdint.h>
#ifdef __ANDROID__
void Bof2TouchOnMachineReady(void);
void Bof2TouchAfterFrame(void);
uint32_t Bof2TouchActions(void);   /* 0x1000 Field guide, 0x2000 Change party: SnesInputSeat's bits, not the packed word's */
#else
#if BOF2_TEST_TOOLS
extern uint32_t g_bof2_test_touch;   /* bof2_testtools.c: a tap in the touch panel, without a phone */
static inline uint32_t Bof2TouchActions(void) { return g_bof2_test_touch; }
#else
static inline uint32_t Bof2TouchActions(void) { return 0; }
#endif
static inline void Bof2TouchOnMachineReady(void) {}
static inline void Bof2TouchAfterFrame(void) {}
#endif
#endif
