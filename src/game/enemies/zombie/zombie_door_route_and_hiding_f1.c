/* FILE 1 ONLY | game > enemies > zombie > zombie_door_route_and_hiding_f1.c */
/* The zombie, File 1: coming out of a door, and going away to come back at its standing place.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "zombie_door_route_and_hiding_f1_decls.h"

/* A zombie comes into the room through its door.

   What the player sees: the zombie appears at the door and walks in. Through a window or other gap it climbs in (three
   animations) first.
   Runs every frame it is in action 5, step 15 (gZombieHiddenSteps).
   In: t, the zombie. Its enemy set's entry in D_0071A054 says which door. Out: nothing; at the end its action ends.

   The pieces, by the number in act[2]:
        0  show it at the door's place and heading, then by the kind of way in:
             7            walk in (piece 2) for the time the table gZombieWaitTimes gives this zombie
             0x1A, 0x29   run the door's own program for 30 frames, 1 second (piece 3), then walk 60 frames,
                          2 seconds (piece 4); these counts are not divided by gFrameStep
             1 to 6, 0x27, 0x28   climb in: animations 0x57, 0x58, 0x59 (pieces 5 to 7), then walk (piece 2)
             any other   animation 5, over and over, until its wait runs out (piece 1)
        1 to 7  as listed above
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeOutOfDoor(Thing *t) {
    DoorEntryView *z = (DoorEntryView *)t;

    /* Every frame: nothing stops or hits it, and the players' aim and partners skip it. */
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->moveFlags = 0x1F; /* for this frame: all five move marks (walls, floor, hits, unscaled, and 0x10) */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->doorPending = 0;
        t->doorAction = 0;
        Char_StartDoorOrPose(1, D_0071A054[t->set].v, (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            break;
        }
        switch (t->doorAction) {
        case 0:
            return;
        case 7:
            t->act[2] = 2;
            z->cameThrough = 1;
            t->timer1 = gZombieWaitTimes[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        case 0x1A:
        case 0x29:
            t->act[2] = 3;
            z->cameThrough = 1;
            t->timer1 = 0x1E;
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 5;
            Zombie_SetMotionBlend(t, 0x57, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        }
        /* No "break": piece 1 follows at once. */
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                Enemy_SaveOldActionAndEnd(t);
                return;
            }
            Zombie_SetMotionFromFrame(t, 5, 0, 0.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 0x3C;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x58, 0);
        }
        break;
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x59, 0);
        }
        break;
    case 7:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 2;
            t->timer1 = gZombieWaitTimes[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    }
}

/* A zombie leaves, and comes back at its standing place.

   What the player sees: after 300 frames (5 seconds at 60 frames a second, 10 at 30: the count is not scaled to the
   frame rate) the zombie is gone; it then appears at its standing place and walks from there, with the walk that suits
   the slope it is on.
   When the game runs it: once a frame while the zombie is in step 16 of its waiting-and-entering steps (the table
   gZombieHiddenSteps).
   In: t, the zombie. Out: nothing; at the end its action ends.

   unkD45 is the slope under the zombie: 1 uphill, -1 downhill, 0 flat. slopeStep is which walk it plays for it:
   0 flat (animation 8), 1 uphill (0xC), 2 downhill (0xE).

   The pieces, by the number in act[2]:
        0  count 300 frames; then hide it and put it at its standing place (Char_StartDoorOrPose, kind 2: the
           zombie's own start, not a walk through the door)
        1  show it and start the walk that suits the slope
        2  walk for the time the table gZombieWaitTimes gives; change the walk when the slope changes
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenReturnToStandSpot(Thing *t) {
    HiddenInclineView *z = (HiddenInclineView *)t;

    /* movement flags for this frame: walls do not stop it (1), it keeps its floor (2), nothing can hit it (4), and
       its animation's move is not scaled (8) */
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        if (++t->timer1 >= 300) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            Char_StartDoorOrPose(2, (u8)(D_0071A054[t->set].v - 0x10), (DrawObjFull *)t);
            t->rot[1] = t->standHeading;
            *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer1 = gZombieWaitTimes[D_0071A06E[t->set].v]; /* its walk time, by its room record's row */
        break;
    case 2:
        t->moveFlags = 0xC; /* for this frame: nothing can hit it (4), its animation's move is not scaled (8) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->noHitTimer = 0;
            Enemy_SaveOldActionAndEnd(t);
            break;
        }
        switch (z->slopeStep) {
        case 0:
            if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        }
        break;
    }
}
