/* BOTH GAMES | game > player > hurt > hurt.c */
/* Falling, getting up, being shoved and dying. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "doormot.h"
#include "effect.h"
#include "zone.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "giant_moth.h"
#include "hurt_terminal_step.h"
#include "game_player_hurt_decls.h"
#include "shared_decls.h"
#include "game_player_hurt_types.h"
#include "game_partner_ai_decls.h"
#include "game_effects_decls.h"
#include "game_player_hurt_f1_decls.h"
#include "game_player_decls.h"
#include "hurt_decls.h"
#include "enums/condition.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Character fields these handlers share, named by what they hold. */
#define V(o) ((CharView *)(o))
/* The character index, as a row number. */
#define CHAR_KIND(o) ((u8)(o)->motionGroup)


/* Sets up an actor forced to zero health: flags it, drops its held items and moves it to action 4.
   File 1 only. */
void Actor_StartDead(DrawObjFull *o) {
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->status |= 0x40000800;
        o->hp = 0;
        o->status |= 0x20;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_SendUpdate(o, 1);
        break;
    }
}

/* Clears the character's status (Char_Recover 3) and puts it back in action 1, step 0 with motion 0x2050.
   File 1 only. */
void Char_RestoreBaseMotion(DrawObjFull *o) {
    o->noHitTimer = 0xFF;
    Char_Recover(o, 3);
    o->motionKind = 0;
    o->actionFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
    Actor_SetTrackRestartMarks(o);
}

/* Plays the get-up motion after a fall, cut short when in danger, and returns to the idle state.
   Both games; File 2 moved one status bit and can skip the blend.
   Both games. */
void Char_StepGetUp(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0x10;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->status |= VER(0x2000000, 0x8000);   /* File 2 moved this bit */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1F;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        /* File 2 starts the motion without a blend when act[3] is set. */
        Char_StartMotion(o, o->act[1] == 0x11 ? 0x103F : 0x1041, 0.0f, VER(10.0f, o->act[3] != 0 ? 0.0f : 10.0f));
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        if (gOptionsHalfRate[0] != 0) {
            d = V(o)->motionLength / 2.0f;
        } else {
            d = V(o)->motionLength;
        }
        o->tiltStep = -1.0f * (1.0f / d);
        Player_SetHealthClass(o);
        o->prevCondition = o->condition;
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        switch (o->condition) {
        case CONDITION_DANGER:
            if (o->act[1] == 0x11) {
                if (!(o->motionTracks[0].frame < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            } else {
                if (!(o->motionTracks[0].frame < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            }
            break;
        }
        break;
    case 0xFF:
    default:
        o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Jumps up (8 a frame, falling by 3 a frame each frame; both halved at the full frame rate), drops to 40 above the
   floor, plays the landing motion 0x1042 with its dust effect and knocks the character down.
   File 2 clears the track banks instead of starting them after the motion, and knocks it down with its own routine
   (Char_FallByHitSide, with 0).
   Both games. */
void Char_StepFallAndKnockDown(DrawObjFull *o) {
    f32 jump;
    f32 gravity;
    f32 h;
    u8 kind;

    jump = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
    gravity = 3.0f / (f32)(gOptions.halfRate ? 1 : 2);
    o->moveFlags |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023A888);
        VER(Actor_SetTrackRestartMarks(o), Actor_ClearTrackRestartMarks(&o->actor));
        o->vel[1] = jump;
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < 32.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        h = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - kOneTenth;
        o->vel[1] -= gravity;
        o->pos[1] += o->vel[1];
        if (o->pos[1] + o->vel[1] < 40.0f + h) {
            o->act[2]++;
            o->pos[1] = 40.0f + h;
        }
        break;
    case 4:
        o->act[2]++;
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        Effect_Spawn41AtActor(o);
        o->moveFlags &= ~2;
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        o->moveFlags &= ~2;
        break;
    case 6:
    case 0xFF:
#ifdef VERSION_F2
        Char_FallByHitSide(o, 0); /* File 2 knocks it down with its own routine */
#else
        Char_KnockDown(o);
#endif
        o->moveFlags &= ~2;
        break;
    }
}

/* Walks to the door spot, plays the door motion and applies the knock and damage on its hit frame.
   File 1 only. */
void Char_StepDoorHit(DrawObjFull *o) {
    s16 hp;

    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
            o->motionKind = 0xA;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x202D, 0.0f, -10.0f);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    case 2:
        if (Motion_PassesFrame(o, 0, 0.0f, o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (Motion_PassesFrame(o, 0, 10.0f, o->motionSpeed)) {
            Effect_SpawnDoorBreak(o->doorModel);
            construct_positioned_dual_pool_transient(
                (Thing *)o, D_00470090.partMtx[(u8)o->doorModel].m[3]);
            V(o)->knockLatch = 0;
            V(o)->contact[0] = 0xFF;
            V(o)->contact[1] = 0xFF;
            V(o)->contact[2] = 0xFF;
            V(o)->contact[3] = 0xFF;
            /* match: the damage and the next state are written through integer addresses (a view member makes an
               address register). */
            *(s32 *)((s32)o + 0x138) = (s32)(D_00239DD4 * (f32)o->maxHp);
            *(u8 *)((s32)o + 0x13D) = 0;
            V(o)->knockPower = 2;
            V(o)->knockKind = 0xB;
            /* match: written through the raw address; the view member makes the compiler load the maximum health
               early. */
            *(f32 *)((u8 *)o + 0x12C) = 0.0f;
            *(f32 *)((u8 *)o + 0x130) = 0.0f;
            *(f32 *)((u8 *)o + 0x134) = 1.0f;
            flvecRotY(V(o)->knockDir, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + 0x8000) / 65536.0f);
            hp = o->hp;
            Player_StartVibration(o, 3);
            if (Char_ChangeHealthIfOurs(o, *(u16 *)&V(o)->knockDamage, 0)) {
                o->hp = 0;
                if (hp > 1) {
                    o->hp = 1;
                }
            }
            o->act[0] = 3;
            o->act[1] = V(o)->knockNextState;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    }
}

/* Turns with or against the actor in contact, plays the drop motions for its front or back and ends in substate
   0x4A.
   Both games. */
void Char_StepSideDrop(DrawObjFull *o) {
    DrawObjFull *t;
    f32 d;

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
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        or_primary_motion_track_flags_82(o);
        if (Char_IsInFrontOf(o, t, 0)) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + CHAR_KIND(o) * 0x18);
            o->rot[1] = t->rot[1];
        } else {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 1) * 8);
            o->rot[1] = t->rot[1] + 0x8000;
        }
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -30.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 2) * 8);
        break;
    case 3:
        if (V(o)->motionEvents & 0x10) {
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            d = gOptionsHalfRate[0] ? 15.0f : 30.0f;
            o->pushLocal[1] = -52.0f / d;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Turns to face the actor in contact, plays the shove reaction for its side, then knocks the character down. File 2
   also sets move flag 0x10, and knocks it down with its own routine (Char_FallByHitSide, with 1). File 2 has three
   copies of this step; this is the first (0x005A0250).
   Both games. */
void Char_StepShoved(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= VER(8, 0x18);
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
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        side = !(V(o)->facingFlags & 0x80);
        yaw = Geom_HeadingTo(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E90 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local, D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local, D_00239CDC);
        }
#ifdef VERSION_F2
        Char_FallByHitSide(o, 1);
#else
        Char_KnockDown(o);
#endif
        break;
    }
}

#ifdef VERSION_F2
/* Char_StepShoved with the side picked at random and its own table of motions (D_007190E0).
   File 2 only. */
void func_005A1EA0(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= VER(8, 0x18);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        side = random_number(1) & 1;
        yaw = Geom_HeadingTo(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007190E0 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239CDC);
        }
        Char_FallByHitSide(o, 1);
        break;
    }
}
#endif

/* File 2 sets move flag 0x10 too, keeps its fields 0x18 later (two fewer at 0x544) and knocks down with its own
   routine.
   Both games. */
void Actor_StepKnockdownByHitter(DrawObjFull *o) {
    u8 *p;
    s16 d;
    s16 idx;

    o->moveFlags |= VER(8, 0x18);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            d = Geom_HeadingTo((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((f32)(s16)(d - o->rot[1])) < 16384.0f) {
                idx = FIELD(o, u8, VER(0xB99, 0xBB1)) * 2;
                o->rot[1] = d;
                o->act[3] = 0;
            } else {
                idx = FIELD(o, u8, VER(0xB99, 0xBB1)) * 2 + 1;
                o->rot[1] = d + 0x8000;
                o->act[3] = 1;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6ED0 + idx * 8);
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
        o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        if (o->act[3] == 0) {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239CDC);
        } else {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239DD8);
        }
        VER(Char_KnockDown(o), Char_FallByHitSide(o, 1));
        break;
    }
}

/* Plays the fall of a character without health, then its lying motion; our own also plays a sound.
   Both games. */
void Char_StepDeathFall(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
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
        case 1:
            o->act[2]++;
            or_primary_motion_track_flags_82(o);
            switch (o->motion) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (o->condition) {
                case CONDITION_FINE:
                case CONDITION_CAUTION:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case CONDITION_DANGER:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            if (gOptionsHalfRate[0] != 0) {
                d = V(o)->motionLength / 2.0f;
            } else {
                d = V(o)->motionLength;
            }
            o->tiltStep = 1.0f / d;
            break;
        case 2:
            if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
                o->act[2]++;
            }
            break;
        case 3:
            o->act[2]++;
            set_head_node_height_by_mode(o, 0);
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, o->act[3] ? 0x1044 : 0x1043, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            if (is_locally_controlled_actor(o) == 1) {
                gGame.ownCharOut = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 4:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        }
    }
}

/* A player dying as if hit from behind: leaves its room, plays our own player's sound 0, sets the hit's direction to
   half a turn off its heading and leaves the motion to Char_StepStruck.
   File 1 only. */
void Player_DieAsIfHitFromBehind(DrawObjFull *o) {
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0xA0;
            o->status |= 0x120;
            o->unk_D10 = 1;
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
            o->hitterType = 0xFF;
            o->hitterIndex = 0xFF;
            o->hitterOwnerType = 0xFF;
            o->hitterOwnerIndex = 0xFF;
            o->hitStrength = 2;
            o->hitMotion = 0xB;
            o->hitDir[0] = 0.0f;
            o->hitDir[1] = 0.0f;
            o->hitDir[2] = 1.0f;
            /* match: the integer address; a plain &FIELD() keeps o + 0x12C in a register from the stores above on. */
            flvecRotY((f32 *)((s32)o + 0x12C), D_00239D30 * (f32)(s32)(u16)(o->rot[1] + 0x8000) / 65536.0f);
            break;
        case 0xFF:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        }
        if (o->act[2] != 0xFF) {
            Char_StepStruck(o);
        }
        o->motionKind = 0xA0;
        o->status |= 0x120;
    }
}
