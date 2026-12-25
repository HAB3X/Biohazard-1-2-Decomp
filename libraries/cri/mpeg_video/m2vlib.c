// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vlib.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); a macroblock is a square of 16 by 16 dots of a picture; the MPEG-2 decoder (M2V) is the
   picture decoder's part for MPEG-2, the newer movie format; error numbers starting 0xFF are CRI's (listed in
   libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/m2v.h"
#include "cri/string_2.h"
#include "cri/mpv.h"

/* The MPEG-2 decoder (M2V) is the part of CRI's movie library that unpacks MPEG-2 movies. Each movie being played
   has one decoder record (M2vObj); the records sit in memory the game hands over at start-up. A record's state is
   1 when it is free and 2 when it is in use. */
#define M2V_STAT_FREE 1
#define M2V_STAT_USED 2

extern char M2VLIB_version_str[];

extern char *volatile m2vlib_version_ptr;

extern unsigned char m2vlib_endian_mark[4];

extern M2vLibWork m2vlib_libwork;

extern M2vObj *m2vlib_m2vobj;

#define M2V_CHK_ENDIAN()                      \
    do {                                      \
        if (m2vlib_endian_mark[0] != 4) {     \
            for (;;) {                        \
                ((void (*)(void))-1)();       \
            }                                 \
        }                                     \
    } while (0)

void m2vlib_SetCondAll(int no, M2vCondFn fn);

M2vObj *m2vlib_SearchFreeHn(void);

M2vObj *m2vlib_InitHn(M2vObj *hn);

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

void m2vlib_InitObjTbl(void);

void m2vlib_InitWork(int nobj, char *work, unsigned int size);

/* Gives the MPEG-2 decoder's version text. The picture decoder reaches it through its hook table (filled by
   mpv_InstallHooks).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2V_GetVersionStr
char *M2V_GetVersionStr(void)  {
    return M2VLIB_version_str;
}

/* Starts the MPEG-2 decoder. It checks that numbers are stored in memory the way the library was built for (the order
   of a number's bytes); if not, the game freezes (it jumps to the address -1, an endless failure). Then it notes the
   version text, clears the shared error record, starts the header reading, and lays out the decoder records. In:
   `nobj`, how many decoders; `work`, the memory for them; `size`, its size in bytes. The picture decoder reaches it
   through its hook table (filled by mpv_InstallHooks) when the movie library starts.
   match: a note for programmers: the byte-order check is written inside a block that runs once (do { } while (0));
   written as a plain if, the game's code comes out in another order.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_Init
void m2v_Init(int nobj, char *work, unsigned int size)  {
    M2V_CHK_ENDIAN();
    m2vlib_version_ptr = M2VLIB_version_str;
    M2VERR_Init();
    M2VHDEC_Init();
    m2vlib_InitWork(nobj, work, size);
    m2vlib_InitObjTbl();
}

void m2vlib_InitObjTbl(void);

/* Lays out the memory for the MPEG-2 decoder records: as many as fit, starting at an address that is a multiple of 64,
   all cleared. In: `nobj`, how many are wanted; `work`, the memory; `size`, its size in bytes. m2v_Init calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_InitWork
void m2vlib_InitWork(int nobj, char *work, unsigned int size)  {
    while (size < nobj * M2V_OBJ_WORK_SIZE + 64) {
        nobj--;
    }
    /* Round the start up to the next multiple of 64 (the 64 bytes kept spare above allow for this). */
    work = (char *)(((int)work + 63) & ~63);
    memset(work, 0, nobj * M2V_OBJ_WORK_SIZE);
    m2vlib_libwork.nobj = nobj;
    m2vlib_libwork.obj = (M2vObj *)work;
}

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

/* Would shut the MPEG-2 decoder down; there is nothing to do. The picture decoder reaches it through its hook table
   (filled by mpv_InstallHooks).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2V_Finish
void M2V_Finish(void)  {
}

/* Makes an MPEG-2 decoder. Out: the decoder, set up and marked in use, or 0 when all are taken. The picture decoder
   reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2V_Create
M2vObj *M2V_Create(void)  {
    M2vObj *hn = m2vlib_SearchFreeHn();

    if (hn != 0) {
        return m2vlib_InitHn(hn);
    }
    return 0;
}

M2vObj *m2vlib_SearchFreeHn(void);

typedef struct M2vCondTbl { M2vCondFn fn[16]; } M2vCondTbl;

/* Sets an MPEG-2 decoder up for use: copies the library's current settings into it, clears its header values and
   picture details, and marks it in use. M2V_Create calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_InitHn
M2vObj *m2vlib_InitHn(M2vObj *hn)  {
    *(M2vCondTbl *)hn->cond = *(M2vCondTbl *)m2vlib_libwork.cond;
    M2VHDEC_InitHn(hn);
    m2vlib_InitPicAtr(&hn->picatr);
    hn->stat = M2V_STAT_USED;
    return hn;
}

/* Gives an MPEG-2 decoder record back, free for the next movie. A record that is not a decoder in use is reported, as
   CRI's error 0xFF030201. The picture decoder reaches it through its hook table (filled by mpv_InstallHooks) when a
   movie ends.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_Destroy
void m2v_Destroy(M2vObj *hn)  {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = M2V_STAT_FREE;
}

/* Does nothing. It is the decoder's empty "macroblock" function (MbCb: macroblock callback), the one used when the game
   gives none: the decoder can call a function after each macroblock (16 by 16 dots) of a picture. The picture decoder
   reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2V_MbCbFn
void M2V_MbCbFn(void)  {
}

/* Sets one of a movie decoder's numbered hooks: functions the decoder runs at set moments while it unpacks a picture (a
   picture is the movie's frame). With no decoder given, the hook is changed for the library and every decoder in use.
   The movie player runs it while it sets up a movie. In: `hn`, the decoder's record, or 0; `no`, which hook (0 to 15);
   `fn`, the function, or 0 for none. Hook 8, run after each macroblock of a picture, gets mpvhook_MbCbFn (which passes
   the call on to the decoder's own empty one) when 0 is given. A record that is not a decoder in use is reported, as
   CRI's error 0xFF030202. The picture decoder reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_SetCond
void m2v_SetCond(M2vObj *hn, int no, M2vCondFn fn)  {
    M2vCondFn *cond;

    if (no == 8 && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}

void m2vlib_SetCondAll(int no, M2vCondFn fn);

/* Checks that a record is an MPEG-2 decoder in use (state 2). It also keeps the record in m2vlib_m2vobj, the decoder
   last checked. Out: 0 when it is, -1 when not. Every MPEG-2 decoder function that is given a record checks it first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2VLIB_CheckHn
int M2VLIB_CheckHn(M2vObj *hn)  {
    m2vlib_m2vobj = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat == M2V_STAT_USED ? 0 : -1;
}

/* Puts a picture details record (M2vPicAtr, what the decoder tells the movie player about each picture) back to its
   starting values: everything 0, apart from four that start at 3, 1, 1 and 1. By include/cri/m2v_ob.h's layout those
   are: whole-frame pictures (picture_structure 3), the 4:2:0 colour layout (chroma_format 1: one colour sample for each
   2 by 2 square of dots), "stored whole, not in halves" (progressive_frame 1), and the colour parts' place (rsv[1] 1).
   The record is set one 4-byte number at a time. m2v_Init and m2vlib_InitHn call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void m2vlib_InitPicAtr(M2vPicAtr *picatr) {
    int *atr = (int *)picatr;

    atr[0] = 0;
    atr[1] = 0;
    atr[2] = 0;
    atr[3] = 0;
    atr[4] = 0;
    atr[5] = 0;
    atr[6] = 0;
    atr[7] = 0;
    atr[8] = 0;
    atr[9] = 0;
    atr[10] = 0;
    atr[11] = 0;
    atr[12] = 0;
    atr[13] = 0;
    atr[14] = 3;
    atr[15] = 1;
    atr[16] = 1;
    atr[17] = 0;
    atr[18] = 0;
    atr[19] = 0;
    atr[20] = 1;
}
