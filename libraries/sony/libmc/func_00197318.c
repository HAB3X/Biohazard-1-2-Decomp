// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_00197318.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197318.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef int s32;
typedef unsigned char u8;

extern u8 D_002176D5;

s32 IsT10K(void);
void GetOsdConfigParam(s32 *buf);


/* Gives the console's digital sound output setting. It does what Sony's sceScfGetSpdif does. On a developer's test
   console a fixed value is given.
   Name: Sony's, from Monster Hunter's symbol list. No code in the game calls it; it comes with the library.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/sceScfGetSpdif.c sceScfGetSpdif
s32 sceScfGetSpdif(void) {
    s32 buf[4];
    if (IsT10K() != 0) {
        return D_002176D5;
    }
    GetOsdConfigParam(buf);
    return buf[0] & 1;
}
