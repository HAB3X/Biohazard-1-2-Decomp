/* BOTH GAMES | include > thanatos_scripted_steps_decls.h */
#ifndef THANATOS_SCRIPTED_STEPS_DECLS_H
#define THANATOS_SCRIPTED_STEPS_DECLS_H

#include "common.h"
#include "thing.h"
#include "scripts_12_f1_decls.h"
#include "effect.h"
#include "leechman.h"

typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[VER(0xC44, 0xC60) - 0xD8];
    Vec3 goal;              /* 0xC44 / 0xC60 */
    u8 padC50[VER(0xD58, 0xD74) - VER(0xC50, 0xC6C)];
    f32 vel[3];             /* 0xD58 / 0xD74 */
} JumpAtView;


extern Thing *gScriptedThanatosTarget;
extern DrawObjFull gPlayers[];
s32 func_006DE5A0(Thing *t);
#endif
