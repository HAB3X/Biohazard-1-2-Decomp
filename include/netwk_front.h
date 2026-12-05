#ifndef NETWK_FRONT_H
#define NETWK_FRONT_H
/* NETWK.BIN: the online front end's work area (D_0062E230, 0xB8B4 bytes) and the lobby request result its
 * callbacks take. Members are named by their File 1 offset; File 2 has 0x28 bytes more before 0x8D0 and 0x1E more
 * after 0x97B. */
#include "netwk_ver.h"

typedef struct NetFrontWork {
    s8 unk0;                        /* 0x0: the screen; 6 ignores late request results */
    u8 unk1;
    u8 unk2[0xE - 0x2];
    s8 unkE;                        /* 0xE */
    s8 unkF;                        /* 0xF */
    s8 unk10;                       /* 0x10 */
    s8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;                       /* 0x15: the dialog to show */
    s16 unk16;                      /* 0x16: a countdown */
    u8 unk18[0x42B - 0x18];
    u8 unk42B;                      /* 0x42B: the request awaited */
    u8 unk42C[0x456 - 0x42C];
    u8 unk456;                      /* 0x456 */
    u8 unk457[0x8D0 - 0x457 + BY_GAME(0, 0x28)];
    u8 unk8D0[0x20];                /* 0x8D0 */
    u8 unk8F0[0x94E - 0x8F0];
    u8 unk94E;                      /* 0x94E */
    u8 unk94F[0x963 - 0x94F];
    s8 unk963;                      /* 0x963 */
    u8 unk964[0x967 - 0x964];
    u8 unk967;                      /* 0x967 */
    u8 unk968[0x979 - 0x968];
    s8 unk979;                      /* 0x979 */
    u8 unk97A;                      /* 0x97A */
    u8 unk97B;                      /* 0x97B */
    u8 unk97C[BY_GAME(1, 0x1F)];
    u8 unk97D;                      /* 0x97D */
    u8 unk97E;                      /* 0x97E */
    u8 unk97F[0xF0A - 0x97F];
    char unkF0A[0xF26 - 0xF0A];     /* 0xF0A */
    char unkF26[0xFA7 - 0xF26];     /* 0xF26 */
    u8 unkFA7;                      /* 0xFA7 */
    u16 unkFA8;                     /* 0xFA8: the three levels of the lobby chosen (LobbyReq_EnterLevels) */
    u16 unkFAA;                     /* 0xFAA */
    u16 unkFAC;                     /* 0xFAC */
    u8 unkFAE;
    u8 unkFAF;                      /* 0xFAF */
} NetFrontWork;

/* One entry of PlazaInfo: what a lobby level's list shows (0x15C bytes). */
typedef struct NetPlazaInfo {
    u16 unk0;
    u16 unk2;                       /* 0x2: func_0055A700 */
    u16 unk4;                       /* 0x4: cnLBS_Get_RoomJoinInfo's five counts */
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE[0x18 - 0xE];
    u8 unk18[0x15C - 0x18];         /* 0x18: func_0055A980 */
} NetPlazaInfo;

/* A lobby request's result as its callback takes it, by value (Monster Hunter's CNET_RES). */
typedef struct NetResult {
    s8 val;
    u8 unk1[5];
    u16 unk6;           /* 0x6: some callbacks use it as scratch for a room number */
} NetResult;

#endif
