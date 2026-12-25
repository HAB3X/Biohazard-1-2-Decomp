/* BOTH GAMES | game > not sorted yet > event_jobs.c */
/* The jobs: running every active job each frame, starting one in a slot, and three room jobs of Outbreak and
   Hellfire (an enemy in a zone, a random sound, a pair of sounds) that wait for a flag.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"

extern Thing gEnemyPool[50];
s32 Zone_Contains(Zone *z, f32 *p);

/* A room job that waits for the room's zones, then looks once: when an enemy of thing kind 1 stands in the zone of
   kind 3 whose number is the job's event flag, it sets that event flag as ours; then it ends. It is kind 0 of the
   job table D_006D5CD0 (the jobs of Outbreak and Hellfire, started by room script ops); run_active_jobs runs it
   every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_EnemyInZoneEvent(Job *job) {
    Zone *z;
    Zone *found;
    Thing *t;
    s32 i;
    s32 hit;

    if (gFreeZoneCount != 0x80) {
        found = NULL;
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3) {
                if (z->u.id == job->args[1]) {
                    found = z;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        if (found != NULL) {
            hit = 0;
            t = gEnemyPool;
            for (i = 0; i < 50; i++, t++) {
                if (t->active != 0 && t->kind == 1 && Zone_Contains(found, t->pos) != 0) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                EvFlag_PutAsOurs(job->args[1], 1);
            }
            Job_Clear(job);
        }
    }
}

/* A room job: once its flag (args[1], in gWorldState.flags) is set, one time in 16 it plays bank-2 sound 0x85 or
   0x86 and sets player flag 0x32 (when args[4] is 8) or 0x33 (when it is 0x12); then it ends. It is kind 19 of the
   job table D_006D5CD0 (the jobs of Outbreak and Hellfire, started by room script ops); run_active_jobs runs it
   every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_RandomSoundEvent(Job *job) {
    s8 step = job->step;
    u32 n;
    s16 r;

    switch (step) {
    case 0:
        job->step = step + 1;
        break;
    /* wait for the flag, then one try in 16 */
    case 1:
        n = job->args[1];
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            r = random_number(1) % 16;
            if (r == 1) {
                job->step++;
                if (job->args[4] == 8) {
                    request_bank2_sound_remapped(NULL, 0x85 + (random_number(1) & 1));
                    PlayerFlag_Put(0x32, 1, job->player);
                }
                if (job->args[4] == 0x12) {
                    request_bank2_sound_remapped(NULL, 0x85 + (random_number(1) & 1));
                    PlayerFlag_Put(0x33, 1, job->player);
                }
            } else {
                job->step++;
            }
        }
        break;
    case 2:
        Job_Clear(job);
        break;
    }
}

/* A room job: once event flag 0x6D is set (flag bank 6, word 3, bit 0x2000) it plays bank-2 sound 0x35, then 20
   frames later (two thirds of a second) sound 0x36, and ends. It is kind 22 of the job table D_006D5CD0 (the jobs of
   Outbreak and Hellfire, started by room script ops); run_active_jobs runs it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_SoundPairEvent(Job *job) {
    s8 step = job->step;

    switch (step) {
    case 0:
        if (gWorldState.flagBanks[6][3] & 0x2000) {
            job->step = step + 1;
        }
        break;
    case 1:
        job->step = step + 1;
        job->unk5 = 0x14;
        request_bank2_sound_remapped(NULL, 0x35);
        break;
    /* 20 frames later, the second sound */
    case 2:
        if (--*(s8 *)&job->unk5 <= 0) {
            job->step++;
            request_bank2_sound_remapped(NULL, 0x36);
        }
        break;
    case 3:
        Job_Clear(job);
        break;
    }
}

/* Runs every active job once: the 10 job slots of list 0 and, offline, those of lists 1 and 2 too, with
   gGame.playerNo set to the list's player while they run (0 again after). Game_UpdateFrame calls it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_active_jobs(void) {
    Job *j;
    s32 i;
    s32 k;

    for (i = 0; i < 10; i++) {
        j = &gJobs[0][i];
        if (j->active != 0) {
            j->fn(j);
        }
    }
    if (is_session_offline() == 1) {
        for (i = 1; i < 3; i++) {
            gGame.playerNo = i;
            for (k = 0; k < 10; k++) {
                j = &gJobs[i][k];
                if (j->active != 0) {
                    j->fn(j);
                }
            }
        }
        gGame.playerNo = 0;
    }
}

/* Starts job slot slot with function fn and kind kind: offline in the given player's list, online in ours (list 0,
   our player number). Nothing when fn is NULL. Room script ops (Scr_StartEvent, Scr_SetupEvent), zones and collision
   stand-ins call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void install_job(u8 slot, u8 kind, void (*fn)(Job *j), u8 player) {
    u8 me;
    s32 p;

    if (fn != NULL) {
        if (is_session_offline() == 1) {
            me = player;
            p = me;
        } else {
            p = 0;
            me = gGame.playerNo;
        }
        gJobs[p][slot].active = 1;
        gJobs[p][slot].slot = slot;
        gJobs[p][slot].fn = fn;
        gJobs[p][slot].kind = kind;
        gJobs[p][slot].player = me;
    }
}
