/* BOTH GAMES | game > not sorted yet > npcs_pushed_and_synced.c */
/* The room's NPCs (survivors and such): an NPC being pushed, what an NPC is doing sent to the other players once a
   second, and which side a direction lies on.
   Games: Both games.
   Versions: Japanese. */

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

void Char_SetUpPush(Person *n);

/* Moves an NPC that another player is pushing, in online play only: each frame it moves by the push step (pushStep,
   game units a frame, across and along only: the up-down part is set to 0 each frame) for pushTime frames, walls not
   stopping it, and on the last frame it lands at the push's end. Answers 2 while the push lasts, 1 on its last frame,
   and 0 when there is none, or when this machine runs the NPC or the NPC's move bit 0x4000 is on (which cancels the
   push; what sets that bit is not known yet). Npcs_RunFrame calls it every frame for each NPC; the player sees the
   NPC slide as someone pushes it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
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
    n->pushStep[1] = 0.0f; /* no up-down part */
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

/* Online, tells the other players' machines what an NPC is doing, once a second, each NPC in its own frame of the
   second (by its number; the game time counts 60 a second, halved here to 30). It sends message kind 3 (its state
   alone) half a second later in the second; at its own frame, kind 5 while its status bit 0x80000 (File 2:
   0x8000000) is on, else kind 7 in most steps of action 1 (moving about) and kind 0 (its state, health, room and
   condition) in most steps of action 2. What kinds 5 and 7 carry is not named yet. The NPC updates call it every
   frame (Npc26_Update, Npc65_Update, Npc67_Update and others).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the status bit is 0x80000 in File 1 and 0x8000000 in File 2; File 2 leaves out steps 12 to
   14 of action 1.
   Games: Both games.
   Versions: Japanese. */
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

/* Tells where direction `ang` lies from a character's heading (0x10000 a full turn), as the step of action 1 to turn
   with: 3 within `w` either side (facing it: no turn needed); 1 from 0xA000 up to that facing band, the front-to-side
   quarter on one side; 2 below 0x6000, the front-to-side quarter on the other side; 0x15 from 0x6000 to 0xA000, the
   part behind (turn round). The NPC ways that turn the character (Npc_WayTurnToFacing, Npc_WayTurnThenRun) ask it to
   pick a turn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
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
