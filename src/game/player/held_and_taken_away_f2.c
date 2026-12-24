// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_and_taken_away_f2.c */
/* A character caught by an enemy that takes it away for good (action 5, step 22). */

#include "grabbed.h"
#include "game.h"
#include "effect_starters_f2_decls.h"
#include "held_and_taken_away_f2.h"
#include "enums/actor_type.h"

/* So many frames, or half of them when the game runs at half rate.
   File 2 only. */
#define FRAMES_60(n) (gOptions.halfRate ? (n) / 2 : (n))

/* Keeps a number between two others.
   File 2 only. */
#define KEEP_BETWEEN(n, low, high) (n) = (n) > (high) ? (high) : (n) < (low) ? (low) : (n)

/* Where an enemy's matrix puts it. Written this way so it rebuilds the original exactly; the game plays the same.
   match: as a Vec3, for the order of the loads. File 2 only. */
#define SPOT(t) ((Vec3 *)&(t)->mtx[12])

/* One of the two motions of being hurt.
   File 2 only. */
#define EITHER_HURT_MOTION(o) (((u16)random_number(1) & 1) + 1 + (u8)(o)->motionGroup * 4)

/* Action 5, step 22: the character stands in front of the enemy until it is reached, then is hurt over and over; it is
   let go, or taken: drawn to the enemy, hidden, and put into action 1, step 186.
   File 2 only. */
void Char_HeldAndTakenAway(DrawObjFull *o) {
    Vec3 from;
    Vec3 to;
    Enemy *by = NULL;
    Enemy *who;
    u8 step = o->act[2];

    /* for this frame: walls do not stop it, it keeps its floor, it moves as far as its animation does, flag 0x10 (not
       known yet) */
    o->moveFlags |= 0x1B;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 2:
            case 3:
                o->act[2] = 10;
                break;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 2:
            case 3:
                o->act[2] = 10;
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
        who = by;
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)who;
        o->grabPartner = who->set;
        who->grabHeld = 1;
        who->grabAnswer = GRAB_CAUGHT;
        who->foundIndex = o->kind;
        who->found = o;
        o->rot[1] = who->rot[1] + 0x8000;
        o->timer0 = FRAMES_60(60);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldAndTakenMotions[(u8)o->motionGroup * 4]);
        from.x = ((Vec3 *)o->pos)->x - ((Vec3 *)who->pos)->x;
        from.y = ((Vec3 *)o->pos)->y - ((Vec3 *)who->pos)->y;
        from.z = ((Vec3 *)o->pos)->z - ((Vec3 *)who->pos)->z;
        from.y = 0.0f;
        flvecRotY((f32 *)&from, -(kGpTwoPi * (f32)(s32)(u16)who->rot[1] / 65536.0f));
        from.x = -50.0f;
        from.y = 0.0f;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: through the array. */
        KEEP_BETWEEN(((f32 *)&from)[2], 440.0f, 440.0f);
        flvecRotY((f32 *)&from, kGpTwoPi * (f32)(s32)(u16)who->rot[1] / 65536.0f);
        ((Vec3 *)o->pos)->x = from.x + SPOT(who)->x;
        ((Vec3 *)o->pos)->y = from.y + SPOT(who)->y;
        ((Vec3 *)o->pos)->z = from.z + SPOT(who)->z;
        o->moveFlags &= ~1;
        return;
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
            return;
        }
        o->timer0--;
        if (o->grabSignal == GRAB_READY) {
            o->act[2] = 3;
            o->grabSignal = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[EITHER_HURT_MOTION(o)]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 0x30);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[EITHER_HURT_MOTION(o)]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_TakeHitByKind(o, 0x31);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            o->act[2] = 2;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->kind == gGame.playerNo) {
                o->act[2] = 20;
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
        }
        return;
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        o->timer3 = FRAMES_60(16);
    case 11:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 12:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[(u8)o->motionGroup * 4 + 3]);
        return;
    case 13:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 20:
        o->act[2]++; /* on to the next piece */
        o->timer3 = FRAMES_60(10);
        by->grabAnswer = GRAB_READY;
        o->hp = 1;
    case 21:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 22:
        o->act[2]++; /* on to the next piece */
        request_class0_actor_sound(o, 5);
        to = gTakenAwaySpot;
        flvecApplyMat33_2(&to, by->mtx);
        to.x += by->mtx[12];
        to.y += by->mtx[13];
        to.z += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = to;
        o->timer3 = FRAMES_60(30);
    case 23:
        request_class0_actor_sound(o, (u16)random_number(1) & 1 ? 12 : 13);
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Vec3_BlendSpeedingUp(o->pos, o->moveSum, o->moveStart, FRAMES_60(30) - o->timer3, FRAMES_60(30));
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 24:
        o->act[2]++; /* on to the next piece */
        o->timer3 = FRAMES_60(46);
    case 25:
        o->visible = 0; /* not drawn */
        if (--o->timer3 <= 0) {
            o->act[2] = 30;
        }
        break;
    case 30:
        o->visible = 0; /* not drawn */
        start_step(o, 1, 186);
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        return;
    case 0xFF:
        o->noHitTimer = FRAMES_60(60);
        stand_again(o, 15.0f);
        break;
    }
}
