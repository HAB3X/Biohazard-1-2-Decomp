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
    u8 unk5; /* 0x005 */
    u8 pad006[0x8 - 0x6];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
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
    u8 pad098[0x9A - 0x98];
    s16 unk9A; /* 0x09A */
    u8 pad09C[0xA0 - 0x9C];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 unkB4; /* 0x0B4 */
    u8 pad0B8[0xBC - 0xB8];
    f32 unkBC; /* 0x0BC */
    u8 pad0C0[0xCC - 0xC0];
    s32 unkCC; /* 0x0CC */
    f32 unkD0; /* 0x0D0 */
    s32 unkD4; /* 0x0D4 */
    u8 pad0D8[0xF0 - 0xD8];
    f32 unkF0; /* 0x0F0 */
    u8 pad0F4[0x115 - 0xF4];
    u8 unk115; /* 0x115 */
    u8 pad116[0x11C - 0x116];
    s32 unk11C; /* 0x11C */
    u8 pad120[0x13E - 0x120];
    u8 unk13E; /* 0x13E */
    u8 pad13F[0x140 - 0x13F];
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 unk148; /* 0x148 */
    u8 unk149; /* 0x149 */
    u8 unk14A; /* 0x14A */
    u8 unk14B; /* 0x14B */
    u8 pad14C[0x170 - 0x14C];
    f32 unk170; /* 0x170 */
    u8 pad174[0x1A8 - 0x174];
    s32 unk1A8; /* 0x1A8 */
    f32 unk1AC[4]; /* 0x1AC */
    f32 unk1BC[4]; /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8; /* 0x1D8 */
    u8 pad1DC[0x1E2 - 0x1DC];
    u16 unk1E2; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    f32 unk1E8; /* 0x1E8 */
    u8 pad1EC[0x1F1 - 0x1EC];
    s8 unk1F1; /* 0x1F1 */
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x212 - 0x1F4];
    u16 unk212; /* 0x212: the motion's id */
    u8 pad214[0x4E4 - 0x214];
    f32 unk4E4[3]; /* 0x4E4 */
    u8 pad4F0[0x51C - 0x4F0];
    void *unk51C; /* 0x51C */
    u8 pad520[0x540 - 0x520];
    s16 unk540; /* 0x540 */
    s16 unk542; /* 0x542 */
    u8 pad544[0x546 - 0x544];
    u16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAC8 - 0x550];
    s32 unkAC8; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 unkAD0; /* 0xAD0 */
    u8 padAD1[0xB36 - 0xAD1];
    u8 unkB36; /* 0xB36 */
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xBB0 - 0xB38];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBB4 - 0xBB1];
    u8 unkBB4; /* 0xBB4 */
    s8 unkBB5; /* 0xBB5 */
    u8 padBB6[0xBB8 - 0xBB6];
    u32 unkBB8; /* 0xBB8 */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    u8 padBC0[0xBC6 - 0xBC0];
    u8 unkBC6; /* 0xBC6 */
    u8 unkBC7; /* 0xBC7 */
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 padBCD[0xBD2 - 0xBCD];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xBE4 - 0xBD4];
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
    u8 padC44[0xC47 - 0xC44];
    u8 unkC47; /* 0xC47 */
    u8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC4C - 0xC4B];
    s16 unkC4C; /* 0xC4C */
    u8 padC4E[0xC54 - 0xC4E];
    u8 unkC54; /* 0xC54 */
    u8 unkC55; /* 0xC55 */
    u8 padC56[0xC57 - 0xC56];
    u8 unkC57; /* 0xC57 */
    u8 padC58[0xC5C - 0xC58];
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC8C - 0xC6C];
    f32 unkC8C[4]; /* 0xC8C */
    u8 padC9C[0xC9E - 0xC9C];
    u8 unkC9E; /* 0xC9E */
    u8 padC9F[0xCA2 - 0xC9F];
    u8 unkCA2; /* 0xCA2 */
    u8 padCA3[0xCA8 - 0xCA3];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB6 - 0xCB4];
    u8 unkCB6; /* 0xCB6 */
    u8 unkCB7; /* 0xCB7 */
    u8 padCB8[0xCBC - 0xCB8];
    f32 unkCBC[3]; /* 0xCBC */
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA[4]; /* 0xCDA */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 padCE3[0xCE4 - 0xCE3];
    u8 unkCE4; /* 0xCE4 */
    u8 unkCE5; /* 0xCE5 */
    u8 unkCE6; /* 0xCE6 */
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCFC - 0xCE8];
    s16 unkCFC; /* 0xCFC */
    u8 padCFE[0xCFF - 0xCFE];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD18 - 0xD0B];
    f32 unkD18; /* 0xD18 */
    f32 unkD1C; /* 0xD1C */
    f32 unkD20[3]; /* 0xD20 */
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD32 - 0xD2E];
    u8 unkD32; /* 0xD32 */
    u8 padD33[0xD39 - 0xD33];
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
    u8 unkD6E; /* 0xD6E */
    u8 padD6F[0xD78 - 0xD6F];
    s16 unkD78; /* 0xD78 */
    s16 unkD7A; /* 0xD7A */
    u8 padD7C[0xD81 - 0xD7C];
    u8 unkD81; /* 0xD81 */
    u8 padD82[0xD84 - 0xD82];
    u8 unkD84; /* 0xD84 */
    u8 unkD85; /* 0xD85 */
    s8 unkD86; /* 0xD86 */
    s8 unkD87; /* 0xD87 */
    u8 padD88[0xD89 - 0xD88];
    u8 unkD89; /* 0xD89 */
    u8 padD8A[0xD8B - 0xD8A];
    u8 unkD8B; /* 0xD8B */
    u8 padD8C[0xD92 - 0xD8C];
    u8 unkD92; /* 0xD92 */
    u8 padD93[0xFD1 - 0xD93];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE8 - 0xFD5];
    s8 unkFE8; /* 0xFE8 */
    u8 unkFE9; /* 0xFE9 */
    u8 padFEA;
    u8 unkFEB; /* 0xFEB */
    u8 unkFEC; /* 0xFEC */
    u8 unkFED; /* 0xFED */
    u8 unkFEE; /* 0xFEE */
    u8 unkFEF; /* 0xFEF */
    s16 unkFF0; /* 0xFF0 */
    s16 unkFF2; /* 0xFF2 */
    u8 padFF4[0xFF8 - 0xFF4];
    f32 unkFF8; /* 0xFF8 */
    u8 padFFC[0x1014 - 0xFFC];
    s16 unk1014; /* 0x1014 */
    u8 pad1016[0x103E - 0x1016];
    u8 unk103E; /* 0x103E */
    u8 pad103F;
    struct ActorF2 *unk1040; /* 0x1040 */
    u8 pad1044[0x1050 - 0x1044];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x105C - 0x1054];
    s32 unk105C; /* 0x105C */
    u8 pad1060[0x10C4 - 0x1060];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x113C - 0x10D1];
    f32 unk113C[3]; /* 0x113C */
    u8 pad1148[0x1167 - 0x1148];
    s8 unk1167; /* 0x1167 */
    s32 unk1168; /* 0x1168 */
    u8 pad116C[0x1178 - 0x116C];
    s32 unk1178; /* 0x1178 */
} ActorF2;

/* Members that sit inside members of ActorF2: the kinds that reuse that memory read them through this view (File 2 layout; same actor). */
typedef struct ActorAltF2 {
    u8 pad000[0x1E2 - 0x0];
    u8 unk1E2; /* 0x1E2: byte view of the u16 at 0x1E2 */
    u8 pad1E3[0xAC8 - 0x1E3];
    s16 unkAC8; /* 0xAC8: half view of the word at 0xAC8 */
    u8 padACA[0xBB9 - 0xACA];
    u8 unkBB9; /* 0xBB9: a byte of the flag word at 0xBB8 */
    u8 padBBA[0xBBB - 0xBBA];
    u8 unkBBB; /* 0xBBB: a byte of the flag word at 0xBB8 */
    u8 padBBC[0xCC0 - 0xBBC];
    u8 unkCC0; /* 0xCC0 */
    u8 padCC1[0xD24 - 0xCC1];
    s16 unkD24; /* 0xD24: inside the vector at 0xD20 */
    s16 unkD26; /* 0xD26: inside the vector at 0xD20 */
    s16 unkD28; /* 0xD28: inside the vector at 0xD20 */
    u8 padD2A[0xD30 - 0xD2A];
    f32 unkD30[3]; /* 0xD30: inside the members at 0xD39 and 0xD3D */
    u8 padD3C[0xD3F - 0xD3C];
    u8 unkD3F; /* 0xD3F: the low byte of the pair at 0xD3E */
    u8 padD40[0xD80 - 0xD40];
    s16 unkD80; /* 0xD80: the halfword over bytes 0xD80 and 0xD81 */
} ActorAltF2;

/* One entry of the non-player character table D_003614F0 (stride 0x78): its flag halfword at 0x22. */
typedef struct {
    u8 pad0[0x22];
    u16 flags; /* 0x22 */
    u8 pad24[0x78 - 0x24];
} NpcRecord;

/* Puts the actor into the given state: when it is not frozen (flag 0x8000000), a change of state restarts its action
   steps, and it is shown. */
static inline void ActorF2_EnterState(ActorF2 *a, u8 state) {
    if (!(a->unkBB8 & 0x08000000)) {
        if (a->unkFD3 != state) {
            a->act[0] = 0;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
        }
        a->unkFD3 = state;
        a->visible = 1;
    }
}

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
