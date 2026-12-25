// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > held_by_neptune_f1.c */
/* A character in the jaws of Neptune, the giant shark (action 5, step 3 of File 1).

   Games: File 1 only.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_by_neptune_f1.h"
#include "enums/actor_type.h"

/* The shark has the character: it is turned round to face it, bitten, and then gets away, kicks free or dies. While
   it is held the shark is moved along with the character's animation.
   Runs every frame while the character is in action 5, step 3 (entry 3 of File 1's paired-motion table D_006DD850,
   the table it runs for a character held by an enemy); you see the shark's jaws close on it. In: o, the character.
   Out: nothing. The holder is kept in unkB24.
   Name: worked out from what it does.

   Pieces (act[2]):
     0      takes the shark that hit it as its holder and tells it "caught"
     1      turns round to face the shark over 10 frames, then waits until 16 have passed
     2      caught, until the shark is ready (or the animation reaches its mark 0x40, a point the animation marks)
     3      the first bite (hit kind 0x12, this hold's first hurt in the game's table of hits)
     4      bitten (hit kind 0x13 at each mark of the animation) until the shark ends it or health runs out
     5, 6   gets away
     7, 8   kicks the shark off (only other code sets piece 7; which code is not traced yet)
     9, 10  dies of the bites
     0xFF   one second of not being hit, then stands

   Animations (gHeldByNeptuneMotions, five per motion set, motionGroup), by where this code uses them: 0 caught, 1
   bitten, 2 dying, 3 getting away, 4 kicking free. Frames: 30 a second; a count halved under gOptions.halfRate is
   given in sixtieths of a second; 0x8000 is half a turn.

   How the games differ: File 2's table (D_0071EA20) holds Char_ReturnToStanding at step 3 instead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_HeldByNeptune(DrawObjFull *o) {
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= 0xC; /* this frame: nothing can hit it; its animation moves it its own distance */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* After the first piece: is the shark still holding it? A player the shark no longer targets stands. */
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        /* The shark let go (it left its holding action, or was hurt): before the bite, stand; while bitten, be
           knocked down, unless the shark has just sent GRAB_KILL. */
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 3:
            case 4:
                if (o->grabSignal != GRAB_KILL) {
                    Char_KnockDown(o);
                    return;
                }
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* Piece 0: work out the turn per frame to face the shark over 10 frames (timer1), pair with the shark (its grab
       kind 4), and wait 16 frames (timer2).
       @bug: the turn is worked out before the shark is looked up, while `by` still holds nothing (NULL), so it reads
       a heading from the console's memory near address 0, not the shark's; the turn the character makes comes from
       that. */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        o->timer1 = gOptions.halfRate ? 5 : 10;
        o->easeHeading = (s16)((u16)(by->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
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
        by->grabKind = 4;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->timer2 = gOptions.halfRate ? 8 : 16;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* Piece 1: turn a little each frame; when the wait is over, face the shark exactly and start the caught
       animation. */
    case 1:
        if (o->timer2-- == 0) {
            o->act[2]++; /* on to the next piece */
            o->rot[1] = by->rot[1] + 0x8000;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByNeptuneMotions[(u8)o->motionGroup * 5]);
        } else if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->easeHeading;
            if (o->timer1 == 0) {
                o->rot[1] = by->rot[1] + 0x8000;
            }
        }
        break;
    /* Piece 2: caught. When the shark says GRAB_READY, or the animation reaches its mark 0x40, start the bitten
       animation. */
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->grabSignal == GRAB_READY || (o->motionTracks[0].event & 0x40)) {
            o->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            o->timer0 = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByNeptuneMotions[(u8)o->motionGroup * 5 + 1]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    /* Piece 3: the first bite, at the animation's first mark. */
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x12);
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 4: another bite at each mark. Under 2 health points: die (piece 9). GRAB_KILL (99) from the shark: get
       away (piece 5). */
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x13);
        }
        if (o->hp < 2) {
            o->act[2] = 9;
        } else if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Pieces 5 and 6: tell the shark "I got away" and play the getting-away animation to its end. */
    case 5:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &gHeldByNeptuneMotions[(u8)o->motionGroup * 5 + 3]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 7 and 8: play the kick and tell the shark "I pushed you off". */
    case 7:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &gHeldByNeptuneMotions[(u8)o->motionGroup * 5 + 4]);
        by->grabAnswer = GRAB_KICKED_OFF;
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Piece 9: health 0; the shark is told GRAB_ESCAPED (it lets go) and the dying animation starts. */
    case 9:
        o->act[2]++; /* on to the next piece */
        o->hp = 0; /* no health left */
        by->grabAnswer = GRAB_ESCAPED;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByNeptuneMotions[(u8)o->motionGroup * 5 + 2]);
        break;
    /* Piece 10: when the animation ends, a computer character starts dying at once (action 4, step 10) and drops
       what it holds; a player character picks its end through Char_PickEndAction. Status bit 0x40000 is cleared:
       what it is for is not known yet. */
    case 10:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status &= ~0x40000;
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        return;
    }
    /* The shark moves with the character: it is carried by the character's last move. */
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}
