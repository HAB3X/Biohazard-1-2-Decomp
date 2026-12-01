/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/flpad01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/g_alias.h"
#include "mh1/types.h"

typedef struct PADPAIR { s16 a, b; } PADPAIR;
extern u8 flpad_root[];
extern u8 flpad_conf[];
extern u8 *flpad_adr[2];
typedef struct PADCFG { PADPAIR k[11]; } PADCFG;
extern PADCFG flpad_config[2];
extern u8 fltpad_config_basic[];

int tarPADInit(void);
void tarPADDestroy(void);
void flPADConfigSetACRtoXX(int, s16, s16, s16);

void flpad_ram_clear(s32 *p, int n);

void flPADWorkClear(void);
void flPADConfigSet(PADPAIR *, int);

int flPADInitialize(void);


// src: MH1 0x0018E5E0
void flPADDestroy(void) {
    tarPADDestroy();
}

void flPADWorkClear(void);
