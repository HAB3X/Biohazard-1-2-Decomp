/* FILE 2 ONLY | game > enemies > crow > crow_second_copies_f2.c */
/* File 2 keeps a second copy of the crow's steps for another enemy type, built from the same source but calling its
   own copies of the motion, action and vector routines. These are that copy's descend-and-land, dive-and-land and
   wait-for-release steps; the originals are in perch_and_landing.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "crow_actions.h"
#include "game_enemies_crow_decls.h"

/* The second copy's own routines. */
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Vec3_Set(Vec3 *v, f32 x, f32 y, f32 z);
#define Crow_SetMotion Enemy_SetMotion
#define SetVector Vec3_Set
#define Crow_StartAction Enemy_EnterActionStep

/* Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set). The second copy of
   Crow_WaitReleaseTakeOff below uses it to test the room's event mark.

   Code note: the test is a separate tiny function because the original was built that way; written in place, the
   rebuilt game would not match byte for byte. The game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* The other enemy's copy of Crow_DescendAndLand (perch_and_landing.c): it levels out and sinks 4.5 game units a
   frame, starts its landing animation (8) 22.5 game units above the floor, and stands once it has landed. Runs once a
   frame while that enemy comes down to land (entry 9 of the table D_0074EC50 in game_ptr_tables_f2.c, the same place as
   the crow's step). Which enemy type uses this copy is not known yet; it shares the crow's code but calls its own
   motion and action functions.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_DescendAndLand2(Thing *t) {
    u8 kind;
    f32 floorY;

    if (t->rot[2] > 0) {
        if ((t->rot[2] -= 0x400) <= 0) {
            t->rot[2] = 0;
        }
    } else {
        if ((t->rot[2] += 0x400) >= 0) {
            t->rot[2] = 0;
        }
    }
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SetVector((Vec3 *)t->accel, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, t->accel);
        if (22.5f + Coll_GetFloorHeight(t->pos, &kind, 0xFF) >= t->pos[1]) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 8, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, t->accel);
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (floorY >= t->pos[1]) {
            t->pos[1] = floorY;
            t->noFloor = 0;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Crow_StartAction(t, 1, 0);
        }
        break;
    }
}

/* The other enemy's copy of Crow_DiveAndLand (perch_and_landing.c): hit, it drops to the ground, lands and flies off
   again; if it has not landed within half a second it springs up instead. Runs once a frame in entries 4 and 5 of that
   enemy's table D_0074ECB0 (game_ptr_tables_f2.c), the crow's hurt steps. Which enemy type uses this copy is not known
   yet; it shares the crow's code but calls its own motion and action functions.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_DiveAndLand2(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    f32 groundY;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++; /* on to the next piece */
            SetVector((Vec3 *)&cw->speedX, 0.0f, -8.0f, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, kMinusOnePointEight, 0.0f);
            t->timer1 = 30 / gFrameStep;
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(cw->groundY + 17.0f < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x14, 0.0f);
        } else if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 0xB);
        }
        break;
    case 3:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        groundY = cw->groundY;
        if (groundY > t->pos[1]) {
            t->pos[1] = groundY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = groundY;
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* The other enemy's copy of Crow_WaitReleaseTakeOff (perch_and_landing.c): it waits out of sight until the room lets
   it out and its start delay has run out, then shows itself, sets its event mark, flies in and goes after its target.
   Like File 2's crow, it is kept hidden on every frame it waits to be let loose. Runs once a frame in entry 2 of that
   enemy's table D_0074ECD0 (game_ptr_tables_f2.c), the crow's waiting step. Which enemy type uses this copy is not
   known yet; it shares the crow's code but calls its own motion and action functions.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_WaitReleaseTakeOff2(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Crow_SetMotion(t, 0, 0.0f);
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
#ifdef VERSION_F2
        t->visible = 0; /* not drawn */
#endif
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->visible = 1; /* drawn */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(gWorldState.flagBanks[6][flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            Enemy_SendChangedMessage(t, 0x1E);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
