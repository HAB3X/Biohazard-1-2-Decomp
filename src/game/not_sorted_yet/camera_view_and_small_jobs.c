/* BOTH GAMES | game > not sorted yet > camera_view_and_small_jobs.c */
/* The camera's full angle of view and its stop, effect 0x5C turned to a yaw with its bursts and pairs, a choice
   cursor, and small room jobs (a scenario flag, a kind 0x6A command, the release of an effect's records). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "sliding_model_f1.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
#include "job.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_effects_pool_decls.h"
#include "game_player_commands_decls.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_scripts_f2_decls.h"
#include "camera_view_and_small_jobs_decls.h"
#include "enums/scenario.h"

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

/* Two event flags. */
typedef struct {
    u16 flag[2];
} FlagPair;

extern DrawObjFull *gNpcList;
extern s16 gForcedCameraTime[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} gRoomCameraUse[];
extern FlagPair D_0023A7B4;
extern s32 gJobHooks[];
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);
void Mtx_RotAngles(s16 rx, s16 ry, s16 rz, Mat44 *m);

typedef struct Obj250L Obj250L;

void Effect_ReleaseParts(Obj250L *p);

/* In scenario 0x1C, room 0x21, sets the event flag that goes with object 0 or 1 of kind 0x13.
   File 1 only. */
void Hive_SetRoomFlag(s32 kind, s32 i) {
    FlagPair ids = D_0023A7B4;

    if (kind == 0x13 && gOptions.scenario == SCENARIO_THE_HIVE && gOptions.room == 0x21 && (i == 0 || i == 1)) {
        EvFlag_PutAsOurs(ids.flag[i], 1);
    }
}

/* Releases an effect's matrix records and returns its slot to the pool.
   Both games. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Sends the first live kind-0x6A entity its command, then frees the calling task.
   File 1 only. */
void Job_StartKind6AAndFree(void *job) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0 && p->npcModel == 0x6A) {
            Npc_QueueCommandSelector(p, 1);
            break;
        }
    }
    Job_Clear(job);
}

/* NOT USED BY FILE 2: its own is in game/rooms/script_job_hooks_f2.c. */
/* When hook 0 is set, draws one of two boxes by its job's halfword at 0xC, and clears the hook.
   File 1 only. */
void draw_choice_cursor(void) {
    u8 *e = (u8 *)gJobHooks[1];

    if (e != NULL && gJobHooks[0] != 0) {
        if (FIELD(e, s16, 0xC) == 0) {
            Prompt_DrawBox(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            Prompt_DrawBox(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
        gJobHooks[0] = 0;
    }
}

/* Stops camera n when it is the one in use and takes back our player's pending interaction.
   File 1 only. */
void Camera_StopAndCancelInteraction(u8 n) {
    if (gRoomCamerasCurrent[0] == n) {
        gForcedCameraTime[0] = 0;
        gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
    }
    Actor_QueueReaction(OUR_ACTOR, 0);
}

/* The full angle of view for x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 * x), times
   D_00239EA8.
   Both games. */
f32 Camera_FovFromZoom(f32 x) {
    f32 a;
    if (x == 0.0f) {
        x = 1.0f;
    }
    a = 2.0f * flArcTan(D_00239EA4 / (D_00239EA0 * x));
    return a * D_00239EA8;
}

/* Puts effect 0x5C at pos, turned to yaw, and a burst of effect 0x19 the same way.
   Both games. */
void Effect_SpawnTurned5CAndBurst(f32 *pos, s32 yaw) {
    Mat44 m;

    flmatInit((f32 *)&m);
    Mtx_RotAngles(0, yaw, 0, &m);
    Effect_SpawnStandard(&m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193);
    spawn_table_counted_directional_type19_effect_burst_candidate(pos, yaw, 5);
}

#ifndef VERSION_F2

/* Spawns effect 0x5C at pos turned by yaw, three rotated pairs of effects 0x3C and 0x3D, and optional sound sfx.
   File 1 only. */
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx) {
    Vec3 world;
    Mat44 m;
    ThreeOffsetVecs offsets = D_006D7D70;
    Obj250L *e;
    s32 i;

    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, (s16)yaw, 0, &m);
    e = Effect_Spawn(
        &m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = 0.5f;
    }
    for (i = 0; i < 3; i++) {
        flvecApplyMat33(&world.x, &offsets.v[i].x, (f32 *)&m);
        Vec3_Add(&world.x, pos, &world.x);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3C, 1, 0x1A193);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3D, 1, 0x1A193);
    }
    if (sfx != -1) {
        request_bank2_sound_remapped(pos, sfx);
    }
}
#endif
