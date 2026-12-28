/* FILE 1 ONLY | game > not sorted yet > job_watch_room_counter_with_bursts_b_f1.c */
/* One function of File 1: Job_WatchRoomCounterWithBurstsB. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "zone_interaction.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "thing.h"
#include "ver.h"
#include "effect.h"
#include "vu0.h"
#include "options.h"
#include "game_not_sorted_yet_types.h"
#include "job_watch_room_counter_with_bursts_b_f1_decls.h"


/* The same job as Job_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80,
   0x104 at 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_WatchRoomCounterWithBurstsB(BurstJob *j) {
    BurstTail *a = &j->t;
    Vec3 pos = D_006D5DA0;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->args[1] = gRoomCounters[a->args[3]][a->args[4]];
        j->count = 0x22;
        j->last = gRoomCounters[a->args[3]][a->args[4]];
        break;
    case 1:
        value = gRoomCounters[a->args[3]][a->args[4]];
        if (value <= 0) {
            a->args[0] = 0x104;
            EvFlag_PutAsOurs(a->args[0], 1);
            request_bank2_sound_remapped(0, 0x64);
            j->step++;
            j->step++;
            Effect_SpawnBurstForward(&pos.x, 0, 4);
        } else if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_bank2_sound_remapped(0, 0x63);
            }
            a->args[0] = 0x105;
            EvFlag_PutAsOurs(a->args[0], 1);
            j->step++;
            Effect_SpawnBurstForward(&pos.x, 0, 3);
            j->last = value;
        } else if (value < j->last) {
            /* BUG: passes a second 0 argument to 1-argument Effect_Spawn62AtPoint via an unprototyped declaration */
            Effect_Spawn62AtPoint(&pos.x, 0);
            j->last = value;
        }
        break;
    case 2:
        value = gRoomCounters[a->args[3]][a->args[4]];
        if (value <= 0) {
            a->args[0] = 0x104;
            EvFlag_PutAsOurs(a->args[0], 1);
            j->step++;
            request_bank2_sound_remapped(0, 0x64);
            Effect_SpawnBurstForward(&pos.x, 0, 4);
        } else if (value < j->last) {
            Effect_Spawn62AtPoint(&pos.x, 0);
            j->last = value;
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}
