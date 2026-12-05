#ifndef NETWK_FRONT_H
#define NETWK_FRONT_H
/* NETWK.BIN: the online front end's work area (D_0062E230, 0xB8B4 bytes) and the lobby request result its
 * callbacks take. Members are named by their File 1 offset; File 2 has 4 bytes more before 0x449, 0x10 more before
 * 0x53C, 8 more before 0x546, 0xC more before 0x8D0 and 0x1E more after 0x97B. */
#include "netwk_ver.h"

typedef struct NetFrontWork {
    s8 unk0;                        /* 0x0: the screen; 6 ignores late request results */
    u8 unk1;
    u8 unk2[2];
    s16 unk4;                       /* 0x4: the list's chosen entry */
    s16 unk6;                       /* 0x6 */
    s8 unk8;                        /* 0x8 */
    s8 unk9;                        /* 0x9 */
    u8 unkA[2];
    s16 unkC;                       /* 0xC */
    s8 unkE;                        /* 0xE */
    s8 unkF;                        /* 0xF */
    s8 unk10;                       /* 0x10 */
    s8 unk11;
    s8 unk12;                       /* 0x12: a sub-step */
    u8 unk13;
    u8 unk14;
    u8 unk15;                       /* 0x15: the dialog to show */
    s16 unk16;                      /* 0x16: a countdown */
    u8 unk18[0x420 - 0x18];
    s32 unk420;                     /* 0x420: frames */
    u8 unk424[0x42B - 0x424];
    u8 unk42B;                      /* 0x42B: the request awaited */
    s8 unk42C;                      /* 0x42C */
    u8 unk42D[0x434 - 0x42D];
    s8 unk434;                      /* 0x434: counted down each frame */
    u8 unk435[0x439 - 0x435];
    u8 unk439;                      /* 0x439 */
    u8 unk43A[2];
    s8 unk43C;                      /* 0x43C: the yes/no cursor (func_00541B30) */
    s8 unk43D;                      /* 0x43D */
    u8 unk43E;
    u8 unk43F;                      /* 0x43F: the question is up */
    u8 unk440;                      /* 0x440 */
    u8 unk441[2 + BY_GAME(0, 4)];
    u8 unk443;                      /* 0x443 */
    s8 unk444;                      /* 0x444: the list's first row shown */
    s8 unk445;                      /* 0x445 */
    u8 unk446[2];
    s8 unk448;                      /* 0x448: the listed entry picked */
    s8 unk449;                      /* 0x449 */
    u8 unk44A[0x450 - 0x44A];
    s8 unk450;                      /* 0x450 */
    u8 unk451;
    u16 unk452;                     /* 0x452 */
    u16 unk454;                     /* 0x454 */
    u8 unk456;                      /* 0x456 */
    u8 unk457[0x49D - 0x457];
    u8 unk49D;                      /* 0x49D: the room's scenario (func_005AE300) */
    u8 unk49E[0x53C - 0x49E + BY_GAME(0, 0x10)];
    s32 unk53C;                     /* 0x53C: a countdown (func_005429B0) */
    s32 unk540;                     /* 0x540: another (func_005429B0) */
    u8 unk544[2 + BY_GAME(0, 8)];
    s8 unk546;                      /* 0x546 */
    u8 unk547[0x5C8 - 0x547];
    u8 unk5C8[0x8D0 - 0x5C8 + BY_GAME(0, 0xC)]; /* 0x5C8 */
    u8 unk8D0[0x20];                /* 0x8D0 */
    u8 unk8F0[0x94C - 0x8F0];
    s8 unk94C;                      /* 0x94C: the chosen entry (func_005AEC50) */
    u8 unk94D;
    u8 unk94E;                      /* 0x94E */
    s8 unk94F;                      /* 0x94F: the members changed */
    s32 unk950;                     /* 0x950 */
    s32 unk954;                     /* 0x954 */
    s32 unk958;                     /* 0x958 */
    u8 unk95C[0x962 - 0x95C];
    u8 unk962;                      /* 0x962 */
    s8 unk963;                      /* 0x963 */
    s16 unk964;                     /* 0x964 */
    s8 unk966;                      /* 0x966 */
    u8 unk967;                      /* 0x967 */
    u8 unk968[0x974 - 0x968];
    s32 unk974;                     /* 0x974: frames left for the room entry */
    u8 unk978;
    s8 unk979;                      /* 0x979 */
    u8 unk97A;                      /* 0x97A */
    u8 unk97B;                      /* 0x97B */
    u8 unk97C[BY_GAME(1, 0x1F)];
    u8 unk97D;                      /* 0x97D */
    u8 unk97E;                      /* 0x97E */
    u8 unk97F[0x981 - 0x97F];
    u8 unk981;                      /* 0x981: a message is waiting */
    s8 unk982;                      /* 0x982: frames it shows, counted up to 0 */
    u8 unk983[0xF0A - 0x983];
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

/* One room listed by a lobby screen (0x3A8 bytes). */
typedef struct NetRoomRec {
    u8 unk0[0x280];
    char name[0x1C];                /* 0x280 */
    u8 info[0xD0];                  /* 0x29C: copied to D_003065F4 + 0xDD6C0 for the match */
    u8 unk36C[0x3A8 - 0x36C];
} NetRoomRec;

/* The front end work as the room list screens see it: the four listed rooms and the one picked. */
typedef struct NetListedView {
    u8 unk0[0x448 + BY_GAME(0, 4)];
    s8 unk448;                      /* 0x448: the listed room picked */
    u8 unk449[0x496 - 0x449];
    s8 unk496;                      /* 0x496 */
    s8 unk497;                      /* 0x497: the member being sent our data */
    u8 unk498[0x8D6 - 0x498 + BY_GAME(0, 0x25)];
    s8 choice;                      /* 0x8D6: the menu entry (func_005B2380) */
    s8 cur;                         /* 0x8D7: the room shown */
    s8 unk8D8;                      /* 0x8D8 */
    u8 unk8D9[0x19DC - 0x8D9 + BY_GAME(0, 0x21F)];
    char own[0x10];                 /* 0x19DC: compared with the rooms' names to find ours (func_005B2C10) */
    u8 unk19EC[0x29A4 - 0x19EC];
    NetRoomRec rec[4];              /* 0x29A4 */
    NetRoomRec picked;              /* 0x3844 */
} NetListedView;

/* A view of the room list's attribute words at their address (D_00629614, one every 0x15C). */
typedef struct { s32 attr; u8 pad[0x158]; } NetRoomAttr;

/* The front end work as the scenario list screens see it: one entry per listed room. */
typedef struct { u8 kind; u8 sub; u8 id; u8 unk3; } NetListEntry;
typedef struct { u8 unk0[0xA]; s16 count; u8 unkC[0x1A - 0xC]; NetListEntry e[1]; } NetListView;

/* A lobby request's result as its callback takes it, by value (Monster Hunter's CNET_RES). */
typedef struct NetResult {
    s8 val;
    u8 unk1[5];
    u16 unk6;           /* 0x6: some callbacks use it as scratch for a room number */
} NetResult;

#endif
