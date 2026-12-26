/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_wall_falls_f2.c */
/* The giant bee (enemy type 6), File 2's own: falling from a wall or the ceiling when hit, appearing on a wall at
   once, and picking its hurt step. File 1's are in giant_bee_f1.c.

   How the games differ: File 2's falls also play a splash when the bee drops into water.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "enemy_ai.h"
#include "giant_spider_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "enums/act_giant_bee.h"

/* Action 3, step 7: the bee is hit on a wall. It lets go (motion 0x11), falls (its fall motion, 0x10, from animation
   frame 18), lands on the floor (motion 0x13), then goes to action 4: step 1 (get up) when alive; when dead, step 2
   (respawn) when its enemy set's respawn setting is 1 (it comes back), else step 0 (fade away). A splash plays if it
   falls into water.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_FallFromWallStep(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    f32 floor;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Let go: it is in the air now. */
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Start falling; note any water below. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        /* About 45 units above the floor: it stands on it and lands. Never below the floor. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_2492F8 + bee->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_2492F8 + bee->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        floor = bee->lowerHeight;
        if (!(floor < t->pos[1])) {
            t->pos[1] = floor;
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        /* Landed: get up, respawn or fade away. */
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 3, step 8: the bee is hit on the ceiling. It lets go (motion 4), turns its heading away from the ceiling
   (Char_BounceHeadingOffWall, as a ball bounces off a wall), it falls (its fall motion, 0x10, from animation frame 18)
   to the floor and lands (motion 0x13), then goes to action 4 as after step 7. A splash plays if it falls into water.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        /* Let-go done: in the air, sinking 5 a frame (accel[1]), and falling. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            t->posture = 3;
            Char_BounceHeadingOffWall(&t->actor, &((BeeTail *)t)->refVec.x);
            t->accel[1] = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        /* At the floor: stand on it and land. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->pos[1] <= t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        /* Landed: get up, respawn or fade away. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 5, step 3: the bee stays hidden until its enemy set is released, then appears at once. With a wall near, it
   clings to the nearest one and stands still (action 1, step 10) for the set's start delay; with none, it idles on
   the floor (action 1, step 0). The other players' machines are told it has appeared (message 0x32).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    s16 delay;

    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->posture = 1; /* on a wall */
        if (gEnemySets[t->set].released != 0) {
            /* Shown; the set's delay, in seconds, turned into frames (30 a second in play). */
            t->visible = 1; /* drawn */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(&t->actor, &bee->refVec.x, &bee->contact.x) != 0) {
                /* Line up with the wall and stand on it, one unit off along its facing. */
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
                Vec3_Add(t->pos, &bee->contact.x, &bee->refVec.x);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0; /* clears its hidden step (unkC2B) */
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Starts the hurt action (action 3) for a hit the bee lives through. On the floor the step is the hit's strength (0
   light, 1 medium, 2 hardest) (0, 1 or 2: the fall-and-land steps); on a wall step 7, on the ceiling step 8; in the air
   3, 4 or 5 by strength (flinch, or drop).

   When the game runs it: when a hit lands and the bee is still alive. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = GIANT_BEE_ACT_HURT;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        /* on the floor */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        /* on a wall */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        /* on the ceiling */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        /* in the air */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
