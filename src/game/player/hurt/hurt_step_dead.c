/* BOTH GAMES | game > player > hurt > hurt_step_dead.c */
/* GAME.BIN: the players' action states that play set motions (at doors, at room objects, with the weapon in hand, when
   hit), an enemy's motion variants, item slots and two game state steps. */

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
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "caterpillar.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_effects_decls.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_step_dead_decls.h"
#include "enums/actor_type.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Sets up an actor whose health is gone, then ticks its animation with its root movement cleared.
   Both games. */
void Char_StepDead(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= VER(0x120, 0x140);
        o->unk_D10 = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        Actor_ClearTrackRestartMarks(&o->actor);
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Cries out, plays motion D_006D5818 and goes on to step 0x81.
   Both games. */
void tick_secondary_three_motion_30C(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_random_actor_sound_variant(o);
    case 1:
        o->act[2]++;
        o->motionKind = 0x27;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 2:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5818);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        Char_SendUpdate(o, 1);   /* File 2 also sends its new state */
#endif
        break;
    }
}

/* Hit by the character 0x148 and 0x149 name: turns its back to it and plays the reaction of its motion set, then
   goes on to step 0x4A. Without such a character it stands.
   File 1 only. */
void Actor_StepHitTurnAway(DrawObjFull *o) {
    DrawObjFull *p;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            o->rot[1] = (s16)Geom_HeadingTo(o->pos, p->pos) + 0x8000;
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E30 + (u8)o->motionGroup * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 0x1EU : 0x3CU;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        or_primary_motion_track_flags_82(o);
        break;
    }
}

/* Killed by the character 0x148 and 0x149 name: turns to face it or its back to it, whichever is nearer, plays that
   reaction, drops what it holds and dies (action 4 step 4).
   File 2 sets move flags 0x1F, status 0x140 and then 0x400000, and dies in action 4 step 8.
   Both games. */
/* match: the yaw index is computed before the yaw store in the near branch and after it in the far branch, as in the
   original; the +0x8000 stays a plain add. */
void Actor_StepHitThenDie(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= VER(8, 0x1F);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E40 + idx * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->status |= VER(0x120, 0x140);
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = VER(4, 8);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->status |= 0x400000;
#endif
        Char_SendUpdate(o, 1);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* As Actor_StepHitThenDie for the character 0x14A and 0x14B name, with other motions, and o stands up
   again.
   File 1 only. */
void Actor_StepHitByOwner(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 3 + 1;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 3 + 2;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E00 + idx * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* As Actor_StepHitThenDie, with the motions of D_006D6EB0.
   File 1 only. */
void Actor_StepHitThenDieB(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6EB0 + idx * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->status |= 0x120;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_SendUpdate(o, 1);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}
