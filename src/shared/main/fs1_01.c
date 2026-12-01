/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/font/fs1_01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define system_w D_003065A4
#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/sysw.h"

extern u32 src_mode_255[10];
extern u32 dst_mode_256[10];
extern u32 ope_mode_287[3];
extern u32 filter_mode_265[2];
extern u32 mem_tex[];
extern u32 nfcol_tbl[][3];
extern u32 nfrvcol_tbl[][4];
extern u8 ot0[], ot1[], ot2[], ot3[];
extern u8 ot4[4], ot5[4], ot6[4], ot7[4], ot8[4];
extern int font_reset_flag;

typedef struct NP { u8 _pad00[0xC]; void *area; } NP;
extern NP *np;

void flSetRenderState(int, u32);
void plplInit(int, void *);
void flfntStackReset(void);
void flfntDraw(int);
int flfntGetSystemMemorySize(void);
void flGetFrame(void *);
void *flAllocMemory(int);
void flfntCreate(void *);
void flfntInit(void);
void flfntSetHalftype(int);
void flfntSetPalData(int, u32, u32, u32, u32);
int load_file_mdl(void *, int);

void SetTrnslMode(int src, int dst);


// src: MH1 0x00161500
void SetFilterMode(int mode) {
    if (system_w.filter != mode) {
        system_w.filter = mode;
        flSetRenderState(0x63, filter_mode_265[mode]);
    }
}

void SetTextureStage(int n);

void InitRenderState(int soft);

void SetOpeMode(int mode);

void ot_init(void);
