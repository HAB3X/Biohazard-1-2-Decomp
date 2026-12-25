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
extern void (*D_00718824[])(void *job);
s32 is_locally_controlled_actor(DrawObjFull *o);
void install_job(
    s32 slot, s32 kind, void (*fn)(void *job), u8 player);
extern u8 D_00470090[];
#ifdef NON_MATCHING
extern u8 D_00718E30[];
Aot *Zone_Alloc(s32 at);
Aot *create_type84_proxy(Aot *p);
Aot *create_inactive_type85_proxy(Aot *p);
void Zone_ResetKind5(Aot *p);
void reproject_only_proxy_corners_one(Aot *p);

/* Builds one collision stand-in for each record in the room's list of them. Each record starts with its kind (0 to
   13) and is copied into the new zone in three parts (its shape, its size and its settings). Each kind then sets up
   its own state: most are switched on or off; kinds 0 and 2 also make a second stand-in tied to a room model
   (create_type84_proxy and create_inactive_type85_proxy) and note the model's number; kind 2 starts
   off when two numbers of the game's memory (at 0x3137BA and 0x3137BC, not named yet) are both 1; kind 10 sets the
   height a flying giant bee keeps to (the number at 0x47507C, which File 1's code calls D_0047092C). What each kind is
   in the game is not worked out yet. It runs when a room's data is loaded; no caller or table naming it was found in
   File 2's code.
   Not finished: this C is a first draft that does not rebuild the original, so the build uses the original's machine
   code. It still reads the room data's model table through a bare address (0x313814).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_LoadRoomRecords(u8 *list) {
    u32 count = *(u32 *)(list + 4);
    u8 *table = *(u8 **)(*(u8 **)0x313814 + 0x8000);
    u32 i;

    for (i = 0; i < count; i++) {
        u8 *rec = list + ((u32 *)(list + 8))[i];
        Aot *proxy = Zone_Alloc(0);
        s32 kind = *(s32 *)rec;

        proxy->type = kind;
        proxy->unk31 = *(s32 *)(rec + 4);
        proxy->unk3D = 0;
        proxy->num = i + 1;
        proxy->unk32 = D_00718E30[kind];
        memcpy(proxy, rec + 8, 0x20);
        memcpy((u8 *)proxy + 0x20, rec + 0x28, 8);
        memcpy((u8 *)proxy + 0x40, rec + 0x30, 0x80);
        switch (kind) {
        case 0:
            proxy->p.w[3] = table[proxy->p.w[0]];
            D_00470090[proxy->p.w[3] + 0x2E80] = proxy->p.w[7];
            proxy->p.h[20] = 0xFFFF;
            proxy->on = 1;
            proxy->p.w[11] = -1;
            D_00470090[proxy->p.w[0] * 0x60 + 0x4F54] = *(s32 *)rec;
            create_type84_proxy(proxy);
            break;
        case 1:
            proxy->on = 1;
            proxy->p.h[0x23] = 0xFFFF;
            if (proxy->p.w[11] == 8 || proxy->p.w[11] == 7 || proxy->p.w[11] == 0) {
                proxy->p.w[10] = (proxy->p.w[6] - 0x8000) & 0xFFFF;
            }
            break;
        case 2:
            proxy->p.w[1] = table[proxy->p.w[0]];
            proxy->p.h[20] = 0xFFFF;
            D_00470090[proxy->p.w[1] + 0x2E80] = proxy->p.w[5];
            proxy->p.w[11] = -1;
            D_00470090[proxy->p.w[0] * 0x60 + 0x4F54] = *(s32 *)rec;
            create_inactive_type85_proxy(proxy);
            proxy->on = 1;
            if (*(u16 *)0x3137BA == 1 && *(u16 *)0x3137BC == 1) {
                proxy->on = 0;
            }
            break;
        case 3:
            proxy->on = 0;
            proxy->p.h[12] = 0xFFFF;
            break;
        case 4:
            proxy->on = 0;
            proxy->p.w[10] = -1;
            break;
        case 5:
            Zone_ResetKind5(proxy);
            break;
        case 6:
            proxy->on = 1;
            proxy->p.w[8] = table[proxy->p.w[0] + 0x20];
            reproject_only_proxy_corners_one(proxy);
            break;
        case 7:
            proxy->on = 1;
            if (proxy->p.w[3] == 0x21) {
                proxy->p.w[14] = table[proxy->p.w[0]];
            } else {
                proxy->p.w[14] = table[proxy->p.w[0] + 0x20];
            }
            if (proxy->p.w[3] == 0xD || proxy->p.w[3] == 0xE || proxy->p.w[3] == 4 || proxy->p.w[3] == 3
                    || proxy->p.w[3] == 2) {
                D_00470090[proxy->p.w[14] + 0x2E80] = proxy->p.w[13];
            }
            break;
        case 8:
        case 11:
        case 12:
        case 13:
            proxy->on = 0;
            break;
        case 10:
            *(f32 *)0x47507C = proxy->unk20[1];
            proxy->on = 0;
            break;
        }
    }
}
#endif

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
