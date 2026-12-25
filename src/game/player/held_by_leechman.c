// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_leechman.c */
/* A character held by a Leechman (action 5, step 11 in both games), from the front or from behind. The Leechman's own
   side is in leechman_grabs_f1.c.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_by_leechman.h"
#include "enums/actor_type.h"

#define TWO_PI 6.2831855f
#define PLACE_FRAMES (gOptions.halfRate ? 8 : 16)   /* it is pulled into place over 8 frames at 30 a second */

/* A Leechman has hold of the character: it is pulled into place, squeezed, and then breaks free or falls dead.
   Runs every frame while the character is in action 5, step 11 (entry 11 of the paired-motion tables D_006DD850 and
   D_0071EA20, the tables the games run for a character held by an enemy); you see the Leechman wrap round it. In:
   o, the character. Out: nothing. The holder is kept in unkB24.
   Name: worked out from what it does.

   Pieces (act[2]; act[3] is 1 when the Leechman is behind, 0 in front):
     0       takes the Leechman that hit it as its holder and tells it "caught"
     1       waits up to one second for the Leechman to say it is ready
     2       is pulled into place over PLACE_FRAMES (8 frames, about a quarter of a second) and turned to it; the
             first squeeze (hit kind 10, this hold's first hurt in the game's table of hits)
     3       squeezed (hit kind 11 at each mark of the animation) until health runs out or the Leechman ends it
     10, 11  breaks free (only other code sets piece 10; which code is not traced yet)
     30, 31  falls dead beside the Leechman
     50      starts dying (action 4, step 6)
     0xFF    one second of not being hit, then stands

   Animations: gLeechmanFrontMotions or gLeechmanBehindMotions, four per motion set (motionGroup): 0 caught, 1
   squeezed, 2 breaking free, 3 falling dead. Blends are in frames. Positions are in game units; 0x8000 is half a
   turn.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldByLeechman(DrawObjFull *o) {
    s16 heading;
    Vec3 at;
    Vec3 fallAt;
    Enemy *by = NULL;
    u8 step = o->act[2];

    /* This frame: walls do not stop it, it keeps its floor, its animation moves it its own distance and (File 1)
       nothing can hit it (the frame's movement marks, moveFlags). */
    o->moveFlags |= VER(0xF, 0xB);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        /* The Leechman let go (it left its holding action, or was hurt): stand, unless the character is already
           breaking free, falling dead or dying. While waiting (piece 1) only an offline game lets go. */
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        /* A player the Leechman no longer targets stands, from piece 2 on, unless it is breaking free or dying. */
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* Piece 0: pair with the Leechman (its grab kind 13), note which side it came from, and give it one second
       (timer0: 30 frames at 30 a second) to get ready. */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)by;
        o->grabPartner = by->set;
        by->grabHeld = 1;
        by->grabAnswer = GRAB_CAUGHT;
        by->foundIndex = o->kind;
        by->found = o;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        by->hitWhere = o->act[3];
        by->grabKind = 13;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    /* Piece 1: the second runs out: stand. The Leechman says GRAB_READY: start the caught animation and work out
       the spot to be pulled to (gLeechmanCatchOffset, turned by the Leechman's heading). */
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4]);
                }
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
                at = gLeechmanCatchOffset;
                flvecRotY(&at.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
                o->moveStart[0] = by->pos[0] + at.x;
                o->moveStart[1] = by->pos[1] + at.y;
                o->moveStart[2] = by->pos[2] + at.z;
                *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
                o->timer2 = PLACE_FRAMES;
            } else {
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    /* Piece 2: slide smoothly to that spot and turn to face the Leechman (or its way, from behind); when the caught
       animation ends, start the squeeze and take the first hit. */
    case 2:
        if (o->timer2 != 0) {
            o->timer2--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, PLACE_FRAMES - o->timer2, PLACE_FRAMES);
        }
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 1]);
            } else {
                Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 1]);
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 10);
        }
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* Piece 3: squeezed. At one health point left, or when the Leechman sends GRAB_KILL (99), fall dead (piece
       30). */
    case 3:
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 11);
        }
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 30;
        }
        break;
    /* Pieces 10 and 11: tell the Leechman "I got away" and play the breaking-free animation from its frame 36 to
       its end. Walls stop it again (MOVE_NO_WALLS off). */
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 36.0f, 10.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 2]);
        } else {
            Char_StartMotionRef(o, 36.0f, 10.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 2]);
        }
        o->moveFlags &= ~1;
        break;
    case 11:
        o->moveFlags &= ~1;
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Piece 30: tell the Leechman "it has me on the floor", put the character at gLeechmanFallOffset from it, and
       start the falling-dead animation, with the "falling dead" mark (status bit 0x40000, File 2 0x100000), which
       the end of a hold takes off again. */
    case 30:
        o->act[2]++; /* on to the next piece */
        o->status |= VER(0x40000, 0x100000);
        by->grabAnswer = GRAB_DOWN;
        fallAt = gLeechmanFallOffset;
        flvecRotY(&fallAt.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
        o->moveStart[0] = by->pos[0] + fallAt.x;
        o->moveStart[1] = by->pos[1] + fallAt.y;
        o->moveStart[2] = by->pos[2] + fallAt.z;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        if (o->act[3] == 0) {
            o->rot[1] = by->rot[1] + 0x8000;
        } else {
            o->rot[1] = by->rot[1];
        }
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 3]);
        }
        break;
    /* Piece 31: when the animation ends, or the Leechman sends GRAB_DEAD, health goes to 0. */
    case 31:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0 || o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0; /* no health left */
            o->act[2] = 50;
        }
        break;
    /* Piece 50: drop what it holds and start dying (action 4, step 6). It gets the dead marks (status bits 0x120,
       File 2 0x140) and the dying-here mark (0x1000, File 2 0x400000), as every hold's death does. */
    case 50:
        o->status |= VER(0x120, 0x140);
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        start_step(o, 4, 6);
        o->status |= VER(0x1000, 0x400000);
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        break;
    }
}
