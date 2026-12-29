/* BOTH GAMES | include > not_sorted_yet_decls.h */
#ifndef NOT_SORTED_YET_DECLS_H
#define NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "effect.h"

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2: its model */
    u32 unk4;           /* 0x4: flags */
    Obj250L *owner;     /* 0x8 */
} ContactPart;

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4: model */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6: id */
    u8 unk7;
} ContactPartDef;

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12: its time */
} ContactDef;

extern u32 D_00387F50[];
extern u8 D_006D54C0[];
extern Vec3 gSlidingModelHome;
extern s32 D_006D67C4[];
extern u16 D_0023A794[4];
extern u16 D_0023A798[4];
extern s32 D_003639A0[]; /* [0]: lights */
extern s32 D_0036399C[];
extern s32 D_003639A4[];
void Material_AnimateFrames(MaterialAnim *o);
void ColorProg_TickGlobal(Obj250L *p);

extern Vec3 D_006D7B18;
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel);
void *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
ContactPart *Effect_TakePart(void);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 frames);
void Char_StepWalk(DrawObjFull *o);

void Effect_InitSpinningParticle();
void Effect_Release();
void Effect_UpdateScatteredFragment();
void Effect_InitSpinningParticle();
void Effect_ReturnToPool();
void Effect_UpdateScatteredFragment();

#endif
