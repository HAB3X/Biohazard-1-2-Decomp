/* BOTH GAMES | game > not sorted yet > saved_target_band_and_jobs.c */
/* The turn toward a saved target and its near and far bands, and three jobs (table effects, a random completion
   flag, two vertical-curve slot tasks). */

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


/* Updates the turn error toward the saved target and whether it is in the near band (within 200) or the far band
   (within 500); tells whether the target is within 500.
   Both games. */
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

/* Spawns the table effect for each of the job's five selected entries, then clears the job.
   File 1 only. */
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


/* Sets one of four completion flags of the job's player by a random pick, then the common flag, and ends the job.
   File 1 only. */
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
/* Spawns two vertical-curve slot tasks once flag 0x2000 in gWorldState.flagBanks[6][5] is set, waits 30 frames, and
   sets flag 0x83. File 1 only.
   File 1 only. */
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
