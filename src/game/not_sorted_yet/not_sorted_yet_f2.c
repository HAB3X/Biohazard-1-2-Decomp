/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_f2.c */
/* GAME.BIN: File 2 gameplay pieces not yet sorted into their own files: computer characters' ways of moving, taking
   a character out of play, step starters, effect helpers, the zone pool and camera reach tests.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "cri.h"
#include "sce.h"
#include "job.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_set_routes_f2.h"
#include "gamma_hunter_f1.h"
#include "caterpillar_init_f1.h"
#include "game_enemies_common_update_decls.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
#include "not_sorted_yet_f2_decls.h"


void *Effect_SpawnWithDelay(s32 id, void *m, f32 *ofs, s32 counter);
extern u16 gForcedCameraTime[];
extern u8 D_003AEF75[];
void Char_SaveStart(DrawObjFull *o);

typedef struct {
    u8 pad[0xC0];
} ActorC4;

extern ActorC4 D_003B2290[0x80];
extern ActorC4 *D_00386410[0x80];
extern Thing *D_003937A0[0x40];
extern s32 D_0023BD8C;
extern s32 gZoneList;
extern f32 D_006D6CF0[];

Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
Obj250L *Effect_Spawn();
void Char_RunSecondaryAction(DrawObjFull *o);
void Player_StepHeldStill(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern DrawObjFull *gNpcList;
void Effect_FreePartsAndSlotBF2(s32 sound);
void Effect_FreePartsAndSlotCF2(s32 sound);
void Effect_FreePartsAndSlotDF2(s32 sound);

s32 Enemy_PickTarget(Thing *t, s32 a);
void Actor_PlayOrContinueMotion(Thing *t, s32 a);
extern void (*D_0071A2E0[])(Thing *);
f32 Enemy_GetScale(Thing *t);

void Enemy_PlaySoundAtFrame(s32 id, Thing *t, s32 a, s32 b, f32 speed);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

extern u8 *D_00313814[];
void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, f32 size, s32 sound);
struct Shot *Shot_CreateAt();
void Job_SetStepOfOwnJob(DrawObjFull *o, s32 cat, u8 phase);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Enemy_SendChangedMessage(Thing *t, s32 a);
extern void (*D_007173F0[])(Thing *);

/* The task as this reads it. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 slot;            /* 0x03: the item slot it mirrors */
    u8 pad4[4];
    u8 state;           /* 0x08 */
    u8 pad9[2];
    u8 step;            /* 0x0B: the owner's step it was made in */
    u8 padC[6];
    s16 life;           /* 0x12 */
    u8 pad14[0x28 - 0x14];
    DrawObjFull *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;          /* 0x50 */
    u8 pad90[0x115 - 0x90];
    u8 flags;           /* 0x115 */
} MirrorTask;
extern void (*D_0071A190[])(Thing *t);


/* The yaw the character is told to take at walkGoal. */
#define WAY_YAW(o) FIELD(o, s16, 0x1014)

s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);


s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* One of the scenario's enemy set commands (EnemySet_RunScenarioOp runs it for an enemy set, a group of enemies the
   room places): for `x` 0 it starts the set's route (the path its enemies walk) in one of two ways, by `y` (0:
   EnemySet_InitRouteWorkPhase, 1: EnemySet_RunRouteSteps), and answers that one's result; any other `x` or `y`
   answers 0. func_005454A0 is the same code.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00545410(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = EnemySet_RunRouteSteps(a, b);
            break;
        }
    }
    return r;
}

/* The same code as func_00545410 (start an enemy set's route in one of two ways), a second copy that
   EnemySet_RunScenarioOp also uses for another of the scenario's enemy set commands.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005454A0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = EnemySet_RunRouteSteps(a, b);
            break;
        }
    }
    return r;
}

/* Answers entry `idx` of the playing scenario's list of room tasks (small functions a room script can start; one list
   each for End of the Road, Underbelly, Desperate Times, Flashback, Elimination 2 and Wild Things), or nothing (NULL)
   for a scenario with none. The room scripts use it to find the function a new task runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (gOptions.scenario) {
    case SCENARIO_END_OF_THE_ROAD:
        return D_0074ECF0[idx];
    case SCENARIO_UNDERBELLY:
        return D_00750ED0[idx];
    case SCENARIO_DESPERATE_TIMES:
        return D_0074FDC0[idx];
    case SCENARIO_FLASHBACK:
        return D_00750440[idx];
    case SCENARIO_ELIMINATION_2:
        return D_24A628[idx];
    case SCENARIO_WILD_THINGS:
        return D_0076AE20[idx];
    }
    return NULL;
}

/* The last step of an effect: lets go of its parts (the pieces it draws) and frees its place in the effect store.
   One of four copies (A to D) that different effect tables point at. The value handed in is the effect (the code
   still calls it `sound`, an old guess).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotAF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* The same last step as Effect_FreePartsAndSlotAF2 (copy B): lets go of the effect's parts and frees it. The value
   handed in is the effect (the code calls it `sound`).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotBF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* The same last step as Effect_FreePartsAndSlotAF2 (copy C): lets go of the effect's parts and frees it. The value
   handed in is the effect (the code calls it `sound`).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotCF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Action 1 of enemy type 34 (not named yet; row 1 of its action table D_00715C60), every frame while it waits: it
   updates its interest in the players, plays wait animation 0x64 or 0x65 (by its variant's low bit, act[3]) and, each
   time that animation loops (the animation step answers 2), counts its wait down (timer0, frames, 30 a second); at
   the end it starts the wait again. When it picks a target within 250 game units (0xFA) it switches to action 2
   (func_00548D70).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WaitLookingForTarget(Thing *t) {
    s32 n;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xD);
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_PlayOrContinueMotion(t, (t->act[3] & 1) + 0x64);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            n = t->timer0 - 1;
            t->timer0 = n;
            if ((s16)n < 0) {
                t->act[2] = 0;
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            func_00548D70(t, 2);
        }
        break;
    }
}

/* Every frame, the sounds of enemy type 34's wait animations (which sound row that is is not known yet): animation
   0x64 plays its sound at frames 20 and 100, animation 0x65 at frame 40 (Enemy_PlaySoundAtFrame).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayWaitMotionSounds(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    }
}

/* Puts in `out` the point at distance r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then
   returns 0). Distances are in game units. Nothing in our C calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Math_PointTowardIfInReach(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2) {
    Vec3 dir;

    if (r1 + r2 < flAbs(flvecCalcDistance(a, b))) {
        return 0;
    }
    dir.x = b[0] - a[0];
    dir.y = b[1] - a[1];
    dir.z = b[2] - a[2];
    flvecNormalize((f32 *)&dir);
    out[0] = a[0] + dir.x * r1;
    out[1] = a[1] + dir.y * r1;
    out[2] = a[2] + dir.z * r1;
    return 1;
}

/* Reaction 0x17 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xD9, where in File 2 it plays one scripted animation once and then stands (Char_StepScriptedMotionD9), and saves
   where it starts. File 2's copy of Char_StartStepD9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepD9F2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0xB (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDB,
   where it plays a short animation and then stands (Char_PlayShortMotionThenStandF2), and saves where it starts.
   File 2's copy of Char_StartStepDB.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepDBF2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x19 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xDF (walk to a spot and hold an animation, as File 1's Char_WalkToSpotThenHoldMotionWithFlag), variant 0, saves
   where it starts and sends its new action and step to the other players' machines (online). File 2's copy of
   Char_StartStepDFSynced.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepDFSyncedF2(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t); /* remember where it stands as this begins */
    t->act[3] = 0;
    Char_SendUpdate((DrawObjFull *)t, 3); /* (online) send its new action and step to the other players' machines */
}

/* Reaction 0x2C: the same as Char_StartStepDFSyncedF2 (action 1, step 0xDF, the walk to a spot and long hold) with
   variant 1 (which hold the variant picks is not known yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepDFSyncedVariant1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t); /* remember where it stands as this begins */
    t->act[3] = 1;
    Char_SendUpdate((DrawObjFull *)t, 3); /* (online) send its new action and step to the other players' machines */
}

/* Answers which of the room's 3D models sits in place `id` of the room's list of 16 parts that scripts can show, hide
   or move (kept in the room's loaded data), or 0 for a place past 16. File 2's room script ops 0x0B0 and 0x0B1 (the
   functions func_0066FCD0 and func_0066FD10, not named yet) use it. File 2's copy of Room_ModelOfTableEntry.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 resolve_resource_byte_id_table16(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_00313814[0] + 0x8000))[id];
}

/* The every-frame update of enemy type 51 (not named yet; File 2's enemy update table gives it this function): walls
   do not stop it and it is not put on the floor. For variant 0 only (byte 4) it clears its mark 0x100 and sets its
   aim marks by its health (with no health left the players' and partners' aim skips it, marks 1 and 0x200). Then it
   runs the function for its current action (D_007173F0) and, online, tells the other players what changed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunActionTableAndTell(Thing *t) {
    t->moveFlags = 0x17; /* this frame: walls do not stop it, it keeps its floor, nothing hits it, and bit 0x10 */
    t->noFloor = 1; /* it is not put on the floor */
    t->tellOthers = 0;
    if (t->unk4 == 0) {
        t->enemyFlags &= ~0x100; /* mark 0x100 off (what it does is not known yet) */
        if (t->hp <= 0) {
            t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
        } else {
            t->enemyFlags &= ~0x201;
        }
    }
    D_007173F0[t->act[0]](t);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Action 1 of enemy type 51 (row 1 of its action table D_007173F0), every frame. With no health left the enemy cannot
   be hit. Otherwise it can be hit, runs Enemy_FireAtShotSpots (its every-frame work; what that does is not known yet)
   and, when its byte parts[75] is set, Enemy_TakeHitAndMarkDead too. When its health has just run out it goes to
   action 3
   with a wait of 45 sixtieths of a second (0x2D divided by gFrameStep: 22 frames at 30 a second) and tells
   the other players (event 2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepOrDieByHealth(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    } else {
        t->noHitTimer = 0;
        Enemy_FireAtShotSpots(t);
        if (t->parts[75]) {
            Enemy_TakeHitAndMarkDead(t);
        }
        if (t->hp <= 0) {
            t->act[0] = 3;
            t->act[1] = 0;
            t->timer2 = 0x2D / gFrameStep;
            t->tellOthers = 2;
        }
    }
}

/* Only calls Shot_CreateAt (what that does is not known yet). EffectJob_SpawnAtPosition uses it.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_005521B0(void) {
    Shot_CreateAt();
}

/* For shots of kinds 0 and 3 to 5, every frame (Shot_Update runs it): on the shot's first frame it turns on its drawn
   mark, so it shows from then on; later frames do nothing more. File 2's copy of Shot_ShowOnFirstFrame. (The name
   speaks of a character, but it runs for shots.)
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the first-frame test is a switch with one case;
   the game plays the same.
   Games: File 2 only.
   Versions: Japanese. */
void Char_ShowAtActionStart(DrawObjFull *o) {
    switch (o->act[0]) { /* match: a switch with one case (see the code note) */
    case 0:
        o->act[0]++;
        o->visible = 1; /* drawn */
        break;
    }
}

/* Shot kind 2 (Shot_Update runs it every frame): an invisible shot that stays on the held weapon's muzzle while the
   weapon fires (by its use, a spray or a stream; which weapons is not known yet). On its first frame it notes the
   step its owner is in. Each frame it copies the held item's place and turn. It ends (its life set to 1 frame, its
   mark 1 on, and the owner's contact mark 1 cleared) when any of these happens: its own end byte (at 0x13F) is set,
   the item has no model, the owner's shot touched something (the owner's contact mark 1), or the owner leaves that
   step of action 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FollowHeldItemMuzzleF2(MirrorTask *t) {
    DrawObjFull *owner = t->owner;
    ItemObj *item;

    switch (t->state) {
    case 0:
        t->state++;
        t->visible = 0; /* not drawn */
        t->step = owner->act[1];
    case 1:
        if (FIELD(t, u8, 0x13F) != 0 || (item = gRoomItems[t->slot].obj) == NULL || (owner->contactFlags & 1) ||
            owner->act[0] != 2 || owner->act[1] != t->step) {
            t->state++;
            t->flags |= 1;
            t->life = 1;
            owner->contactFlags &= 0xFE;
        } else {
            *(Vec3 *)t->pos = *(Vec3 *)item->pos;
            t->mat = *(Mat44 *)((ItemObj *)gRoomItems[t->slot].obj)->mat;
        }
        break;
    }
}

/* Reaction 0x1A (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xCF, where it walks to a spot and turns a quarter turn there (Char_PlayQuarterTurnAtSpotF2), saves where it starts
   and sends its new action and step to the other players' machines (online).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepCFAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) send its new action and step to the other players' machines */
}

/* An enemy's last step: hides it, sets its byte unk31[1] to 0xFF (as the character steps do each frame; what it does
   is not known yet) and marks its enemy set (the room's record of the group it came from) dead, so the room does not
   bring it back. The game runs it from an action table not yet in C.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EnemySet_HideAndMarkDead(DrawObjFull *o) {
    o->visible = 0; /* not drawn */
    o->unk31[1] = 0xFF;
    gEnemySets[o->character].dead |= 1;
}

/* Puts the character into action 1, step 0xBE, where it walks to a spot, settles onto it while one animation plays
   and then goes on to another step (Char_SlideIntoSpotThenEndAction), saves where it starts and sends its new action
   and step to the other players' machines (online). Nothing in the C code names it, so what starts it is not known
   yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStepBEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) send its new action and step to the other players' machines */
}

/* A job kind that only ends the job (Job_Clear), so it does nothing; File 2's copy of Job_ClearViaTableEntry. Its
   job table is not yet in C, so which kind it is is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_ClearViaTableEntryF2(void *j) {
    Job_Clear(j);
}

/* Moves this console's player's door job (job kind 3) on to its step 7. Step 0x6E of action 1, where the character
   closes a door and turns half round (play_resource_release_descriptors2d7_26e), calls it at its end to tell the door
   job it is done. File 2's copy of Job_SendKind3ToStep7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_SendOwnKind3ToStep7(void *h) {
    Job_SetStepOfOwnJob(h, 3, 7);
}

/* Moves the player's own job of kind 4 on to its step 5 (which job that is is not known yet). Player_DoorSlideOut and
   Player_LiftEnterDown call it when the player goes through a sliding door or into a lift.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_SendOwnKind4ToStep5F2(void *h) {
    Job_SetStepOfOwnJob(h, 4, 5);
}

/* Step 0 of an interaction job (D_007188F0): moves on to step 1 (take hold of the thing), clears its counts and its
   claim marks, sets step 5 (resume or cancel) as the step to come back to, and queues reaction 5 for the character
   (a script takes its controls and a command waits), so the player's character stops answering the controls.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void InteractionJob_BeginAtStep1(Job *j, void *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk7[0] = 0;
    j->unk7[1] = 0;
    j->unk3 = 5; /* the step to come back to: resume or cancel */
    Actor_QueueReaction(o, 5);
}

/* Ends the player's job in place 3 of its job list when it is of kind 11 (which job that is is not known yet), with
   its count set so the job's end path is taken (Job_End). Offline it reads the player's own job list; online the
   shared job D_00387890. Scenario_RunSpecialStep calls it in Desperate Times when the character reaches its spot.
   (The name, a fan label, speaks of an event record; the code ends a job.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void route_matching_actor_event_record(DrawObjFull *o) {
    Job *j;

    if (is_session_offline() == 1) {
        j = &gJobs[o->kind][3];
    } else {
        j = D_00387890;
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 3 && j->kind == 11) {
        j->count = 1;
        Job_End(j, o);
    }
}

/* A computer-run character's frame (an offline partner or another machine's character this console runs). At health
   0 it goes down (action 4, dropping what it holds; step 1 when its flag 2 is on, which also sets status marks 0x40
   and 0x80, else step 0). Then: Player_StepHeldStill keeps it still when a script holds it; with a debug switch that
   is always off (disabled_feature_query_zero(8)) it would also set status bit 0x10000000; it takes its pending hit;
   and it runs its action: on its own for actions 3 and up, and while status bit 0x8000000 is on, otherwise by its way
   of moving (Npc_StepWay: a way is one of its ways of moving through a room, see Npc_WayRunTo). Player_StepReduced
   runs it every frame for such a character.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepComputerRun(DrawObjFull *o) {
    if (o->hp == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->flags & 2) {
                o->status |= 0xC0;
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            }
            break;
        }
    }
    Player_StepHeldStill(o);
    if (disabled_feature_query_zero(8)) {
        o->status |= 0x10000000;
    }
    Char_TakePendingHit(o);
    if (o->act[0] >= 3) {
        Char_RunSecondaryAction(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        if (o->status & 0x8000000) {
            Char_RunSecondaryAction(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* Way 2 (a way: one of a computer character's ways of moving through a room; Npc_StepWay runs it every frame): turns
   the character toward its point, then runs to it. Char_GetStepToward picks the step of action 1 to use: 1 or 2 turn
   on the spot, 3 walk (taken as 6, run), 0x15 turn round; within 0x600 (about 34 degrees, 0x10000 being a full turn)
   counts as facing it. Within 20 game units of the point it clears its goal (its byte 0xFCC), which ends the way.
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 run to the point.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Npc_WayRunTo(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->walkGoal) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

/* Way 7, every frame from Npc_StepWay: turns the character's back to its point (the turns of Npc_WayRunTo swapped: a
   turn one way becomes the other, facing it becomes turn round 0x15, and its back to it becomes step 9, moving
   backwards), then moves to it facing away (step 9). Within 20 game units it clears its goal.
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 move backwards to the point.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Npc_WayBackAwayTo(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 3;
            o->act[1] = 0x15;
            break;
        case 1:
            o->wayStep = 2;
            o->act[1] = 2;
            break;
        case 2:
            o->wayStep = 2;
            o->act[1] = 1;
            break;
        case 0x15:
            o->wayStep = 4;
            o->act[1] = 9;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->act[1] = 0x15;
            break;
        case 1:
            o->act[1] = 2;
            break;
        case 2:
            o->act[1] = 1;
            break;
        case 0x15:
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
            o->wayStep = 4;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->walkGoal) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 2);
        Char_RunKindStep(o);
        break;
    }
}

/* Way 13: turns the character to the facing it is given, then stands and ends the way. Npc_StepWay runs it every frame
   for way 13. The facing is the heading the way was given (its halfword at 0x1014; 0x10000 a full turn); within 0x400
   (about 22 degrees) counts as facing it.
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 stand and end.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Npc_WayTurnToFacing(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, WAY_YAW(o), 0x400);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, WAY_YAW(o), 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}

/* Way 15: turns the character to the facing it is given, then runs (step 6 of action 1) while it turns toward its
   point. Npc_StepWay runs it every frame for way 15. Within 0x600 (about 34 degrees) counts as facing it.
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 run.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Npc_WayTurnThenRun(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, WAY_YAW(o), 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, WAY_YAW(o), 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

/* Gives the character a push to a point that lasts `frames` frames (at least 1), with no step or turn of its own yet.
   Frames are 30 a second. Nothing in our C calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_SetPushTo(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* When the room's work is cleared (Room_ClearWork): ends any camera the room forced (its time), the room camera's
   special view (D_003AEF75) and byte 0x27 of the same record (at 0x3B31F7; File 2's height-curve mark, which
   func_00595390 sets).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Camera_ClearForcedCamera(void) {
    gForcedCameraTime[0] = 0;
    D_003AEF75[0] = 0;
    *(u8 *)0x3B31F7 = 0;
}

/* Answers 1 when point `p` is behind the flat surface (the plane) through `q` that faces along `n`: the way from `p`
   to `q` (PointToPoint gives the second point minus the first, as in camera_halfspace_ramp) points the same way as
   `n` only when `p` is on the back side. (The name says "in front", but the code answers 1 for behind.) Nothing in
   the C code calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Plane_IsPointInFrontF2(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Answers 1 when a point is near enough the camera to be drawn: nearer than the distance the draw-range table
   (D_006D6CF0) gives for `range` (measured from 100 game units above the point for ranges above 0). During a message
   scene (gGame.msgPlaying) it answers 0. The draw code for enemies, room items, shadows and computer characters uses
   it to skip far ones. (The name says zone, but it tests any point.)
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zone_IsNearCamera(f32 *pos, s8 range) {
    Vec3 p;

    if (gGame.msgPlaying != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* The same test as Zone_IsNearCamera, with a longer reach in one case: range 3 counts as range 4 when `alive` is 0
   (by the callers, an enemy that is down; not confirmed). Enemies_DrawAll and the enemy shadow drawing use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, u8 alive) {
    Vec3 p;

    if (gGame.msgPlaying != 0) {
        return 0;
    }
    if (range == 3 && alive == 0) {
        range = 4;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* Clears the pool of 128 zones and lists each one as free. When the game clears its rooms (Game_ClearAllSubsystems,
   Room_ClearForLeaving, Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zone_ResetPool(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    gFreeZoneCount = 0x80;
    gZoneList = 0;
    for (i = 0; i < 128; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* Only calls Char_StepStruckF2 (a character's step while it reels from a hit); the model number it is handed is not
   used. Nothing in the C code calls it.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0059F8D0(void *o, u8 model) {
    Char_StepStruckF2(o);
}

/* Takes a character out of play, for example when it dies: on screen it vanishes. On its first frame it hides it,
   sets status marks 0x40, 0x100 and 0x400000 (the out-of-play marks; not named yet), empties its health and stops
   its own movement. For a player it tells the other players' machines it has left its room; when this console runs
   the character it also sets gGame.ownCharOut and plays sound 0 (request_class0_actor_sound). One of three copies of
   the same code in the step tables (B and C are the others).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_RemoveFromPlayA(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x400140; /* the out-of-play marks 0x40, 0x100 and 0x400000 */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->hp = 0; /* no health left */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same code as Char_RemoveFromPlayA (take a character out of play), a second copy in the step tables (the
   functions an action runs for each step).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_RemoveFromPlayB(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x400140; /* the out-of-play marks 0x40, 0x100 and 0x400000 */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->hp = 0; /* no health left */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Takes a character with no health left out of play: hides it, sets status marks 0x40, 0x100 and 0x400000 (the
   out-of-play marks) and, for a player, tells the other players' machines it left the room. Unlike
   Char_RemoveFromPlayA it sets no game flag and plays no sound. Nothing in the C code names it, so what runs it is
   not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_RemoveFromPlayQuietly(DrawObjFull *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    t->moveFlags |= 0x1F;
    t->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        t->status |= 0x400140; /* the out-of-play marks 0x40, 0x100 and 0x400000 */
        t->startingMotion = 1; /* 1 while a special animation is being started */
        t->hp = 0; /* no health left */
        Char_SaveStart(t); /* remember where it stands as this begins */
        t->unk4E4[0] = 0;
        t->unk4E4[1] = 0;
        t->unk4E4[2] = 0;
        if (t->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(t->kind); /* tell the other players' machines it has left its room */
        }
        break;
    case 1:
        break;
    }
}

/* The same code as Char_RemoveFromPlayA (take a character out of play), a third copy in the step tables (the
   functions an action runs for each step).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_RemoveFromPlayC(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x400140; /* the out-of-play marks 0x40, 0x100 and 0x400000 */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->hp = 0; /* no health left */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Answers the first effect of kind `kind` in File 2's list of live effects (D_0024AF94, the start of that list), or
   nothing (NULL) when there is none. The sound tasks that wait for an effect use it (Task_SoundAtEffectStage,
   Task_SoundWhenEffectDrops).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
Obj250L *Effect_FindByKind(u8 kind) {
    Obj250L *p;

    for (p = D_0024AF94; p != NULL; p = p->next) {
        if (p->unk30 == kind) {
            return p;
        }
    }
    return NULL;
}

/* Every frame of play (Game_UpdateFrame): settles each of the eight players' characters and every computer-run
   character after its move (Char_SettleAfterMove: pushes it out of walls and onto the floor), then puts the enemies
   onto the floor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Characters_StepMoveAll(void) {
    DrawObjFull *n;
    u32 i;

    for (i = 0; i < 8; i++) {
        Char_SettleAfterMove(&gPlayers[i]);
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        Char_SettleAfterMove(n);
    }
    Enemy_MoveAllOntoFloor();
}

/* Every frame, for each enemy, computer character and player (the contacts update): clears the character's hits for
   the frame (damage, hit stop, touches and its byte parts[39]) and, unless it is still in its no-hit wait (255:
   never), puts it in the list of things attacks can hit this frame when it has a hit shape (the invisible outline that
   shots test). Up to 64 fit.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Actor_ClearContactsAndQueueShape(Thing *t) {
    u8 w;

    t->damage = 0;
    t->staggerDamage = 0;
    t->hitStop = 0;
    t->hitPending = 0;
    t->touched = 0;
    t->parts[39] = 0;
    w = t->noHitTimer;
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            t->noHitTimer = w - 1;
        }
        return;
    }
    if ((u16)D_0023BE08 < 0x40 && t->hitShape != NULL) {
        D_003937A0[(u16)D_0023BE08] = t;
        (*(u16 *)&D_0023BE08)++;
        return;
    }
}

/* Only calls Effect_SpawnWithFloorMark with 1.0 (by its other use in Task_StartTableEffect, a size or strength; not
   confirmed). EffectJob_StartListedEffects uses it.
   Games: File 2 only.
   Versions: Japanese. */
void func_005B14E0(Vec3 *pos, s32 turn, s32 sound) {
    Effect_SpawnWithFloorMark(&pos->x, turn, 1.0f, sound);
}

/* Makes effect `id` at offset `ofs` from the place and turn `m`, waiting `counter` frames before it shows
   (Effect_SpawnWithDelay). Thanatos's leap into a room and the item jobs use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter) {
    return Effect_SpawnWithDelay(id, m, ofs, counter);
}

/* Action 1 of the crow (row 1 of its action table D_0071A160), every frame: updates its interest in the players (the
   last number passed on to Enemy_UpdatePlayerInterest is 10 here; what it sets is not known yet), then runs its step
   from D_0071A190.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepWithInterest10(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xA);
    D_0071A190[t->act[1]](t);
}

/* Puts the character into action 3 (reeling from a hit), step 7 when its byte 0xBBD is set, else step 6 (which
   reactions those two steps are is not known yet). Nothing in the C code names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartAction3ByFlag(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, u8, 0xBBD) != 0) {
        o->act[1] = 7;
    } else {
        o->act[1] = 6;
    }
}

/* Action 1 of the tentacle tip (row 1 of its action table D_0071A2C0), every frame: updates its interest in the
   players (the last number passed on is 4 here, where the crow's is 10), looks for a target in steps 3 to 6, shows it
   in plain white at its type's size on each step's first frame, and runs the function for its current step
   (D_0071A2E0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepWithInterest4(Thing *t) {
    f32 f;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 4);
    if (t->act[1] >= 3 && t->act[1] <= 6) {
        TentacleTip_PickTarget(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        f = Enemy_GetScale(t);
        t->scale[0] = t->scale[1] = t->scale[2] = f;
    }
    D_0071A2E0[t->act[1]](t);
}

/* Saves the enemy's action and moves it to action 1 with a random step from 0 to 2 (those steps are not named yet),
   sets the step's timers and tells the other players. The tentacle tip's actions use it when it drops into the
   room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartRandomAction1Step(Thing *t) {
    u16 r;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    r = random_number(1);
    t->act[1] = r % 3;
    t->act[2] = 0;
    t->act[3] = 0;
    TentacleTip_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* The same last step as Effect_FreePartsAndSlotAF2 (copy D): lets go of the effect's parts and frees it. The value
   handed in is the effect (the code calls it `sound`).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotDF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Makes a water effect of kind `kind` (Effect_SpawnSurfaceEffect) on the floor under `pos` when that floor is water
   (floor kind 0x81). When `scale` is given it goes into the effect's three numbers at 0xB4 (named velocity) with mark
   4, the same place and mark spawn_scaled_effect_by_table uses for an effect's size, so it sets the effect's size.
   Enemies' footsteps, landings and the rusted rods use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &p.x);
        if (e != NULL && scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Makes an effect of kind `kind` at an offset from its owner (a splash or ripple on water and other surfaces): the
   effect's number comes from the surface-effect table D_0071A350 by kind, it rides on the owner's place and turn
   (with no offset of its own), its drawing marks are the usual 0x1A193, its mark byte is cleared and it gets the
   default tint.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
Obj250L *Effect_SpawnSurfaceEffect(Thing *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;

    id = D_0071A350[kind];
    m = NULL;
    if (owner != NULL) {
        m = (Mat44 *)owner->mtx;
    }
    p = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193,
        Effect_UpdateSimple);
    if (p != NULL) {
        p->unk4 = kind;
        p->mtxCopy.m[3][2] = 0.0f;
        p->mtxCopy.m[3][1] = 0.0f;
        p->mtxCopy.m[3][0] = 0.0f;
        p->mtxCopy.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = (DrawObjFull *)owner;
        Effect_SetDefaultTint(p);
    }
    return p;
}

/* Reaction 8 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0x2E
   (a scripted move that waits for a go-ahead; not in C yet), variant 2, saves where it starts and sets its script
   hold (unkBD0, a script holds its controls) to 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStep2EVariant2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Reaction 9: the same as Char_StartStep2EVariant2 (action 1, step 0x2E, the script holds the controls) with variant
   3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStep2EVariant3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Reaction 0xA: the same as Char_StartStep2EVariant2 (action 1, step 0x2E, the script holds the controls) with
   variant 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStep2EVariant4(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Puts the character into action 1, step 0xB8, where it plays one animation with a sound at a set frame and then
   stands (play_visual3f_motion2034_and_emit_sound), saves where it starts and sends its new step to the other
   players' machines (online). An item step (Char_StartItemStep) calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_EnterStepB8(DrawObjFull *o, u8 item) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}
