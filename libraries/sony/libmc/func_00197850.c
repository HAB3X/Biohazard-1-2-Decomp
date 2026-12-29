// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_00197850.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197850.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
#include "http/types_5.h"
#include "sdk/libcdvd_3.h" /* sceCdCLOCK: the clock reading */
int sceScfGetTimeZone();
s32 sceScfGetSummerTime(void);
void AdjustTime(sceCdCLOCK *, int);

/* Turns the console clock's reading, which is always Japan time, into the owner's local time: adds the time zone and
   summer time, and takes off Japan's nine hours. It does what Sony's sceScfGetLocalTimefromRTC does. In: `clock`,
   the reading, changed in place.
   Name: Sony's, from Monster Hunter's symbol list. The save code calls it to stamp a save with the time. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/sceScfGetLocalTimefromRTC.c sceScfGetLocalTimefromRTC
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock) {
    s32 zone = sceScfGetTimeZone(clock);
    s32 summer = sceScfGetSummerTime();
    s32 minutes = summer * 60 - 540;

    AdjustTime(clock, zone + minutes);
}
