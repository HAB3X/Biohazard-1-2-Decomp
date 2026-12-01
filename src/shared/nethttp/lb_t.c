/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_t.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define CA_size_list D_0023B8F8
#include "mh1/lobby_f.h"
#include "mh1/lbsys_g.h"
typedef struct LBM { u8 p[0x2FC]; } LBM;
extern s32 CA_size_list[2];
s8 Lb_get_quest_type(u16 *p);
u8 *Lb_room_member(int a, int b);

// src: MH1 0x005D9530
int get_CA_size(void) {
    volatile int i = 0;
    return CA_size_list[i];
}

extern u8 HttpWork[0xC0];
int HttpTaskPullCheck(void);
extern u8 CnetSys_w[];
void http_test_14(u8 *p);
void fillRect(f32, f32, f32, f32, u32);
void drawScreenFilter(void);
extern s16 BsTimer0;
extern u8 *bsSys;
char *strcpy(char *, const char *);
void stockMetaRefresh(int a, char *s);
char *receiveID(char *a, int b);
int skipShadowImage(void);
