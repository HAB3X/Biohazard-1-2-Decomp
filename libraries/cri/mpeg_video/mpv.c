// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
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

/* Gives the picture decoder library's version text.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_GetVersionStr
char *MPV_GetVersionStr(void)  {
    return cri_mpv_version;
}

/* Checks the picture decoder library was built properly: a marker value in its build record, and the byte order. Out:
   0 when fine; error 0xFF03FF02 for a bad marker. A wrong byte order halts the program.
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

/* Would check the processor's memory mode; empty in this build.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_ChkCacheMode
void mpvlib_ChkCacheMode(void)  {
}

/* Turns a memory address the picture decoder (MPV, the part of the movie player that unpacks the pictures) was given
   into the form it works with: when the library's option switch (mpv_lib.optionFlag) is on, 0x02000000 is added to
   it (one on-off mark, a bit, high in the number); otherwise it comes back unchanged. Nothing in the game calls it.
   In: `flags`, the address. Out: the address to use.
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
   runs it on the work memory it is given, when a movie starts playing. In: `flags`, the address. Out: the address to
   use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVLIB_ConvOix
int MPVLIB_ConvOix(int flags)  {
    if (mpv_lib.initFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}

/* Builds the picture decoder's "keep in range" table and, when memory for it is given, keeps a working copy there. The
   table turns any worked-out brightness or colour value into one from 0 to 255.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitClip
void mpvlib_InitClip(unsigned char *copy)  {
    mpvlib_InitClip0255();
    if (copy != 0) {
        UTY_MemcpyDword(copy, mpv_clamp_table, 256);
        mpv_clamp = copy + 384;
    }
}

/* Fills the "keep in range" table: 384 zeros, then 0 to 255, then 384 times 255. Looked up from its middle, it gives 0
   for values below 0, 255 for values above 255, and the value itself in between.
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

/* Would set up hardware for the picture decoder; empty in this build.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_InitHw
void mpv_InitHw(MpvPool *pool)  {
}

/* Does nothing: the stand-in for a function called for each block of a picture.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_MbCbFn
void MPV_MbCbFn(void)  {
}

/* Checks that a record is a picture decoder in use, and notes it as the one being worked on. Out: 0 when valid, -1
   when not.
   Games: Both games; File 2 also has its own copy in mpv_f2.c.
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

/* Starts the movie header reader for the picture decoder library: installs its functions and gives it room for 8
   readers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVM2V_Init
void MPVM2V_Init(void)  {
    mpv_InstallHooks();
    mpvhook_Init(8, mpv_lower_work, 0x3840);
}

/* Works out a times b divided by c, through the library's shared routine.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_MulDiv
int mpv_MulDiv(int a, int b, int c)  {
    return UTY_MulDiv(a, b, c);
}

int UTY_MulDiv(int a, int b, int c);
