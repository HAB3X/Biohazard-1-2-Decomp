/* BOTH GAMES | game > not sorted yet > npcs_pushed_and_synced.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records gNpcRecords. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "game_player_decls.h"
#include "enums/actor_type.h"

/* The NPCs' update: by state, then the common parts. */

void Char_SetUpPush(Person *n);

/* An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1
   on its last frame, 0 when there's none (or it can't be pushed now, which cancels it).
   Both games. */
s32 Npc_StepBeingPushed(Npc *n) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (n->type != ACTOR_TYPE_NPC) {
        return 0;
    }
    if (Room_ActorIsOurs(1, n->slot) || (n->moveFlags & 0x4000)) {
        n->pushTime = 0;
        n->pushStep[0] = 0.0f;
        n->pushStep[1] = 0.0f;
        n->pushStep[2] = 0.0f;
        n->pushTurn = 0;
        return 0;
    }
    Char_SetUpPush(&n->person);
    vy = &n->pushStep[1];
    vz = &n->pushStep[2];
    n->pushStep[1] = 0.0f;
    n->pos[0] += n->pushStep[0];
    n->pos[1] += *vy;
    n->pos[2] += *vz;
    if (n->pushTime == 0) {
        return 0;
    }
    if (--n->pushTime != 0) {
        n->moveFlags |= 1; /* for this frame: walls do not stop it */
        return 2;
    }
    *(Vec3 *)n->pos = *(Vec3 *)n->pushEnd;
    if (n->pushTime == 0) {
        n->pushStep[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        n->pushTurn = 0;
    }
    return 1;
}

/* Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle Npc_SendActionToOthers requests (3 in the
   slot 15 later; 5 when 0xBA0 has 0x80000, else 7 in action 1 and 0 in most of action 2).
   Both games. */
void send_periodic_actions_to_others(Npc *n) {
    s32 f = gGameTimeF[0] >> 1;
    u8 k = n->kind;
    s32 t = f % 30;

    if (t == k + 15) {
        Npc_SendActionToOthers(n, 3);
        return;
    }
    if (t == k) {
        if (n->status & VER(0x80000, 0x8000000)) {
            Npc_SendActionToOthers(n, 5);
        } else {
            switch (n->act[0]) {
            case 1:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
#ifndef VERSION_F2
                case 12:
                case 13:
                case 14:
#endif
                    Npc_SendActionToOthers(n, 7);
                    break;
                }
                break;
            case 2:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 10:
                    Npc_SendActionToOthers(n, 0);
                    break;
                }
                break;
            }
        }
    }
}

/* Where the direction ang lies from o's heading: 3 within w either side, 1 behind-left (from
   0xA000), 2 right (below 0x6000), 0x15 straight behind.
   Both games. */
s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w) {
    u16 d = ang - o->rot[1];

    if (d >= (u16)-w || d < (u16)w) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}
