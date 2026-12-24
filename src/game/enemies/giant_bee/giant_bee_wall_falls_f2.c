/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_wall_falls_f2.c */
/* Giant bee (type 6), File 2: falling from a wall or the ceiling, appearing on a wall and reacting to a hit. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "enemy_ai.h"
#include "giant_spider_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "enums/act_giant_bee.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD40: the height of the floor below it */
} WallGiantBee;



/* Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when unk43[1] of its enemy set is 1 (not known what it is
   for).
   File 2 only. */
void GiantBee_FallFromWallStep(Thing *t) {
    WallGiantBee *bee = (WallGiantBee *)t;
    f32 floor;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(D_2492F8 + bee->floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_2492F8 + bee->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        floor = bee->floorY;
        if (!(floor < t->pos[1])) {
            t->pos[1] = floor;
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7.
   File 2 only. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            t->posture = 3;
            Char_BounceHeadingOffWall(&t->actor, ((WallGiantBee *)t)->normal);
            t->unkD0 = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (t->pos[1] <= t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1,
   step 10; with no wall near, to action 1, step 0.
   File 2 only. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    WallGiantBee *bee = (WallGiantBee *)t;
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->posture = 1;
        if (gEnemySets[t->set].released != 0) {
            t->visible = 1; /* drawn */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(&t->actor, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
                Vec3_Add(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            FIELD(t, u8, 0xC48) = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by
   how hard the hit was.
   File 2 only. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = GIANT_BEE_ACT_HURT;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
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
