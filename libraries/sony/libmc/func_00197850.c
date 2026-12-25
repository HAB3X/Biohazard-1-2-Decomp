// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_00197850.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197850.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"
s32 sceScfGetTimeZone(s32);
s32 sceScfGetSummerTime(void);
void AdjustTime(s32, s32);

/* Turns the console clock's reading, which is always Japan time, into the owner's local time: adds the time zone and
   summer time, and takes off Japan's nine hours. It does what Sony's sceScfGetLocalTimefromRTC does. In: the reading,
   changed in place.
   Name: Sony's, from Monster Hunter's symbol list. The save code calls it to stamp a save with the time.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/sceScfGetLocalTimefromRTC.c sceScfGetLocalTimefromRTC
void sceScfGetLocalTimefromRTC(s32 a) { s32 x = sceScfGetTimeZone(a); s32 y = sceScfGetSummerTime(); s32 z = y * 0x3C - 0x21C; AdjustTime(a, x + z); }
