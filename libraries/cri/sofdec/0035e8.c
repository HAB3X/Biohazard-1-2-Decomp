// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0035e8.c */
/* CRI Sofdec movies: the effect type in a movie header. From God Hand's decomp (god-hand-decomp, MIT):
   src/cod/0035e8.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfxlib.h"

extern void *getElemInfPtr(int a0, int a1);

typedef unsigned char Uint8;
typedef unsigned short Uint16;

/* one stream's entry in the Sofdec header, for a video stream */
typedef struct {
    /* 0x00 */ char filename[0xC];
    /* 0x0C */ char timestamp[0xC];
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint16 bit_rate;
    /* 0x1C */ Uint8 pic_width;        /* the width's upper 8 bits */
    /* 0x1D */ Uint8 pic_width_height; /* the width's lower 4 bits, the height's upper 4 */
    /* 0x1E */ Uint8 pic_height;       /* the height's lower 8 bits */
    /* 0x1F */ Uint8 pic_rate_type;
    /* 0x20 */ Uint8 is_enable_vid_ftr;
    /* 0x21 */ Uint8 col_type;
    /* 0x22 */ Uint8 pic_type;
    /* 0x23 */ Uint8 flags; /* 0x01 fix flag, 0x10 Shc fix flag */
    /* 0x24 */ Uint8 ftr_expand;
    /* 0x25 */ Uint8 gop_n;
    /* 0x26 */ Uint8 gop_m;
    /* 0x27 */ Uint8 fx_type; /* from tool version 2.10 */
    /* 0x28 */ char reserved[0x18];
} SFD_VIDEO_STREAM_HEADER; /* 0x40 */

extern int isEnableVidFtr(int a0, SFD_VIDEO_STREAM_HEADER *a1);

/* Reads the effect type of one picture track from a movie file's header: a number (what each number stands for is not
   known yet). Nothing in the game calls it. In: the header reader's record; the track's number; where to put the
   answer. Out: 1 when read; 0 when the header has no such track or the track carries no such details, or the file was
   made by a tool older than version 2.10 (stored as 210).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/0035e8.c SFH_AnlyFtrFxType
int SFH_AnlyFtrFxType(int a0, int a1, int *a2)  {
    SFD_VIDEO_STREAM_HEADER *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    /* The number 12 bytes into the header reader's record is the version of the tool that made the file; 0xD2 is 210:
       files made by tools older than version 2.10 do not hold this value. */
    if (*(int *)((char *)a0 + 0xC) < 0xD2) {
        return 0;
    }
    *a2 = s1->fx_type;
    return 1;
}

__attribute__((section(".text.isEnableVidFtr")))
int isEnableVidFtr(int id, SFD_VIDEO_STREAM_HEADER *e);
