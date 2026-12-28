/* BOTH GAMES | game > not sorted yet > saved_target_band_and_jobs.c */
/* How near a zombie is to the place another machine sent for it (online play), and three of File 1's Decisions,
   Decisions room jobs (sets of effects from a table, a random player flag, two room models lifted). A job is a small
   program a room's script starts; it runs every frame (30 a second) until it ends.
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


/* Online: answers whether a zombie can slide to the place and facing another machine sent for it (row 1 of
   gEnemyPoseChecks, the zombie's row: enemy type 1), so both machines show it in the same spot. The sent pose (its
   place, facing and a kind number: 0 to 22 but not 9 in File 1, fewer in File 2) is kept on the zombie. It works out
   the way and the turn to that place. Out: 1 when the place is nearer than 500 game units, with a mark (farBand) of 0
   within 200 (it walks there) or 1 beyond (it runs); else 0.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 does not take kinds 2, 3, 7, 8, 15, 16 and 22.

   Games: Both games.
   Versions: Japanese. */
s32 update_saved_target_band(SavedTargetThing *o) {
    f32 d;
    s32 r = 0;

    if (o->hasSaved == 1) {
        switch (o->savedKind) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
#ifndef VERSION_F2
        case 2:
        case 3:
        case 7:
        case 8:
        case 15:
        case 16:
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

/* Decisions, Decisions (job 19 of its list, D_00708230): starts up to five sets of effects the script lists (args[0] to
   args[4]; 0 is none). Each is effect 0x5C with three pairs of parts at its row's spot and turn in the table
   D_00708450, with its sound (Eff_SpawnTurned5cPairs); what it looks like is not known yet. It does this on its first
   frame and ends.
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


/* Decisions, Decisions (job 9 of its list, D_00708230): picks one of four player flags (0x26 to 0x29) at random and
   sets it, sets player flag 0x59, and ends the same frame. The room's script then reads the flags; which of the
   scenario's random choices they make is in the script, not here. The name was a fan's guess.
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
/* Decisions, Decisions (job 11 of its list, D_00708230): once event flag 0xAD is set, lifts room models 11 and 13 with
   a sound (two Task_LiftRoomModelWithSound tasks), waits 30 frames (one second), sets event flag 0x83 and ends.
   @bug: it counts the tasks it starts, then puts the 30-frame wait over that count, so the count is never used.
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
            /* @bug: the count of tasks started is lost here: the wait of 30 frames takes its place. */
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
