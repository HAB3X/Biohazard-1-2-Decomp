/* FILE 2 ONLY | game > player > player_near_misses_f2.c */
/* File 2: monster target tests, a monster's moving action, the crow's lunge and one online notice, plus one room
   script op that does not match yet (kept for later work; build with -DNON_MATCHING to compile it). Distances are in
   game units; frames are 30 a second.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "actor_f2.h"
#include "enemy_set_routes_f2.h"
#include "hurt_terminal_step.h"
#include "game_player_f2_decls.h"
#include "player_near_misses_f2_decls.h"
#include "enums/actor_type.h"


/* Online: sends the other machines a 5-byte notice with command 6: the notice number id, then 8, this machine's player
   number, 0 and the player number again. Its callers are not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Session_SendPlayerNotice(u8 id) {
    u8 msg[5];
    u8 me = gGamePlayerNo[0];

    msg[0] = id;
    msg[1] = 8;
    msg[2] = me;
    msg[3] = 0;
    msg[4] = me;
    Session_SendMessage(6, msg, 0, 4);
}

s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
/* Whether a monster should let go of the target kept in D_24B2C4: answers 1 for a player or partner (NPC) who is out of
   the game, has status flag 0x400 or 8 on (the two "dying" flags) or is in motion kind 0xA; for any other target, 1
   when the monster's byte unkC4A is 0. Else 0. How it differs from the others: Caterpillar_ShouldDropTarget is the same
   test on the caterpillar's target, and func_00705AA0 on D_24B2EC's.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006FFC20(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B2C4;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B2C4;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The other side of func_006FFC20: whether a monster may keep the target in D_24B2C4. For a player or partner it
   answers 1 while none of the reasons to let go holds, else 0; for any other target it answers the monster's byte
   unkC4A. How it differs from the others: Caterpillar_CanKeepTarget is the same test on the caterpillar's target, and
   func_00705B40 on D_24B2EC's.

   Games: File 2 only.
   Versions: Japanese. */
u8 func_006FFCC0(ActorF2 *a) {
    switch (D_24B2C4->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(D_24B2C4, 0) == 0 && !(D_24B2C4->unkBB8 & 0x400) && D_24B2C4->motionKind != 0xA
                && !(D_24B2C4->unkBB8 & 8)) {
            return 1;
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

/* The same test as func_006FFCC0 on the target in D_24B2EC: 1 while a player or partner target is still fit to chase,
   or the monster's byte unkC4A for any other target.

   Games: File 2 only.
   Versions: Japanese. */
u8 func_00705B40(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B2EC;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B2EC;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

extern void (*D_00750190[])(ActorF2 *);

/* A monster's moving action (entry 7 of the table D_00750110), once a frame. When it picks a target (Enemy_PickTarget,
   with an interest of 250), it attacks (Thanatos_PickAttackSecondCopy) when Enemy_NoticeBrainTargetB (given 0x8000 and
   150.0) answers yes, else picks one of its random actions (func_007086A0). With no target it runs its current step
   from D_00750190 and counts its 30-frame timer (Npc_TickLoopTimer, 1 second at 30 a second).
   Code note: the test "act[1] is not 3 or act[1] is not 6" is always true, so the step number never stops the target
   search. The original has the same test.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepAction(ActorF2 *a) {
    a->unkC4A = 0;
    if ((a->act[1] != 3 || a->act[1] != 6) && Enemy_PickTarget(a, 0xFA) != 0) {
        if (Enemy_NoticeBrainTargetB(a, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(a);
            return;
        }
        func_007086A0(a);
    } else {
        D_00750190[a->act[1]](a);
        Npc_TickLoopTimer(a);
    }
}
#ifdef NON_MATCHING
/* The arguments of func_00661020 below (a room script op). */
typedef struct {
    u8 area; /* 0x00 */
    u8 pad1[3];
    u8 bit; /* 0x04 */
} BitArgs;

/* A room script op: sets bit args->bit in the byte of the game state (gGame, from byte 0xCE) for area args->area
   (counted from 1; 0 is taken as 1). Not matched yet: 15 words differ, all in which registers hold what (the
   original works out the byte's address earlier). Its callers are not in C yet.

   Games: File 2 only.
   Versions: Japanese. */
void func_00661020(BitArgs *args) {
    s32 row = args->area - 1;
    u16 mask = 1 << args->bit;
    u8 *p;

    if (row < 0) {
        row = 0;
    }
    p = (u8 *)&gGame + row;
    p[0xCE] &= ~mask;
    p[0xCE] |= mask;
}
#endif

void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Actor_SetTrackRestartMarks(ActorF2 *a);
f32 Angle_Sin16(s16 angle);
f32 Angle_Cos16(s16 angle);

/* The crow's lunge (entry 3 of its step table D_0074ECB0), once a frame. Piece 0 starts motion 0x12 and sets the
   speed to 3 game units a frame (1.5 times gFrameStep, which is 2 at the game's 30 frames a second). Piece 1 moves
   the crow along its lunge heading (unkD24); from halfway through the animation the speed turns negative, so it
   draws back. When the animation ends it starts motion 7 (blending over 20 animation frames) and action 1, step 8.
   Name: worked out from what it does.
   Code note: the second read of the heading goes through the raw address 0xD24, so the original does not keep its
   address in a register; written this way so it rebuilds the original exactly.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepLunge(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkD18 = 1.5f * (f32)gFrameStep;
        Enemy_SetMotion((Thing *)a, 0x12, 0.0f);
        break;
    case 1:
        a->pos[0] += a->unkD18 * Angle_Sin16(((ActorAltF2 *)a)->unkD24);
        a->pos[2] += a->unkD18 * Angle_Cos16(*(s16 *)((s32)a + 0xD24));
        if (!(a->motionTracks < a->unk1E8 / 2.0f)) {
            a->unkD18 = -1.5f * (f32)gFrameStep;
        }
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)a, 1.0f) > 0) {
            Enemy_SetMotion((Thing *)a, 7, 20.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            Enemy_EnterActionStep(a, 1, 8);
        }
        break;
    }
}
