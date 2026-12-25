/* FILE 1 ONLY | game > player > hurt > hurt_f1.c */
/* A character falling off an edge after a hit (action 3, step 0x15 of File 1): into water, onto a floor below, or
   into a drop with no floor, where it dies.

   Games: File 1 only.
   Versions: Japanese. */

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

/* The model's root part, whose offset the deadly fall moves down. */
typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} ModelRoot;


/* A character falls off an edge. It looks where it will land and takes one of three ways:
   - in water: it checks the spot just ahead (D_006D6F00, turned to its heading) for water floor (kind 0x81), drops
     until it reaches the water's surface, splashes, and goes on wading (action 1, step 0x4A, the water walk);
   - a floor less than 200 game units below: it falls, lands (animation 0x1042) and is knocked down;
   - no floor within 200 below: it falls, its model drops out of sight for 2 seconds, and it dies (action 4, step 5).
   Runs every frame while the character is in action 3, step 0x15 (Char_RunActionThree); you see it fall. In: o, the
   character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 choose; 0xA to 0xF into water; 0x14 to 0x17 onto a floor; 0x1E and 0x1F the deadly fall.
   Speeds are in game units a frame, written for the game's 30 frames a second and halved at 60 (the `/ 2`,
   File 2's COLLECTION only).
   Code note: a draft, not yet rebuilt byte for byte (about 40 machine words come out in another order). The game
   uses the original machine code meanwhile. For programmers: the original fills the case chain's delay slots with
   the next case value; what makes the compiler do that is not found yet.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Actor_StepFall(DrawObjFull *o) {
    u8 floorKind = 0;
    Vec3 ahead;
    Vec3 below;
    ModelRoot *root;

    /* For this frame: it keeps its floor, nothing can hit it, its animation moves it its own distance, bit 0x10 (not
       known yet). */
    o->moveFlags |= 0x1E;
    o->unk31[1] = 0xFF; /* the no-hit timer: it can never be hit while it falls */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    /* Piece 0: clear its animation's own move for this frame, choose the way down, cry out, and start the falling
       animation (one table of animation numbers for water and the deadly fall, another for a floor below; the
       deadly fall also plays the sixth sound of its own sound set). */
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
    /* Piece 0xA: the falling animation plays; with no water just ahead (act[3] 1) its move along x is cleared. */
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        if (o->act[3] != 0) {
            o->unk4E4[0] = 0;
        }
        return;
    /* Piece 0xB: start dropping at 18 a frame (9 only at 60 a second). */
    case 0xB:
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        *(f32 *)&o->unk4E4[1] = -18.0f / (f32)(gOptions.halfRate ? 1 : 2);
        o->unk4E4[2] = 0;
        return;
    /* Piece 0xC: drop faster each frame until it reaches the water's surface (waterY); then a splash sound. */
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
    /* Pieces 0xD and 0xE: the in-water animation 0x1019 (blend 20 frames) with a water splash, played to its end. */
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
    /* Piece 0xF: go on in action 1, step 0x4A. */
    case 0xF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        return;
    /* Pieces 0x14 to 0x17: fall to the end, land (animation 0x1042 and effect 41) and be knocked down; it may leave
       its floor (MOVE_KEEP_FLOOR off) while landing. */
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
    /* Piece 0x1E: when the falling animation ends, the model starts to drop (8 a frame, faster by 2 each frame; half
       of each at 60 a second) for 60 frames at 30 a second (timer0). */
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
    /* Piece 0x1F: keep dropping the model; when the time is up, health 0, drop what it holds, and start dying (action
       4, step 5). Status bits 0x120 and 0x1000: what they are for is not known yet. */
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
