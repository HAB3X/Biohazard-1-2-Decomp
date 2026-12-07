#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
extern u8 D_006DC2D8[];
extern u8 D_006DC328[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void play_paired_related_actor_motion_then_consume_pending_interaction_on_self_completion(DrawObjFull *o);

void play_paired_related_actor_motion_then_consume_pending_interaction_on_self_completion(DrawObjFull *o) {
    DrawObjFull *r = Char_GetLinked(o);

    o->unk54A |= 0x18;
    o->unk54A |= 0x4000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unkBA0 |= 0x8000000;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
    case 1:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        Char_StartMotionRef(r, 0.0f, 10.0f, D_006DC328);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(r, 1.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->unkBA0 &= ~0x8000000;
            Char_DoZoneAction(o, 0);
        }
        break;
    }
}
