/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/tarpad01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/g_alias.h"
#include "mh1/types.h"

typedef struct TARPAD {
    u8 x0[6];
    u8 x6;
    u8 x7;
    u32 bits;
    u8 xC[0x1C - 0xC];
    u8 stickL[0xC];
    u8 stickR[0xC];
} TARPAD;

typedef struct PS2SLOT {
    u8 x0, x1, x2, x3, x4;
    u8 x5;
    u8 x6, x7;
    void *buf;
    u8 xC[0x18 - 0xC];
} PS2SLOT;

typedef struct PS2CFG {
    s16 x0;
    s16 lx;
    s16 ly;
    s16 x6;
} PS2CFG;

extern TARPAD tarpad_root[2];
extern PS2SLOT ps2slot[2];
extern PS2CFG ps2pad_config[2];
extern u8 flPadFixedAnalogSelectSwitch[2];
extern u8 flPadFASS[2];
extern u8 etclever_wrong_data[];
extern u8 ps2pad_state[];
extern u8 ps2pad_backup[];
extern u8 ps2pad_clear[];

int PADRead_for_PS2(int);
void update_pad_stick_dir(void *, s16);
int lever_analog_to_digital(void *);
void PADDeviceDestroy(void);
void ps2PADWorkClear(void);
void flpad_ram_clear(s32 *, int);


// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}

void tarPADFixedAnalogSelectSwitch(s8 v);

void flPADConfigSetACRtoXX(int port, s16 a, s16 b, s16 c);

void tarPADRead(void);

void ps2PADWorkClear(void);
