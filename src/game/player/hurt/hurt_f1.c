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

   Games: File 1 only.
   Versions: Japanese. */
void Actor_StepFall(DrawObjFull *o) {
    u8 floor = 0;

    /* For this frame: it keeps its floor, nothing can hit it, its animation moves it its own distance, bit 0x10 (not
       known yet). */
    o->moveFlags |= 0x1E;
    o->unk31[1] = 0xFF; /* the no-hit timer: it can never be hit while it falls */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    /* Piece 0: clear its animation's own move for this frame, choose the way down, cry out, and start the falling
       animation (one table of animation numbers for water and the deadly fall, another for a floor below; the
       deadly fall also plays the sixth sound of its own sound set). */
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        *(f32 *)&o->unk4E4[0] = 0.0f;
        *(f32 *)&o->unk4E4[1] = 0.0f;
        *(f32 *)&o->unk4E4[2] = 0.0f;
        if (o->inWater) {
            Vec3 spot = D_006D6F00;
            flvecRotY(&spot.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
            spot.x += o->pos[0];
            spot.y += o->pos[1];
            spot.z += o->pos[2];
            Coll_GetFloorHeight(&spot.x, &floor, 0x81);
            o->act[3] = floor != 0x81;
            o->act[2] = 10;
        } else {
            Vec3 spot = *(Vec3 *)o->pos;
            spot.y -= 200.0f;
            Coll_GetFloorHeight(&spot.x, &floor, 0xFF);
            if (floor != 0xFF) {
                o->act[2] = 20;
            } else {
                o->act[2] = 30;
            }
        }
        request_random_actor_sound_variant(o);
        Effect_RecordHeight(o);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[2]) {
        case 10:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            break;
        case 20:
            Char_StartMotionRef(o, D_006DC210, 0.0f, 0.0f);
            break;
        case 30:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            request_class0_actor_sound(o, 5);
            break;
        }
        Actor_SetTrackRestartMarks(o);
        break;
    case 10:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        if (o->act[3] != 0) {
            *(f32 *)&o->unk4E4[0] = 0.0f;
        }
        break;
    case 11:
        o->act[2]++;
        *(f32 *)&o->unk4E4[0] = 0.0f;
        *(f32 *)&o->unk4E4[1] = -18.0f / (gOptions.halfRate ? 1 : 2);
        *(f32 *)&o->unk4E4[2] = 0.0f;
        break;
    case 12:
        *(f32 *)&o->unk4E4[1] += -5.0f / (gOptions.halfRate ? 1 : 2);
        if (o->pos[1] + *(f32 *)&o->unk4E4[1] <= o->waterY) {
            *(f32 *)&o->unk4E4[0] = 0.0f;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            *(f32 *)&o->unk4E4[2] = 0.0f;
            o->pos[1] = o->waterY;
            o->act[2]++;
            play_footstep_sound(o, 2);
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        Eff_SpawnWaterSplash(o, 1);
        break;
    case 14:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 15:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_SendUpdate(o, 1);
        break;
    case 20:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 21:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        Effect_Spawn41AtActor(o);
        o->moveFlags &= ~2;
        break;
    case 22:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        o->moveFlags &= ~2;
        break;
    case 23:
        Char_KnockDown(o);
        o->moveFlags &= ~2;
        break;
    case 30:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            ModelRoot *root;
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 60 : 120;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        }
        break;
    case 31:
        if (--o->timer0 != 0) {
            ModelRoot *root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        } else {
            *(f32 *)&o->unk4E4[0] = 0.0f;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            *(f32 *)&o->unk4E4[2] = 0.0f;
            o->status |= 0x120;
            o->hp = 0;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 5;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->status |= 0x1000;
            Char_SendUpdate(o, 1);
        }
        break;
    }
}
