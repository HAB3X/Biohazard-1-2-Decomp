/* FILE 2 ONLY | game > enemies > crow > crow_attack_and_choose_f2.c */
/* File 2's crow: its attack (action 2) and two of its pieces, its landing, the choice of what to do about its
   target, its step timers and its model parts.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"
#include "enums/act_crow.h"
#include "enums/floor_kind.h"

/* A thing that moves by a velocity and an acceleration and spins. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    s16 unkC;           /* 0x0C */
    s16 timer;          /* 0x0E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0xD18 - 0xD8];
    f32 velocity[3];    /* 0xD18 */
} TurnView;
void func_005B8020(ActorF2 *a);
void Crow_StartActionF2(TurnView *t, s32 act, s32 step);
s8 Actor_AdvanceMotionTracks(TurnView *t, f32 speed);
void Crow_SetMotion(TurnView *t, s32 a, f32 b);
void Actor_SetTrackRestartMarks(TurnView *t);
extern void (*D_0071A1C8[])(Thing *);
s32 Enemy_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void Crow_StartStepTimersF2(Thing *t);

/* Action 2 of the crow, attacking: when it has a target it runs the function of its current step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_AttackF2(Thing *t) {
    if (t->target != NULL) {
        D_0071A1C8[t->act[1]](t);
    }
}

/* Attack piece 4 of the crow: it moves by its velocity and acceleration and spins; when the time is up it stops,
   starts motion 0xC and goes to the next piece.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_AttackSpinFall(TurnView *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    Vec3_Add(t->pos, t->pos, t->velocity);
    Vec3_Add(t->velocity, t->velocity, t->accel);
    func_005B8020((ActorF2 *)t);
    t->rot[0] = t->rot[0] + t->rotVel[0];
    if (--t->timer <= 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[0] = 0;
        SetVector((Vec3 *)t->accel, 0.0f, D_00239D7C, 0.0f);
        SetVector((Vec3 *)t->velocity, 0.0f, 0.0f, 0.0f);
        Crow_SetMotion(t, 0xC, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Attack piece 5 of the crow: it keeps moving; when its motion ends it turns round, starts motion 7 and goes to
   action 1, step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_AttackTurnAway(TurnView *t) {
    Vec3_Add(t->pos, t->pos, t->velocity);
    Vec3_Add(t->velocity, t->velocity, t->accel);
    func_005B8020((ActorF2 *)t);
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        t->rot[1] = t->rot[1] + 0x8000;
        Crow_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Crow_StartActionF2(t, 1, 8);
    }
}

/* Keeps the crow at or above its floor limit, finds the floor 500 game units above its position down to it, and starts
   Effect_SpawnForEnemy when it dropped through that floor (kind 0x81) this frame. The same as Actor_CheckSpecialFloor.
   Games: File 2 only.
   Versions: Japanese. */
void func_005B8020(ActorF2 *a) {
    u8 kind;
    Vec3 probe;

    if (a->floorKind != FLOOR_KIND_NONE) {
        if (!(a->floorY < a->pos[1])) {
            a->pos[1] = a->floorY;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            Effect_SpawnForEnemy((Enemy *)a, 0);
        }
    }
}

/* When the crow's timer is set and it has fallen to its resting height, it runs its landing and clears the timer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_LandWhenOnFloor(Thing *t) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the test reads through
       an integer address, so the store does not share its base register. */
    if (t->timer0 != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        Effect_SpawnForEnemy(t, 0);
        t->timer0 = 0;
    }
}

/* Chooses what the crow does about its target: it keeps flying (action 1, step 8) when the target is in a state it
   ignores, is not noticed within 800 game units or interests it little; otherwise it attacks (action 2), with step 0
   ten
   times in 16. With its timer set it climbs away.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_ChooseActionF2(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->timer3 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else {
            if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250 || (target->status & 0x8DC8)) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if (Enemy_Notices(t, target, 0x10000, 10, 800.0f) == 0) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if ((random_number(1) & 0xF) < 10) {
                t->act[0] = CROW_ACT_ATTACK_F2;
                t->act[1] = 0;
            } else {
                t->act[0] = CROW_ACT_ATTACK_F2;
                t->act[1] = 1;
            }
        }
        Crow_StartStepTimersF2(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Reads the step of a flying crow with a target and drops it. The read only keeps the registers as the original had
   them.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Crow_CheckStepDoesNothingF2(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the
               step whose one case returns: only the step's load is left */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Sets the timers a step starts with: in action 1 a random wait at step 0 and two to ten seconds at step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_StartStepTimersF2(Thing *t) {
    u8 phase;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 8:
            t->timer1 = ((random_number(1) & 0xFFFF) % 9 + 2) * 0x3C / gFrameStep;
            break;
        }
        break;
    case CROW_ACT_ATTACK_F2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    Crow_CheckStepDoesNothingF2(t);
}

/* Shows one of the crow's first two model parts and hides the other, by the motion and, for three motions, by the
   frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_ShowModelPartsF2(DrawObjFull *o) {
    switch (o->unk1F2) {
    case 0x96:
        if (o->unk1E4 < 10.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->unk1E4 < 1.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->unkF4[0] = 0;
        o->unkF4[1] = 1;
        break;
    default:
        o->unkF4[0] = 1;
        o->unkF4[1] = 0;
        break;
    }
}
