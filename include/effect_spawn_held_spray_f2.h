/* FILE 2 ONLY | include > effect_spawn_held_spray_f2.h */
#ifndef EFFECT_SPAWN_HELD_SPRAY_F2_H
#define EFFECT_SPAWN_HELD_SPRAY_F2_H

#include "common.h"
#include "effect.h"
#include "effect_table.h"
#include "vu0.h"

/* An effect and which of its looks. */
typedef struct {
    u8 id;
    u8 variant;
} EffectPick;

extern Obj250L *gEffectListHead[2]; /* the first effect of each of the two lists in use */
extern EffectPick gHeldSprays[]; /* four in turn for each spray */
extern u8 gEffectMasks[];

Obj250L *Effect_AllocForId();
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition();
void Effect_InitParts();
s32 Effect_Free();
void Effect_DrawQueuedPart();
void Effect_UpdateHeldSpray();

/* The switch in Effect_SpawnHeldSpray's last argument; the rest of it is the turn, 0 to 3. */
#define HELD_SPRAY_ANOTHER 0x80000000

void Effect_SpawnHeldSpray(void *owner, Mat44 *m, Vec3 *pos, s32 spray, u32 turnAndSwitch);

#endif
