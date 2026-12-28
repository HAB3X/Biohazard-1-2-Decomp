// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > bitten_by_pattern_f1.c */
/* A character held from the front or the back and bitten with two animations in a set order (action 5, step 16 of
   File 1).

   Games: File 1 only.
   Versions: Japanese. */

#include "grabbed.h"
#include "bitten_by_pattern_f1.h"
#include "enums/actor_type.h"

/* Turns the character towards the enemy, or away from it when it was caught from behind (0x8000 is half a turn). */
#define FACE_HOLDER(o, by) \
    (o)->rot[1] = ((o)->act[3] ? 0x8000 : 0) + Geom_HeadingTo((o)->pos, (by)->pos)

/* An enemy catches the character from the front or the back; once it is ready the character is bitten again and
   again, each time with one of two animations as gBitePattern says, until it is let go. The enemy is moved along
   with the character's animation.
   Runs every frame while the character is in action 5, step 16 (entry 16 of File 1's paired-motion table
   D_006DD850, the table File 1 runs for a character held by an enemy); you see the enemy biting it. It starts when
   an enemy grabs with grab kind 20; which enemy that is, is not traced yet. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]; act[3] is 1 when caught from behind):
     0          pairs with the enemy (its grab kind 20) and faces it
     1          waits up to one second for the enemy to be ready
     2          the caught animation
     3 to 6     bitten: each bite picks animation 1 or 2 from gBitePattern (0: 1, else 2) and hurts (hit kinds 0x24 then
                0x25 from the front, 0x26 then 0x27 from behind)
     10, 11     let go: under 2 health points, or the enemy sends GRAB_KILL
     0xFF       one second of not being hit, then stands

   Animations: gBittenFromFrontMotions or gBittenFromBehindMotions, five per motion set (motionGroup): 0 caught, 1
   and 2 bitten, 3 let go. Frames: 30 a second; a count halved under gOptions.halfRate is given in sixtieths of a
   second.

   How the games differ: File 2's table (D_0071EA20) holds Char_ReturnToStanding at step 16.

   Games: File 1 only.
   Versions: Japanese. */
void Char_BittenByPattern(DrawObjFull *o) {
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= 0xC; /* this frame: nothing can hit it; its animation moves it its own distance */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* After the first piece: the enemy let go (it left its holding action or was hurt): stand, unless already being
       let go (piece 11); while waiting, only an offline game stands. A player the enemy no longer targets stands
       from piece 2 on. */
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
            case 11:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind && o->act[2] > 1) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* Piece 0: pair with the enemy, note which side it came from, face it, and give it one second (timer0: 30
       frames at 30 a second, 60 at the 60-a-second rate) to be ready. The holder is kept in unkB24; unkB9D[2] is a
       byte of the grab's own (not named yet) that starts at 0. */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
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
        FACE_HOLDER(o, by);
        by->hitWhere = o->act[3];
        by->grabKind = 20;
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
    /* Piece 1: keep facing it. The second runs out: stand. GRAB_READY from the enemy: start the caught animation. */
    case 1:
        FACE_HOLDER(o, by);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromFrontMotions[(u8)o->motionGroup * 5]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromBehindMotions[(u8)o->motionGroup * 5]);
                }
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            } else {
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    /* Piece 2: when the caught animation ends, start the bites at the pattern's second entry (timer2 1). */
    case 2:
        FACE_HOLDER(o, by);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gBitePattern[0];
            o->timer2 = 1;
        }
        break;
    /* Pieces 3 and 5: start the next bite animation, the one gBitePattern names for this bite. */
    case 3:
    case 5:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gBittenFromFrontMotions[(gBitePattern[o->timer2] ? 2 : 1) +
                                                                        (u8)o->motionGroup * 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gBittenFromBehindMotions[(gBitePattern[o->timer2] ? 2 : 1) +
                                                                        (u8)o->motionGroup * 5]);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    /* Piece 4: the first bite's hit. Piece 6: when a bite animation ends, the next bite (piece 5) and its hit. Under
       2 health points, or GRAB_KILL (99) from the enemy: let go (piece 10). While a game runs (gOptions.unk3B is 1
       or 2) that change is sent to the other machines at once, a computer character's with status bit 0x10000000
       set while it is sent (what that bit is for is not known yet). */
    case 4:
        o->act[2] = 6;
        Char_TakeHitByKind(o, o->act[3] ? (u8)0x26 : (u8)0x24);
        /* runs on into piece 6 */
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            Char_TakeHitByKind(o, o->act[3] ? (u8)0x27 : (u8)0x25);
        }
        if (o->hp < 2) {
            o->act[2] = 10;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
                if (o->type == ACTOR_TYPE_NPC) {
                    o->status |= 0x10000000;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    o->status &= ~0x10000000;
                } else {
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    /* Pieces 10 and 11: tell the enemy "I got away", play the let-go animation to its end, and stand. */
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromFrontMotions[(u8)o->motionGroup * 5 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromBehindMotions[(u8)o->motionGroup * 5 + 3]);
        }
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        return;
    }
    /* The enemy moves with the character: it is carried by the character's last move. */
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}

/* When the bites hurt: three rows, each ended by 0xFF. */
u8 gBitePattern[24] = { 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF };
