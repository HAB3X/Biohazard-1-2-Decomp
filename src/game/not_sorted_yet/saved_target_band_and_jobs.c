/* BOTH GAMES | game > not sorted yet > saved_target_band_and_jobs.c */
/* The check of how near a saved target is, and three room jobs (sets of effects from a table, a random flag, two
   room models lifted).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "actor_step.h"
#include "savedtarget.h"
#include "vu0.h"
#include "crow_actions.h"
#include "prompt_wait_step.h"
#include "saved_target_band_and_jobs_decls.h"


/* For a character with a saved target of kind 0 to 21 (not 9; File 1 also 22): works out the way and the turn to it,
   and answers 1 when it is nearer than 500 game units, with farBand 0 within 200 and 1 beyond; else 0. It is row 1
   of the enemy pose-check table gEnemyPoseChecks.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 does not take kind 22.
   Games: Both games.
   Versions: Japanese. */
s32 update_saved_target_band(SavedTargetThing *o) {
    f32 d;
    s32 r = 0;

    if (o->hasSaved == 1) {
        switch (o->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
#ifndef VERSION_F2
        case 22:
#endif
            Vec3_Sub(o->toTarget, o->savedPos, o->pos);
            d = flvecCalcLength(o->toTarget);
            o->turnError = o->savedYaw - o->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                o->farBand = 0;
            } else {
                o->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

typedef struct {
    u8 b[12];
} EffectRow;
extern EffectRow D_00708450[];

/* Starts up to five sets of effects listed in the job (a 0 entry is none): each one effect 0x5C with three pairs at
   its row's spot and turn, and its sound (Eff_SpawnTurned5cPairs), then ends. It is row 19 of the job table
   D_00708230; it runs every frame while the job lives.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void spawn_job_effects(Job *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = job->args[i];
        if (id != 0) {
            k = id - 1;
            Eff_SpawnTurned5cPairs(&D_00708450[k], D_0023B380[k],
                                                                            D_0023B388[k]);
        }
    }
    Job_Clear(job);
}


/* Sets one of four player flags (0x26 to 0x29), picked at random, then player flag 0x59, for the job's player, and
   ends. It is row 9 of the job table D_00708230; it runs every frame while the job lives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void signal_category_nine_variant(Job *job) {
    s16 pick = ((u16)random_number(0) >> 6) % 4;

    if (pick == 0) {
        PlayerFlag_Put(0x26, 1, job->player);
    }
    if (pick == 1) {
        PlayerFlag_Put(0x27, 1, job->player);
    }
    if (pick == 2) {
        PlayerFlag_Put(0x28, 1, job->player);
    }
    if (pick == 3) {
        PlayerFlag_Put(0x29, 1, job->player);
    }
    PlayerFlag_Put(0x59, 1, job->player);
    Job_Clear(job);
}

#ifndef VERSION_F2
/* Once event flag 0xAD is set (flag bank 6, word 5, bit 0x2000) it starts two tasks that lift room models 11 and 13
   with a sound (Task_LiftRoomModelWithSound), waits 30 frames (one second), sets event flag 0x83 and ends. It is row
   11 of the job table D_00708230; it runs every frame while the job lives.
   @bug: it counts the tasks it starts in w->count, then writes 30 over the count.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_StepPairVerticalCurve(void *job) {
    Job *j = (Job *)job;
    CurveJobWork *w = (CurveJobWork *)j->args;
    u8 *task;

    switch (j->step) {
    case 0:
        if (gWorldState.flagBanks[6][5] & 0x2000) {
            j->step++;
            if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(11);
                w->tasks[0] = task;
                w->count++;
            }
            if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(13);
                w->tasks[1] = task;
                w->count++;
            }
            /* @bug: increments w->count for each spawned task, then overwrites w->count with 30. */
            w->count = 30;
        }
        break;
    case 1:
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 2:
        EvFlag_PutAsOurs(0x83, 1);
        Job_Clear(j);
        break;
    }
}
#endif
