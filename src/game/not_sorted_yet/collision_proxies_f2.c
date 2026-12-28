// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > collision_proxies_f2.c */
/* File 2's collision stand-ins (zones the room data places): the loader that builds one for each record of the
   room's list, and three touch handlers (clear the zone, a shutter or a lock, start a job).
   Words: a collision stand-in (the code also says "proxy" or "zone") is an invisible shape the room's data places,
   such as the space in front of a door or a lock, that does something when a character touches it. Its touch handler
   is the function the game runs then, picked by the zone's type from a table (D_006D6D00 or D_006D6D40).
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/scenario.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "crow.h"
#include "game_effects_pool_decls.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "trigger_zones_decls.h"
#include "enums/actor_type.h"
#include "game_not_sorted_yet_decls.h"
#include "collision_proxies_f2_decls.h"
#include "door_zones.h"

/* A character touching a trigger zone, as the zone's callbacks read it. */
typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x3C - 0x38];
    s8 unk3C;           /* 0x3C */
    u8 pad3D[0x40 - 0x3D];
    s32 unk40;          /* 0x40 */
    u8 unk44;           /* 0x44 */
} ZoneTouch;

/* The zone's settings as the two kinds of door keep them. */
#define DOOR(z) ((DoorZone *)(z))
#define PANEL(z) ((DoorPanel *)(z))

/* Makes the room's zones from its zone data when the room loads. Each record starts with its kind (0 to 13) and is
   copied into a new zone in three parts: its corners, its heights and its settings. Then each kind gets its start:
     0 a door: its room model, that model's state in the room's work, and a zone where a character stands to use it
       (create_type84_proxy);
     1 a way into a door walk: on;
     2 a door without another side: as kind 0, with a helper zone (create_inactive_type85_proxy); in room 1 of the
       scenario Outbreak it starts off;
     3 sets a flag when stepped in, 4 checks or uses up an item: off until a script switches them on;
     5 a message: reset (Zone_ResetKind5);
     6 a lift or ladder spot: its model from the second half of the table (32 on);
     7 a thing a character uses: its model, and for five of its own kinds that model's state;
     8, 11, 12 and 13 (room marks, a shutter that hits): off; 10 also sets the height a flying giant bee keeps to.
   Runs when a room's data is loaded.
   How the games differ: File 1's copy is Zone_LoadRoomZones (trigger_zones.c), without the rule for Outbreak.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_LoadRoomRecords(void *data) {
    Aot *zone;
    s32 script;
    u32 count;
    u32 i;
    RoomZoneRecord *rec;
    u8 *models;
    s32 *at;
    RoomZoneList *list = data;

    /* match: the offsets are walked with a pointer of their own; read as list->at[i] the function is three instructions
       shorter. The script's table is reached through a plain number; as a pointer, 0x8000 is added another way. */
    at = (s32 *)list;
    count = list->count;
    script = (s32)(gOptions.script + 0x8000);
    models = *(u8 **)script; /* the room model of each door (32), then of each other thing */
    at += 2;
    i = 0;
    for (; i < count; i++, at++) {
        rec = (RoomZoneRecord *)((u32)list + *at);
        zone = Zone_Alloc(0);
        zone->type = rec->kind;
        zone->unk31 = rec->unk4;
        zone->unk3D = 0;
        zone->num = (u8)(i + 1);
        zone->unk32 = D_00718E30[rec->kind];
        memcpy(zone, rec->shape, 0x20);
        memcpy(zone->unk20, rec->size, 8);
        memcpy(&zone->p, rec->settings, 0x80);
        switch (rec->kind) {
        case 0:
            DOOR(zone)->model = models[DOOR(zone)->id];
            D_00470090.model[DOOR(zone)->model] = DOOR(zone)->modelState;
            DOOR(zone)->text = 0xFFFF;
            zone->on = 1;
            DOOR(zone)->key = -1;
            D_00470090.door[DOOR(zone)->id].kind = rec->kind;
            create_type84_proxy(zone);
            break;
        case 1:
            zone->on = 1;
            zone->p.h[35] = 0xFFFF;
            switch (zone->p.w[11]) {
            case 0:
            case 7:
            case 8:
                zone->p.w[10] = (u16)(zone->p.w[6] - 0x8000);
                break;
            }
            break;
        case 2:
            PANEL(zone)->part = models[PANEL(zone)->slot];
            PANEL(zone)->text = 0xFFFF;
            D_00470090.model[PANEL(zone)->part] = zone->p.w[5];
            PANEL(zone)->item = -1;
            D_00470090.door[PANEL(zone)->slot].kind = rec->kind;
            create_inactive_type85_proxy(zone);
            zone->on = 1;
            if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 1) {
                zone->on = 0;
            }
            break;
        case 3:
            zone->on = 0;
            zone->p.h[12] = 0xFFFF;
            break;
        case 4:
            zone->on = 0;
            zone->p.w[10] = -1;
            break;
        case 5:
            Zone_ResetKind5(zone);
            break;
        case 6:
            zone->on = 1;
            zone->p.w[8] = models[zone->p.w[0] + 32];
            reproject_only_proxy_corners_one(zone);
            break;
        case 7:
            zone->on = 1;
            if (zone->p.w[3] == 0x21) {
                zone->p.w[14] = models[zone->p.w[0]];
            } else {
                zone->p.w[14] = models[zone->p.w[0] + 32];
            }
            switch (zone->p.w[3]) {
            case 2:
            case 3:
            case 4:
            case 0xE:
            case 0xD:
                D_00470090.model[zone->p.w[14]] = zone->p.w[13];
                break;
            }
            break;
        case 8:
            zone->on = 0;
            break;
        case 10:
            D_0047507C[0] = zone->unk20[1];
            zone->on = 0;
            break;
        case 11:
        case 12:
        case 13:
            zone->on = 0;
            break;
        }
    }
}

/* Switches the touched zone off (clears its "on" mark), so it does not act again until
   something switches it back on. It is the touch handler of collision
   stand-in type 12 (entry 12 of the touch table D_006D6D00), run when a character touches it; what the player sees
   depends on what the room set the zone up for.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_ClearTouch(ZoneTouch *z) {
    z->unk3C = 0;
}

/* What a player does at a shutter or a lock zone they touch (entry 13 of the touch table D_006D6D00): at a shutter
   (kind 2) the player starts door action 42 (0x2A) and the shutter's strength is set to 200; at a
   lock (kind 6) each try takes some strength off (Lockpick_RollProgress, by the tool used). When none is left the
   lock opens (door action 44, 0x2C), our player sees the game's short message 2 after 40 frames for 60 frames (2
   seconds at 30 a second), and the lock's flag is set (a story flag, or a player's own flag); otherwise the player
   starts door action 43 (0x2B, a try that does not open it) and the scenario's lock sound plays. The player then
   stands at the zone's spot and heading.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zone_StepShutterHitF2(ShutterZone *z) {
    DrawObjFull *o = z->who;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    switch (z->kind) {
    /* a shutter */
    case 2:
        o->doorAction = 0x2A;
        z->lock = 200;
        ItemMenu_CloseStatus();
        o->doorPending = 1;
        break;
    /* a lock: wear it down; open it when nothing is left */
    case 6:
        if (z->lock != 0) {
            z->lock -= (s16)Lockpick_RollProgress(z->power, o->usedSlot);
            if (z->lock <= 0) {
                o->doorAction = 0x2C;
                if (is_locally_controlled_actor(o) != 0) {
                    TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                }
                if (z->flagScope == 0) {
                    EvFlag_PutAsOurs(z->flagId, 1);
                } else if (z->flagScope == 1) {
                    if (is_session_offline() == 1) {
                        PlayerFlag_Put(z->flagId, 1, o->kind);
                    } else {
                        PlayerFlag_Put(z->flagId, 1, 0);
                    }
                }
                o->doorPending = 1;
            } else {
                o->doorAction = 0x2B;
                o->doorPending = 0;
#ifdef VERSION_F2
                /* File 2 picks the sound bank by the scenario */
                request_bank1_sound_no_owner(&z->standPos.x, *gScenarioSoundBanks[gOptionsScenario[0]] | 5);
#else
                request_bank1_sound_no_owner(&z->standPos.x, 0xD);
#endif
            }
        }
        break;
    }
    o->standHeading = z->standHeading;
    *(ShutterStandPos *)o->standPos = z->standPos;
    o->doorPending = 1;
}

/* When a player this machine controls touches the zone (entry 6 of the touch table D_006D6D40), it starts a job (a
   small task the game runs each frame) of kind 9 in place 8 of that player's job list, whose step function is
   Job_AskToResetSetCounter (not turned into C yet; the first entry of the job function table D_00718824), and writes
   the zone's two values into two places in the game's memory (0x3896D0 and 0x3896D4, not named yet). What
   the job does for the player is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_StartJobOnTouch(ZoneTouch *z) {
    DrawObjFull *who = z->who;

    if (who->type == ACTOR_TYPE_PLAYER && is_locally_controlled_actor(who) != 0) {
        install_job(
            8, 9, D_00718824[0], who->kind);
        *(s32 *)0x3896D0 = z->unk44;
        *(s32 *)0x3896D4 = z->unk40;
    }
}
