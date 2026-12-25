// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   Words used here: a macroblock is a square of 16 by 16 dots of a picture; the picture decoder (MPV) unpacks a movie's
   pictures; the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format; error numbers
   starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define mpv_ReportError MPVERR_SetCode
#ifdef VERSION_F2   /* File 2's names for these */
#define mpv_cur_hn mpvlib_mpvobj
#endif
#include "cri/mpv.h"
#include "cri/mps.h"
#include "cri/uty.h"
#include "libgcc/softfloat.h"

extern char cri_mpv_version[];

extern MpvBuildInf mpv_build_inf;

extern unsigned char mpv_endian_mark[4];

extern MpvLib mpv_lib;

extern MpvHn *mpv_cur_hn;

extern char mpv_lower_work[];

unsigned char mpv_clamp_table[1024] = {0};

extern unsigned char *mpv_clamp;

void mpvlib_InitClip0255(void);

void MPV_MbCbFn(void);

int UTY_MulDiv(int a, int b, int c);

void MPVM2V_Init(void);

int MPVLIB_ConvOix(int flags);

void mpvlib_ChkCacheMode(void);

void mpvlib_InitClip(unsigned char *copy);

void mpv_InitHw(MpvPool *pool);

int mpvlib_ChkFatal(void);

/* Gives the version text of the picture decoder (MPV, the part of CRI's movie library that unpacks the pictures).
   Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_GetVersionStr
char *MPV_GetVersionStr(void)  {
    return cri_mpv_version;
}

/* Checks the picture decoder was built properly: its build record must hold the check value 0x5A5A5A5A, and numbers
   must be stored in memory the way it was built for (the order of a number's bytes). Runs once at start-up, from
   MPV_Init, when the game gets its movie player ready. Out: 0 when fine; CRI's error 0xFF03FF02 for a bad check
   value. A wrong byte order stops the game dead: it jumps to the memory place -1, where there is no code, for ever.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_ChkFatal
int mpvlib_ChkFatal(void)  {
    if (mpv_build_inf.magic != 0x5a5a5a5a) {
        return mpv_ReportError(0, 0xff03ff02);
    }
    if (mpv_endian_mark[0] != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    return 0;
}

/* Would check how the processor's memory cache (a small fast copy of recently used memory) is set; empty in this
   build. MPV_Init calls it at start-up.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_ChkCacheMode
void mpvlib_ChkCacheMode(void)  {
}

/* Turns a memory address the picture decoder (MPV, the part of the movie player that unpacks the pictures) was given
   into the form it works with: when the library's option switch is on (mpv_lib.optionFlag, a yes-or-no setting),
   0x02000000 is added to the address; otherwise it comes back unchanged. Nothing in the game calls it. In: `flags`,
   the address. Out: the address to use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVLIB_ConvIix
int MPVLIB_ConvIix(int flags)  {
    if (mpv_lib.optionFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}

/* The same as MPVLIB_ConvIix for the decoder's work memory, tested on another switch: when the library has been
   started (mpv_lib.initFlag is set), 0x02000000 is added to the address; otherwise it comes back unchanged. MPV_Init
   runs it on the work memory it is given, once at start-up. In: `flags`, the address. Out: the address to use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVLIB_ConvOix
int MPVLIB_ConvOix(int flags)  {
    if (mpv_lib.initFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}

/* Builds the picture decoder's "keep in range" table and, when memory for it is given, copies the table there and
   uses that copy from then on (the caller chooses where the table lives). The table turns any worked-out brightness
   or colour value into one from 0 to 255.
   Runs once at start-up, from MPV_Init.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitClip
void mpvlib_InitClip(unsigned char *copy)  {
    mpvlib_InitClip0255();
    if (copy != 0) {
        /* 256 four-byte words: the whole 1,024-byte table. Look-ups start at place 384, where the values 0 to 255
           begin (see mpvlib_InitClip0255). */
        UTY_MemcpyDword(copy, mpv_clamp_table, 256);
        mpv_clamp = copy + 384;
    }
}

/* Fills the "keep in range" table: 384 zeros, then 0 to 255, then 384 times 255. Look-ups start at place 384 (the
   first of 0 to 255), so a value v reads place 384 + v: 0 for any v below 0, 255 for any v above 255, and v itself in
   between.
   Runs once at start-up, from mpvlib_InitClip.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitClip0255
void mpvlib_InitClip0255(void)  {
    unsigned char *p = mpv_clamp_table;
    int i;

    for (i = 0; i < 384; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 256; i++) {
        *p++ = i;
    }
    for (i = 0; i < 384; i++) {
        *p++ = 0xFF;
    }
    mpv_clamp = &mpv_clamp_table[384];
}

/* Would set up the console's picture-unpacking chip (the IPU) for the picture decoder; empty in this build. MPV_Init
   calls it at start-up.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_InitHw
void mpv_InitHw(MpvPool *pool)  {
}

/* Does nothing. The picture decoder can call a function of the game's after each macroblock (each 16 by 16 dot square
   of a picture); this empty one stands in when the game gives none (MbCb in the name: macroblock callback, CRI's word
   for that function). Nothing in the game calls it directly.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_MbCbFn
void MPV_MbCbFn(void)  {
}

/* Checks that a record is a picture decoder in use (one record per movie being played). It also keeps the record in
   mpv_cur_hn, the decoder last checked. Runs at the start of most picture-decoder jobs while a movie plays, before
   they touch the record. Out: 0 when it is, -1 when not.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVLIB_CheckHn
int MPVLIB_CheckHn(MpvHn *hn)  {
    mpv_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}

/* Starts the MPEG-2 decoder (M2V, the part for MPEG-2 movies) for the picture decoder: fills the table of M2V
   functions the picture decoder calls (mpv_InstallHooks), then starts M2V with room for 8 decoder records in
   mpv_lower_work, 0x3840 bytes (14,400) of memory. Runs once at start-up, from MPV_Init.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVM2V_Init
void MPVM2V_Init(void)  {
    mpv_InstallHooks();
    mpvhook_Init(8, mpv_lower_work, 0x3840);
}

/* Works out a times b divided by c, through UTY_MulDiv, the movie library's shared sum (it keeps the in-between value
   in a number big enough that it cannot run past the largest value a number holds). Nothing in the game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_MulDiv
int mpv_MulDiv(int a, int b, int c)  {
    return UTY_MulDiv(a, b, c);
}

int UTY_MulDiv(int a, int b, int c);
