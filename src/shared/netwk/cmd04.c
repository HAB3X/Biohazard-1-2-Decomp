/* NETWK.BIN: the software keyboard's conversion commands (candidates and clauses).
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/sk/cmd04.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define lpSKey D_0023C050
#include "common.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"

extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))

void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
unsigned strlen(const char *);
char *strncpy(char *, const char *, int);

int apiask_20_PrevKouho();
int apiask_25_FirstKakutei();
int apiask_35_PrevBunsetu();
int apiask_36_NextBunsetu();

extern s8 kouho_work[];

typedef struct { s8 b[0x11]; } ZK;
extern ZK lit_913_0034E410;

// src: MH1 0x0020CC00 (the code of yn_kigou_inbuf_set)
void func_005BE770(void) {
    memset(lpSKey + SKO(BY_GAME(0x458, 0x460)), 0, 0x100);
#if defined(VERSION_MHG) || defined(VERSION_MH2)
    strncpy((char *)lpSKey + SKO(BY_GAME(0x458, 0x460)), (char *)kouho_work + (SKS32(BY_GAME(0x144, 0x14C)) % 3) * 0x101 + 1, 0xFF);
    strncpy((char *)lpSKey + SKO(BY_GAME(0x158, 0x160)), (char *)lpSKey + SKO(BY_GAME(0x458, 0x460)), 0xFF);
#else
    strcpy((char *)lpSKey + SKO(BY_GAME(0x458, 0x460)), (char *)kouho_work + (SKS32(BY_GAME(0x144, 0x14C)) % 3) * 0x101 + 1);
    strcpy((char *)lpSKey + SKO(BY_GAME(0x158, 0x160)), (char *)lpSKey + SKO(BY_GAME(0x458, 0x460)));
#endif
}

int func_005BE7E0();

// src: MH1 0x0020D0A0 (the code of cmd_prev_kouho; calls func_005BE7E0)
void func_005BEBA0(void)
{
  char w1[0x100];
  char w2[0x100];
  int a;
  int n;
  if (SK_ON(*((u8 *) (lpSKey + SKO(BY_GAME(0x2F, 0x33))))))
  {
    *((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C)))) = (*((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C))))) - 1;
    a = *((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C))));
    if (a < 0)
    {
      *((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C)))) = (*((s32 *) (lpSKey + SKO(BY_GAME(0x150, 0x158))))) - 1;
      n = *((s32 *) (lpSKey + SKO(BY_GAME(0x150, 0x158))));
      *((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150)))) = (n - 1) / 3;
      func_005BE7E0((*((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150))))) * 3, 1);
    }
    else
    {
      ;
      if (a < ((*((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150))))) * 3))
      {
        *((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150)))) = (*((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150))))) - 1;
        func_005BE7E0((*((s32 *) (lpSKey + SKO(BY_GAME(0x148, 0x150))))) * 3, 1);
      }
      else
      {
        apiask_20_PrevKouho(w1, w2);
      }
    }
    memset(lpSKey + SKO(BY_GAME(0x458, 0x460)), 0, 0x100);
    strcpy(((char *) lpSKey) + SKO(BY_GAME(0x458, 0x460)), (((char *) kouho_work) + (((*((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C))))) % 3) * 0x101)) + 1);
    *((s32 *) (lpSKey + SKO(BY_GAME(0x14C, 0x154)))) = (u8) kouho_work[((*((s32 *) (lpSKey + SKO(BY_GAME(0x144, 0x14C))))) % 3) * 0x101];
  }
}

void func_005BEA10(void);
extern u8 D_006B7E70[];
int func_005BE2A0(void);
void func_005BE190(void);

// src: MH1 0x0020D370 (the code of cmd_prev_bun; calls func_005BE190, func_005BE2A0, func_005BEA10)
void func_005BEE50(void) {
    int r;
    int n;
    s16 x;

    if (SK_ON(SKB(BY_GAME(0x2F, 0x33))) && SKS8(BY_GAME(0x358, 0x360)) != 0 && SKS8(BY_GAME(0x36, 0x3A)) == 0) {
        apiask_25_FirstKakutei(SKS32(BY_GAME(0x14C, 0x154)), D_006B7E70, lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)), &x);
        apiask_35_PrevBunsetu(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
        r = apiask_35_PrevBunsetu(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
        SKS32(BY_GAME(0x150, 0x158)) = r;
        func_005BE190();
        if (r != 0) {
            n = strlen((char *)lpSKey + SKO(BY_GAME(0x358, 0x360)));
            lpSKey[(n - strlen((char *)lpSKey + SKO(BY_GAME(0x458, 0x460)))) + SKO(BY_GAME(0x358, 0x360))] = 0;
            SKS32(BY_GAME(0x150, 0x158)) = func_005BE2A0();
            func_005BEA10();
        }
    }
}

// src: MH1 0x0020D450 (the code of cmd_next_bun; calls func_005BE190, func_005BE2A0, func_005BEA10)
void func_005BEF30(void) {
    s16 x;

    if (SK_ON(SKB(BY_GAME(0x2F, 0x33))) && SKS8(BY_GAME(0x558, 0x560)) != 0 && SKS8(BY_GAME(0x36, 0x3A)) == 0) {
        apiask_25_FirstKakutei(SKS32(BY_GAME(0x14C, 0x154)), D_006B7E70, lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)), &x);
        apiask_35_PrevBunsetu(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
        SKS32(BY_GAME(0x150, 0x158)) = apiask_36_NextBunsetu(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
        func_005BE190();
        SKS32(BY_GAME(0x150, 0x158)) = func_005BE2A0();
        strcat((char *)lpSKey + SKO(BY_GAME(0x358, 0x360)), (char *)D_006B7E70);
        func_005BEA10();
    }
}

// src: MH1 0x00264080
s8 sk_zenkaku_ck(void) {
    ZK z;

    z = lit_913_0034E410;
    return z.b[SKB(BY_GAME(0x1E, 0x22))];
}
