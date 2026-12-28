/* FILE 1 ONLY | game > not sorted yet > job_watch_room_counter_with_bursts_a_f1.c */
/* A job that watches one of the room's counters. */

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
#include "job_watch_room_counter_with_bursts_a_f1_decls.h"
#include "game_not_sorted_yet_types.h"


/* A job that watches one of the room's counters. Each time it drops it makes a burst of effects and a sound; at 80
   or below it warns once and sets event flag 16; at 0 it sets event flag 17, makes a bigger burst and ends.
   File 1 only.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_WatchRoomCounterWithBurstsA(BurstJob_11F0 *j) {
    Vec3 pos = D_006D5D90;
    BurstArgs *a = &j->a;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->seen = gRoomCounters[a->row][a->col];
        j->count = 0x22;
        j->last = gRoomCounters[a->row][a->col];
        break;
    case 1:
        value = gRoomCounters[a->row][a->col];
        if (value <= 0) {
            a->flag = 0x11;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            j->step++;
            request_bank2_sound_remapped(0, 5);
            request_bank2_sound_remapped(0, 0x93);
            Effect_SpawnBurstForward(&pos.x, 0, 2);
        } else if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_bank2_sound_remapped(0, 6);
                request_bank2_sound_remapped(0, 0x93);
            }
            a->flag = 0x10;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            Effect_SpawnBurstForward(&pos.x, 0, 1);
            j->last = value;
        } else if (value < j->last) {
            Effect_SpawnBurstForward(&pos.x, 0, 0);
            j->last = value;
            request_bank2_sound_remapped(0, 0x93);
        }
        break;
    case 2:
        value = gRoomCounters[a->row][a->col];
        if (value <= 0) {
            a->flag = 0x11;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            request_bank2_sound_remapped(0, 5);
            request_bank2_sound_remapped(0, 0x93);
            Effect_SpawnBurstForward(&pos.x, 0, 2);
        } else if (value < j->last) {
            Effect_SpawnBurstForward(&pos.x, 0, 0);
            j->last = value;
            request_bank2_sound_remapped(0, 0x93);
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}
