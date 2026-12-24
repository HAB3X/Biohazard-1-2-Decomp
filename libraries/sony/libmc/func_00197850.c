// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_00197850.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197850.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00197358 sceScfGetTimeZone
#define func_00197410 sceScfGetSummerTime
#define func_001977B8 AdjustTime
#define func_00197850 sceScfGetLocalTimefromRTC
#include "http/types_5.h"
s32 func_00197358(s32);
s32 func_00197410(void);
void func_001977B8(s32, s32);

/* Turns the console clock's reading, which is always Japan time, into the owner's local time: adds the time zone and
   summer time, and takes off Japan's nine hours. It does what Sony's sceScfGetLocalTimefromRTC does. In: the reading,
   changed in place.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_00197850.c func_00197850
void func_00197850(s32 a) { s32 x = func_00197358(a); s32 y = func_00197410(); s32 z = y * 0x3C - 0x21C; func_001977B8(a, x + z); }
