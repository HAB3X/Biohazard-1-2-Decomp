// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > zone_show_message_on_entry_f1.c */
/* The step of a message zone (kind 5) in File 1. File 2's copy is rooms/zone_flag_and_reaction_f2.c. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "world_state.h"
#include "zone_show_message_on_entry_f1_decls.h"
#include "enums/actor_type.h"

/* The step of a message zone (kind 5): when our own player steps in, shows the zone's message for 60 frames (2
   seconds). The zone's flag can change what happens:
     0x8000 and a map floor: the second message when that floor is on the map already, else it puts the floor on the
     map; 0x4000 and a file the player can read: a job gives them the file, while they have fewer than 8;
     an event flag: the second message once it is set; the first time, a job shows the message and sets the flag.
   The zone can also give each character their own message, or show the next message of a run each time: the count goes
   up to the run's length (max), and then the zone's end flag is set, an event flag or a player's own. Last, it can show
   a room camera for a time, and switch itself off after one use.
   Runs as entry 5 of the table that Zone_RunKindCallback reads.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_ShowMessageOnEntry(ZoneMsg *z) {
    DrawObjFull *o = z->who;
    u16 msg;
    u8 character;
    s32 jobPlayer;
    s32 max;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    character = gPlayers[gGame.playerNo].character;
    msg = z->msg;
    if (is_session_offline() == 1) {
        jobPlayer = o->kind;
    } else {
        jobPlayer = 0;
    }
    if (z->flag != 0xFFFF) {
        if (z->flag & 0x8000) {
            if (Map_IsLevelShown(z->flag & 0x3FFF) != 0) {
                msg = z->msg2;
            } else {
                Map_ShowLevel(z->flag & 0x3FFF);
            }
        } else if (z->flag & 0x4000) {
            if (gWorldState.fileCount < 8) {
                install_job(8, 8, D_006D67C0[0], o->kind); /* gives the file */
                gJobs[jobPlayer][8].args[0] = z->flag & 0x3FFF;
                gJobs[jobPlayer][8].args[1] = (s32)z;
            }
            return;
        } else if (FlagBank_Test(z->flag) != 0) {
            msg = z->msg2;
        } else {
            install_job(8, 7, gZoneKind3Jobs[3], o->kind); /* shows the message once */
            gJobs[jobPlayer][8].args[0] = z->flag;
            gJobs[jobPlayer][8].args[1] = msg;
            FlagBank_Set(z->flag);
            return;
        }
    }
    if (z->mask != 0) {
        if (!(z->mask & (1 << character))) {
            return;
        }
        msg = z->msgBy[character];
    }
    if (z->endFlagType != -1 && z->count >= z->max) {
        if (z->endFlagType == 0) {
            EvFlag_PutAsOurs(z->endFlag, 1);
        } else if (z->endFlagType == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(z->endFlag, 1, o->kind);
            } else {
                PlayerFlag_Put(z->endFlag, 1, 0);
            }
        }
    }
    max = z->max; /* match: read as a word of its own; as z->max or an s16 the function is two instructions shorter */
    if (max != 0) {
        msg += z->count;
        if (z->count < (s16)max) {
            z->count++;
        } else {
            z->count = z->max;
        }
    }
    if (z->flag != 0xFFFF) {
        TimedText_ShowMode0WithPriority(msg, 60, 2);
    } else {
        TimedText_ShowMode0WithPriority(msg, 60, 4);
    }
    if (z->camera != 0xFF) {
        Camera_ForceRoomCamera(z->camera, z->cameraTime);
    }
    if (z->once != 0) {
        z->on = 0;
    }
}
