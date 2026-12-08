#ifndef ACTORF2_H
#define ACTORF2_H

#include "common.h"

/* An actor (DrawObjFull) as File 2 lays it out: the members File 2-only code reads, named by offset until their meaning is known. */
typedef struct ActorF2 {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x12 - 0x10];
    s16 unk12; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void *next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void *target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x32 - 0x28];
    u8 unk32; /* 0x032 */
    u8 pad033[0x38 - 0x33];
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    u8 pad050[0x90 - 0x50];
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    u8 pad098[0xA0 - 0x98];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 unkB4; /* 0x0B4 */
    u8 pad0B8[0xBC - 0xB8];
    f32 unkBC; /* 0x0BC */
    u8 pad0C0[0x115 - 0xC0];
    u8 unk115; /* 0x115 */
    u8 pad116[0x13E - 0x116];
    u8 unk13E; /* 0x13E */
    u8 pad13F[0x140 - 0x13F];
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 unk148; /* 0x148 */
    u8 unk149; /* 0x149 */
    u8 unk14A; /* 0x14A */
    u8 unk14B; /* 0x14B */
    u8 pad14C[0x1E2 - 0x14C];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1F2 - 0x1E4];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x212 - 0x1F4];
    u16 unk212; /* 0x212: the motion's id */
    u8 pad214[0x540 - 0x214];
    s16 unk540; /* 0x540 */
    u8 pad542[0x546 - 0x542];
    s16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAC8 - 0x550];
    s32 unkAC8; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 unkAD0; /* 0xAD0 */
    u8 padAD1[0xB37 - 0xAD1];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xBB0 - 0xB38];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBB4 - 0xBB1];
    u8 unkBB4; /* 0xBB4 */
    u8 padBB5[0xBB8 - 0xBB5];
    u32 unkBB8; /* 0xBB8 */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    u8 padBC0[0xBC8 - 0xBC0];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 padBCD[0xBE4 - 0xBCD];
    f32 unkBE4; /* 0xBE4 */
    f32 unkBE8; /* 0xBE8 */
    u8 padBEC[0xBF4 - 0xBEC];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    u8 padBF8[0xBFC - 0xBF8];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC42 - 0xBFE];
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC4A - 0xC44];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC54 - 0xC4B];
    u8 unkC54; /* 0xC54 */
    u8 padC55[0xC5C - 0xC55];
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xCA8 - 0xC6C];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u8 padCB8[0xCBC - 0xCB8];
    f32 unkCBC[3]; /* 0xCBC */
    f32 unkCC8[3]; /* 0xCC8 */
    u8 padCD4[0xCD6 - 0xCD4];
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 padCDA[0xCE2 - 0xCDA];
    u8 unkCE2; /* 0xCE2 */
    u8 padCE3[0xCE7 - 0xCE3];
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCFF - 0xCE8];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD20 - 0xD0B];
    f32 unkD20[3]; /* 0xD20 */
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD39 - 0xD2E];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 padD40[0xD4F - 0xD40];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    u8 padD52[0xD60 - 0xD52];
    f32 unkD60; /* 0xD60 */
    u8 padD64[0xD66 - 0xD64];
    s16 unkD66; /* 0xD66 */
    u8 padD68[0xD6B - 0xD68];
    u8 unkD6B; /* 0xD6B */
    u8 padD6C[0xD6D - 0xD6C];
    u8 unkD6D; /* 0xD6D */
    u8 padD6E[0xD78 - 0xD6E];
    s16 unkD78; /* 0xD78 */
    u8 padD7A[0xD86 - 0xD7A];
    s8 unkD86; /* 0xD86 */
    u8 padD87[0xFD1 - 0xD87];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE8 - 0xFD5];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEE - 0xFE9];
    u8 unkFEE; /* 0xFEE */
    u8 padFEF[0x1050 - 0xFEF];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x10C4 - 0x1054];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x113C - 0x10D1];
    f32 unk113C[3]; /* 0x113C */
    u8 pad1148[0x1168 - 0x1148];
    s32 unk1168; /* 0x1168 */
} ActorF2;

/* The actors of another kind link to two other actors at 0xD38 and 0xD3C (File 2 layout). */
typedef struct ActorLinksF2 {
    u8 pad000[0xD38 - 0x0];
    void *unkD38; /* 0xD38 */
    void *unkD3C; /* 0xD3C */
} ActorLinksF2;

/* The actor list entries of the per-frame update loop: its flag words at 0xBB8 and 0xBBC and the byte at 0xFBB (File 2 layout; another view of the same memory as ActorF2). */
typedef struct ActorFlagsF2 {
    s8 active; /* 0x000 */
    u8 pad001[0x1C - 0x1];
    void *next; /* 0x01C */
    u8 pad020[0x1E2 - 0x20];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 unkBB8; /* 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xFBB - 0xBC0];
    u8 unkFBB; /* 0xFBB */
} ActorFlagsF2;

/* A record of one actor in the network exchange (File 2 layout), named by offset. */
typedef struct NetRecord {
    u8 unk0; /* 0x000 */
    u8 pad001[0x2 - 0x1];
    u8 type; /* 0x002 */
    u8 pad003[0xC - 0x3];
    s32 unkC; /* 0x00C */
    s32 unk10; /* 0x010 */
    s32 unk14; /* 0x014 */
    s32 unk18; /* 0x018 */
    s16 unk1C; /* 0x01C */
    u8 pad01E[0x39 - 0x1E];
    u8 unk39; /* 0x039 */
    u8 pad03A[0x40 - 0x3A];
    u8 unk40; /* 0x040 */
    u8 pad041[0x45 - 0x41];
    u8 unk45; /* 0x045 */
    u8 unk46; /* 0x046 */
} NetRecord;

#endif
