/* BOTH GAMES | include > game_enemies_licker_types.h */
#ifndef GAME_ENEMIES_LICKER_TYPES_H
#define GAME_ENEMIES_LICKER_TYPES_H

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 unk0[0x860];
    Mat44 *unk860;
    u8 unk864[0x870 - 0x864];
    Mat44 *unk870;
    u8 unk874[0x890 - 0x874];
    Mat44 *unk890;
} ModelBones;

typedef struct {
    u8 thing[0xA8];
    f32 fall[3];             /* 0xA8: its speed while it falls */
    u8 padB4[0xD8 - 0xB4];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x115 - 0xF0];
    u8 unk115;               /* 0x115 (flags) */
    u8 pad116[0x1E8 - 0x116];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[ENM_VER(0xB99, 0xBB1) - 0x1EC];
    u8 unkB99;               /* 0xB99 (File 2: 0xBB1): part of the key of the place it comes back at */
    u8 padB9A[0xD00 - 0xB9A];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to that surface */
    u8 padD28[0xD2C - 0xD28];
    f32 floorY;              /* 0xD2C: the height of the floor below it */
    s16 unkD30;              /* 0xD30: the motion it had when it started to change surface */
    s8 unkD32;               /* 0xD32: 0 from frame 18 of its hold on its target until it lets go */
} Licker;

typedef struct {
    f32 x, y, z, w;
} LickerVec4;

typedef struct {
    u8 pad0[0x1];
    s8 visible;             /* 0x1 */
    u8 pad2[0x8 - 0x2];
    u8 act[4];              /* 0x8 */
    s16 timerC;             /* 0xC */
    s16 timerE;             /* 0xE */
    u8 pad10[0x24 - 0x10];
    void *target;           /* 0x24 */
    u8 pad28[0x32 - 0x28];
    s8 unk32;               /* 0x32 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;               /* 0x38 */
    Vec3 posBefore;         /* 0x44 */
    f32 rotMtx[16];         /* 0x50 */
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    s16 angleW;             /* 0x96 */
    u8 pad98[0xA0 - 0x98];
    s16 prevRot[4];         /* 0xA0 */
    u8 padA8[0xC0 - 0xA8];
    u8 unkC0[12];          /* 0xC0 */
    u8 padCC[0xF0 - 0xCC];
    f32 scale;              /* 0xF0 */
    u8 padF4[0xF7 - 0xF4];
    s8 unkF7;               /* 0xF7 */
    u8 padF8[0x13F - 0xF8];
    u8 hitPending;          /* 0x13F */
    u8 pad140[0x170 - 0x140];
    f32 floorY;             /* 0x170 */
    u8 pad174[0x190 - 0x174];
    u32 drawFlags;          /* 0x190 */
    s32 unk194;             /* 0x194 */
    u8 pad198[0x1A8 - 0x198];
    s32 shadow;             /* 0x1A8 */
    LickerVec4 unk1AC;      /* 0x1AC */
    LickerVec4 unk1BC;      /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    u8 pad1DC[0x4E4 - 0x1DC];
    f32 rootMoveX;          /* 0x4E4 */
    u8 pad4E8[0x520 - 0x4E8];
    s16 unk520;             /* 0x520 */
    u8 pad522[0x544 - 0x522];
    s16 health;             /* 0x544 */
    s16 maxHealth;          /* 0x546 */
    u8 pad548[0x54A - 0x548];
    u16 moveFlags;          /* 0x54A */
    u8 pad54C[0x551 - 0x54C];
    s8 aimBone;              /* 0x551 */
    s8 lookBone;            /* 0x552 */
    s8 castsShadow;         /* 0x553 */
    u8 pad554[ENM(0xB98) - 0x554];
    u8 set;                 /* 0xB98 */
    u8 padB99[0xB9E - 0xB99];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 posture;             /* 0xBA3 */
    u8 padBA4;
    s8 noFloor;             /* 0xBA5 */
    u8 padBA6[0xBD4 - 0xBA6];
    f32 targetDist;         /* 0xBD4 */
    s16 targetAngle;        /* 0xBD8 */
    s16 unkBDA;             /* 0xBDA */
    s16 unkBDC;             /* 0xBDC */
    u8 padBDE[0xBE8 - 0xBDE];
    u8 unkBE8[4];           /* 0xBE8 */
    u8 padBEC[0xC29 - 0xBEC];
    u8 unkC29;              /* 0xC29 */
    u8 padC2A;
    u8 unkC2B;              /* 0xC2B */
    u8 padC2C[0xC36 - 0xC2C];
    s8 tellOthers;          /* 0xC36 */
    u8 padC37[0xC70 - 0xC37];
    LickerVec4 unkC70;      /* 0xC70 */
    s8 unkC80;              /* 0xC80 */
    u8 padC81;
    u8 unkC82;              /* 0xC82 */
    u8 padC83[0xC94 - 0xC83];
    u32 enemyFlags;         /* 0xC94 */
    u8 padC98[0xCD8 - 0xC98];
    u8 unkCD8[16];        /* 0xCD8 */
    s8 unkCE8;              /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;              /* 0xCFC */
    u8 padCFD[0xD00 - 0xCFD];
    Vec3 unkD00;            /* 0xD00 */
    Vec3 unkD0C;            /* 0xD0C */
    u8 unkD18[16];        /* 0xD18 */
    f32 unkD28;             /* 0xD28 */
    f32 unkD2C;             /* 0xD2C */
} LickerView;

#endif
