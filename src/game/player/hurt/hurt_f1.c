/* FILE 1 ONLY | game > player > hurt > hurt_f1.c */
/* GAME.BIN (File 1): character action states written from their assembly. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "thing.h"
#include "motion_ref.h"
#include "alpha_hunter_actions.h"
#include "effect_parts.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_hurt_f1_decls.h"
#include "game_effects_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "game_player_decls.h"
#include "hurt_f1_decls.h"

/* The model's root part, whose offset the sinking sequence moves. */
typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} ModelRoot;


/* Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking
   motion, plays it, and ends with the character knocked down.
   File 1 only. */
/* DELAY-SLOT, about 40 words off: the original fills every other delay slot of the case chain with the next case value
   and loads the vector copies and float constants in a different order; next: find what makes the chain fill (default
   placement and case order tried)
   File 1 only. */
#ifdef NON_MATCHING
void Actor_StepFall(DrawObjFull *o) {
    u8 floorKind = 0;
    Vec3 ahead;
    Vec3 below;
    ModelRoot *root;

    /* for this frame: it keeps its floor, nothing can hit it, it moves as far as its animation does, flag 0x10 (not
       known yet) */
    o->moveFlags |= 0x1E;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->inWater != 0) {
            ahead = D_006D6F00;
            flvecRotY(&ahead.x, D_00239D30 * (f32)(u16)o->rot[1] / 65536.0f);
            ahead.x += o->pos[0];
            ahead.y += o->pos[1];
            ahead.z += o->pos[2];
            Coll_GetFloorHeight(&ahead.x, &floorKind, 0x81);
            o->act[3] = floorKind != 0x81;
            o->act[2] = 0xA;
        } else {
            below.x = o->pos[0];
            below.y = o->pos[1];
            below.z = o->pos[2];
            below.y -= 200.0f;
            Coll_GetFloorHeight(&below.x, &floorKind, 0xFF);
            if (floorKind != 0xFF) {
                o->act[2] = 0x14;
            } else {
                o->act[2] = 0x1E;
            }
        }
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        Effect_RecordHeight(&((Enemy *)o)->actor);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[2]) {
        case 0x1E:
            Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_006DC208);
            request_class0_actor_sound(o, 5);
            break;
        case 0x14:
            Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_006DC210);
            break;
        case 0xA:
            Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_006DC208);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        if (o->act[3] != 0) {
            o->unk4E4[0] = 0;
        }
        return;
    case 0xB:
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        *(f32 *)&o->unk4E4[1] = -18.0f / (f32)(gOptions.halfRate ? 1 : 2);
        o->unk4E4[2] = 0;
        return;
    case 0xC:
        *(f32 *)&o->unk4E4[1] += -5.0f / (f32)(gOptions.halfRate ? 1 : 2);
        if (o->pos[1] + *(f32 *)&o->unk4E4[1] <= o->waterY) {
            o->unk4E4[0] = 0;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            o->unk4E4[2] = 0;
            o->pos[1] = o->waterY;
            o->act[2]++; /* on to the next piece */
            play_footstep_sound(o, 2);
        }
        return;
    case 0xD:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Eff_SpawnWaterSplash(o, 1);
        return;
    case 0xE:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        return;
    case 0xF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        return;
    case 0x14:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        return;
    case 0x15:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        Effect_Spawn41AtActor(o);
        o->moveFlags &= ~2;
        return;
    case 0x16:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        o->moveFlags &= ~2;
        return;
    case 0x17:
        Char_KnockDown(o);
        o->moveFlags &= ~2;
        return;
    case 0x1E:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
            o->timer0 = gOptions.halfRate ? 0x3C : 0x78;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
        }
        return;
    case 0x1F:
        if (--o->timer0 != 0) {
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
            return;
        }
        o->unk4E4[0] = 0;
        *(f32 *)&o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0;
        o->status |= 0x120;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->status |= 0x1000;
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    default:
        break;
    }
}
#endif
