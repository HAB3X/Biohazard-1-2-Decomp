/* FILE 1 ONLY | game > enemies > thanatos > thanatos_attack_f1.c */
/* Thanatos Tyrant (enemy type 43), File 1: its wait step, its attack action and its strikes. Its actions are listed
   at the top of thanatos.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "enemy_ai.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_attack_f1_decls.h"

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

typedef struct {
    u8 pad0[0xD50];
    s16 timer; /* 0xD50 */
} V6C0A30;

void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

extern u8 *gThanatosTarget;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Action 5, steps 0 to 2: Thanatos waits, playing a standing motion (the step's number is the motion: 0, 1 or 2).

   What the player sees: it stands for its wait (timer1: 2, 3 or 5 seconds, chosen when the wait began), then lets the
   motion finish and decides where to go.
   Runs every frame it is in action 5 (from Thanatos_Wait).
   When the wait ends with the motion still playing, it asks Thanatos_CompareFloorWithDoor:
     1: the next door is on its level: head for the next room (action 8, step 0);
     2 or 3: the door is on another level: count the player as five seconds apart at once (the timer at 0xD50 that
        Thanatos_CountTargetApartFrames keeps) and, when Thanatos_ShouldLeaveForTarget finds a jump spot, go there
        (action 1, step 4);
     anything else: choose again.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_WaitStep(Thing *t) {
    V6C0A30 *v = (V6C0A30 *)t;

    switch (t->act[2]) {
    /* Piece 0xFF: chosen by its pickers: start the motion (blended in over 20 frames) and tell the others (event
       0x3D). */
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    /* Piece 0: the same, telling no one. */
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    /* Piece 1: count the wait down. When it runs out: if the motion has just ended too, choose again; else let the
       motion finish (piece 2). D_0023BFFC keeps whether the motion ended this frame. */
    case 1:
        D_0023BFFC = Actor_AdvanceMotionTracks(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023BFFC != 0) {
                Thanatos_ChooseNext(t);
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    /* Piece 2: when the motion ends, decide where to go (see the opening). */
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            switch (Thanatos_CompareFloorWithDoor(t) & 0xFF) {
            case 1:
                t->act[0] = THANATOS_ACT_GO_TO_NEXT_ROOM;
                t->act[1] = 0;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            case 2:
            case 3:
                v->timer = 0x12C / gFrameStep; /* 300 sixtieths: 5 seconds apart */
                if (Thanatos_ShouldLeaveForTarget(t) != 0) {
                    t->act[0] = THANATOS_ACT_ROAM;
                    t->act[1] = 4;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                }
                break;
            default:
                Thanatos_ChooseNext(t);
                break;
            }
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step Thanatos is in (the table D_00707B10: steps 0, 1 and 3 are
   Thanatos_StrikeStep, step 2 Thanatos_TurnAndWatchTarget) and sets player flag 0x50 (what that flag marks is not
   known yet; its wait, chase and target actions set it too).
   Runs every frame it is in action 2, from its action table; you see it swing at a player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Attack(Thing *t) {
    D_00707B10[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Action 2, steps 0, 1 and 3: Thanatos swings at its target.

   What the player sees: Thanatos turns towards the player if they are not in front of it, swings (the step's motion:
   22, 23 or 6 from the table D_0023B2C0), and keeps turning after a player who dodges aside while the blow can still
   land.
   Runs every frame it is in action 2, step 0, 1 or 3 (from Thanatos_Attack).

   As the swing starts it sets its reach going: the ramp that Thanatos_StepRampValue moves (active and count, unkC80
   and unkC81, on; the limit, kept in postureQuat.v[2] at 0xC78, and the step at 0xC68, from the table D_0023B2C8:
   limits 30, 50 and 130 game units, steps 3 and 5 a frame), so the collision sphere reaches out with the blow.
   "In front" is inside a view 0x1554 wide (about 30 degrees; 0x10000 is all round). The first turn is 0xB6 a frame
   (about 1 degree).
   The second part, by act[3]: 0, wait for the step's frame (D_0023B2A8: frame 28 in step 0, 14 in steps 1 and 3);
   then, with the player out of view, turn after them (act[3] 1) at the step's rate (D_0023B2B8: 910, about 5 degrees,
   or 364, about 2 degrees, a frame), only while the blow can land (Thanatos_IsInStrikeFrames), until they are inside
   the step's view (D_0023B2B0); with the player in view, stop looking (act[3] 99, a value no case handles).

   How the games differ: File 2's copy (Thanatos_StrikeStepF2) also clears its motion marks when it starts at piece
   0xFF.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StrikeStep(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0xFF: chosen by its pickers: start the swing, turn to a player out of view, set the reach going, and
       tell the others (event 0x3C). */
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        t->tellOthers = 0x3C;
        break;
    /* Piece 0: the same, telling no one; the motion's marks are cleared so it plays from the start. */
    case 0:
        t->act[2] = 1;
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        Thanatos_SetMotion(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        break;
    /* Piece 1: once the player is in front of it, go to piece 2 (timer0 -1: no wait); then, as piece 2 does, play
       the swing. */
    case 1:
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) != 0) {
            t->act[2] = 2;
            t->timer0 = -1;
        }
        /* fall through */
    /* Piece 2: play the swing; at the motion's 0x40 event mark (where it may end), choose again. */
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
    /* The turn after a dodging player (see the opening). */
    switch (t->act[3]) {
    case 0:
        if (!(t->layers[0].frame < (f32)D_0023B2A8[t->act[1]])) {
            if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->turnStep;
        }
        break;
    }
}

/* Tells whether a wall or other solid thing stands on the straight line from Thanatos to its target
   (gThanatosTarget): 1 when blocked, 0 when clear. The places are read as the record's pos (0x38 bytes in);
   0x20FFFF is the set of on/off marks for what counts as solid, the same set enemies collide with.
   Called by Thanatos_ChaseWalkStep and Thanatos_ChaseRunStep (still in machine code), as it chases a player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_IsPathToTargetBlocked(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(gThanatosTarget + 0x38), 0x20FFFF, 0, &hit) != 0;
}
