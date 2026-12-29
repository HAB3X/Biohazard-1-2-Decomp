/* FILE 2 ONLY | game > player > player_near_misses_f2.c */
/* File 2: one online notice, monster target tests, a monster's moving action and the crow's lunge. Distances are in
   game units; frames are 30 a second. */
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


/* Online: sends the other players' machines a short notice (message kind 6, five numbers): the notice's own number
   `id`, then 8, this machine's player number, 0 and the player number again. GamePhase_ScenarioIntro sends
   notices 1 and 2; what they tell the others in the game is not known yet. */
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
/* Whether a monster should let go of its target (the one its step keeps in the shared slot gEnemy41Target while it
   runs): answers 1 for a player or a computer character (NPC) who is out of the game, has status bit 0x400 or 8 on (the
   two "dying" bits in File 2) or is busy at a door (motion kind 0xA); for any other target (another monster or a
   thing), 1 when the monster's byte toldOthers is 0 (Enemy_StepAction clears it each frame). Else 0. Runs in enemy type
   41's step Enemy41_StepStalk. How it differs from the others: Caterpillar_ShouldDropTarget is the same test on the
   caterpillar's target, and Enemy41_ShouldDropTargetB on the other shared slot gEnemy41TargetB's. */
s32 Enemy41_ShouldDropTarget(ActorF2 *a) {
    ActorF2 *player;

    player = gEnemy41Target;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = gEnemy41Target;
            if (!(player->status & 0x400)) {
                if (player->motionKind != 0xA && !(player->status & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->toldOthers == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The other side of Enemy41_ShouldDropTarget: whether a monster may keep its target (the one kept in the shared slot
   gEnemy41Target). For a player or a computer character it answers 1 while none of the reasons to let go holds (out of
   the game, dying, busy at a door), else 0; for any other target it answers the monster's byte toldOthers. Runs in the
   same monster step. How it differs from the others: Caterpillar_CanKeepTarget is the same test on the caterpillar's
   target, and Enemy41_MayKeepTargetB on the other slot gEnemy41TargetB's. */
u8 Enemy41_MayKeepTarget(ActorF2 *a) {
    switch (gEnemy41Target->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(gEnemy41Target, 0) == 0 && !(gEnemy41Target->status & 0x400) &&
            gEnemy41Target->motionKind != 0xA && !(gEnemy41Target->status & 8)) {
            return 1;
        }
        break;
    default:
        return a->toldOthers;
    }
    return 0;
}

/* The same test as Enemy41_MayKeepTarget on the target kept in the other shared slot, gEnemy41TargetB: 1 while a player
   or computer character target is still fit to chase (not out of the game, not dying, not busy at a door), or the
   monster's byte toldOthers for any other target. Runs in enemy type 41's step Enemy41_StepStalkB. */
u8 Enemy41_MayKeepTargetB(ActorF2 *a) {
    ActorF2 *player;

    player = gEnemy41TargetB;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = gEnemy41TargetB;
            if (!(player->status & 0x400)) {
                if (player->motionKind != 0xA && !(player->status & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->toldOthers;
    }
    return 0;
}

extern void (*D_00750190[])(ActorF2 *);

/* A monster's moving action (entry 7 of the action list D_00750110; the monster is Thanatos, by the name of the attack
   it starts, Thanatos_PickAttackSecondCopy), once a frame. When a player is near enough to go after (Enemy_PickTarget,
   within 250 game units), it attacks when Enemy_NoticeBrainTargetB (given half a turn, 0x8000,
   and 150 game units) answers yes; else it picks one of its other moves (Enemy41_PickSpottedActionB). With no target it
   runs its current step from its step list (D_00750190, which also holds its door steps in player_9_f2.c) and counts
   its 30-frame timer (Enemy41_SendEverySecond, 1 second at 30 a second). Code note: the test "act[1] is not 3 or act[1]
   is not 6" is always true, so the step number never stops the target search. The original has the same test. */
void Enemy_StepAction(ActorF2 *a) {
    a->toldOthers = 0;
    if ((a->act[1] != 3 || a->act[1] != 6) && Enemy_PickTarget(a, 0xFA) != 0) {
        if (Enemy_NoticeBrainTargetB(a, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(a);
            return;
        }
        Enemy41_PickSpottedActionB(a);
    } else {
        D_00750190[a->act[1]](a);
        Enemy41_SendEverySecond(a);
    }
}
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Actor_SetTrackRestartMarks(ActorF2 *a);
f32 Angle_Sin16(s16 angle);
f32 Angle_Cos16(s16 angle);

/* The crow's lunge (entry 3 of its step list D_0074ECB0), once a frame. Piece 0 starts its lunge animation (0x12 of
   its set) and sets the speed to 3 game units a frame (1.5 times gFrameStep, which is 2 at the game's 30 frames a
   second). Piece 1 moves the crow along the way it lunges (the heading it keeps at 0xD24); from halfway through the
   animation the speed turns negative, so it draws back. When the animation ends it blends into animation 7 over 20
   animation frames and goes to action 1, step 8.

   Code note: match: (kept this way to rebuild the original exactly) the second read of the heading is written by its
   place in the crow, not by name. */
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
        if (!(a->motionFrame < a->motionEndFrame / 2.0f)) {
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
