/* FILE 2 ONLY | game > enemies > crow > crow_attack_and_choose_f2.c */
/* File 2's crow: its attack (action 2) and two of its pieces, its landing, the choice of what to do about its
   target, its step timers and its model parts.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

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

/* Action 2 of the crow, attacking: when it has a target it runs the step it is in, from its list of attack steps (step
   0 a dive and peck, step 1 a dive that clings on, step 2 the pecking while it clings).
   Runs once a frame while File 2's crow attacks; you see it dive at someone.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_AttackF2(Thing *t) {
    if (t->target != NULL) {
        D_0071A1C8[t->act[1]](t);
    }
}

/* Attack piece 4 of the crow, after a dive: it moves on by its speed, which changes each frame by a set amount, and
   spins nose over tail; it also checks for water below it (func_005B8020). When its timer runs out it stops spinning,
   starts to fall gently, plays motion 0xC (its recovery) and goes on to the next piece.
   Runs once a frame in that piece of attack steps 0 and 1; you see the crow tumble after its dive.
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

/* Attack piece 5 of the crow: it keeps moving and checks for water below it; when its motion ends it turns half
   round, starts its flying motion (7) and goes back to flying after its target (action 1, step 8).
   Runs once a frame in the last piece of attack steps 0 and 1; you see the crow fly off to come round again.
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

/* Keeps the crow from sinking below its floor, then looks for a water surface (floor kind 0x81, water) below a point
   500 game units above the crow. When the crow has dropped through that surface this frame, it starts
   Effect_SpawnForEnemy (still machine code; with the water test before it, most likely the splash). The same as
   Actor_CheckSpecialFloor in player_36_f2.c.
   Runs once a frame while the crow tumbles at the end of a dive (Crow_AttackSpinFall, Crow_AttackTurnAway).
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

/* When the crow's first timer is not 0 and it has come down to the water surface that func_005B8020 found, it starts
   Effect_SpawnForEnemy (still machine code; most likely the splash) and sets the timer back to 0, so it happens once.
   No C code calls it; the game reaches it from code still in machine code.
   Name: worked out from what it does ("land" is a guess from the height test).
   Games: File 2 only.
   Versions: Japanese. */
void Crow_LandWhenOnFloor(Thing *t) {
    /* Code note: the water height is read through a raw memory place, as the original did, so that the rebuilt game
       matches byte for byte; the game plays the same. */
    if (t->timer0 != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        Effect_SpawnForEnemy(t, 0);
        t->timer0 = 0;
    }
}

/* Chooses what the flying crow does about its target. With its stir timer set it climbs away (action 1, step 10). It
   keeps flying (action 1, step 8) when its interest in the target is under 250 (of 8191), when the target has any of
   seven status marks (for a character down or badly off), or when it does not notice the target within 800 game units.
   Otherwise it attacks (action 2): a dive and peck (step 0) ten times in 16, else a dive that clings on (step 1).
   Runs when a flying crow's time is up; no C code calls it (File 2's chase step is still machine code).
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

/* Does nothing the player can see: it looks at how far through its step a flying crow with a target is, and does
   nothing with the answer. Left over in the original game.
   Called by Crow_StartStepTimersF2 each time the crow starts a step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Crow_CheckStepDoesNothingF2(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            /* Code note: a choice with one case that only returns, as the original was built; the game plays the
               same. */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Sets the timers a step starts with: in action 1 a random wait at step 0 (standing) and two to ten seconds at step 8
   (flying after its target); every other step starts at 0.
   Runs each time File 2's crow starts a step (Crow_ChooseActionF2, Crow_StartActionF2 and others); a flying crow
   chooses again when its time is up.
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

/* Shows one of the crow's two body models and hides the other, by the motion playing and, for three motions, by the
   frame: motion 0x96 shows the second until frame 10; motions 0x12C and 0x12D show it on their first frame only;
   motions 0x64 to 0x6A always show it; every other motion shows the first. Which animations those numbers are is not
   known yet.
   Runs once a frame for the crow's drawing; no C code calls it (the File 2 update that does is still machine code).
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
