// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_dog.c */
/* A character a dog has jumped at (action 5, step 8 in both games): it is knocked down from the front or the back,
   bitten on the floor, and then gets up, kicks the dog off or dies.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_by_dog.h"
#include "enums/actor_type.h"

/* A dog has jumped at the character: it falls (one way when the dog is in front, the other when it is behind), is
   bitten on the floor, and then gets up, kicks the dog off or dies.
   Runs every frame while the character is in action 5, step 8 (entry 8 of the paired-motion tables D_006DD850 and
   D_0071EA20, the tables the games run for a character held by an enemy); you see it pinned and bitten by the dog.
   In: o, the character. Out: nothing. The holder is kept in unkB24.
   Name: worked out from what it does.

   Pieces (act[2]):
     0     takes the dog that hit it as its holder and tells the dog "caught"
     1, 2  faces the dog (or turns its back) and starts falling over
     3     lands on the floor; the first bite (hit kind 0x1A, the number of this hold's first hurt in the game's
           table of hits)
     4     bitten on the floor (hit kind 0x1B on each bite) until the dog sends its end signal or health runs out
     5, 6  the dog lets go: it gets up
     7, 8  it kicks the dog off (only other code sets piece 7; which code is not traced yet)
     9, 10 dies of the bites
     0xFF  one second of not being hit, then stands

   Animations (gHeldByDogMotions, six per motion set, the set by motionGroup), by where this code uses them: 0 falling
   with the dog in front, 1 bitten, 2 getting up, 3 dying, 4 kicking the dog off, 5 falling with the dog behind.
   Blends are in frames.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldByDog(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];
    s32 freed;

    /* This frame: its animation moves it its own distance and (File 1) nothing can hit it (the frame's movement
       marks, moveFlags). */
    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* After the first piece: is the dog still holding it? It lets go when it is gone, is no longer in its biting
       action, was hurt, or (for a player, after piece 1) has turned to another target. */
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        freed = 0;
        if (by == NULL) {
            freed = 1;
        } else {
            if (!by->active) {
                freed = 1;
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                freed = 1;
            }
            if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind && o->act[2] > 1) {
                freed = 1;
            }
        }
        /* Let go while falling: stand. Let go while bitten on the floor (animation 1 or 51 playing): get up
           (action 3, step 0x10). */
        if (freed) {
            switch (o->act[2]) {
            case 2:
                o->act[2] = 0xFF;
                break;
            case 4:
                if (((u8)o->motionGroup == 0 && o->motionTracks[0].motion == 1) ||
                    ((u8)o->motionGroup == 1 && o->motionTracks[0].motion == 51)) {
                    start_step(o, 3, 0x10);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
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
    /* Piece 0: find the dog from the hit record and pair the two (the dog's grab kind 10). */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 10;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* Pieces 1 and 2: face the dog when it is in front (act[3] 0), or take its heading when it is behind (act[3] 1;
       0x8000 is half a turn), and start falling. */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* runs on into piece 2 */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        o->rot[1] = by->rot[1] + (o->act[3] ? 0 : 0x8000);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)(o->act[3] ? 5 : 0) + (u8)o->motionGroup * 6]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    /* Piece 3: when the fall ends, start the bitten animation (from behind, turned round half a turn first) and take
       the first bite. */
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 1]);
            } else {
                o->rot[1] += 0x8000;
                Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 1]);
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            o->act[2]++; /* on to the next piece */
            Char_TakeHitByKind(o, 0x1A);
        }
        return;
    /* Piece 4: each time the bitten animation reaches its bite mark, another bite. At one health point left it dies
       (piece 9); when the dog sends GRAB_KILL (99) the character gets up (piece 5). */
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1B);
        }
        if (o->hp == 1) {
            o->grabSignal = 0;
            o->act[2] = 9;
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 3]);
        } else if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Pieces 5 and 6: tell the dog "I got away" and play the getting-up animation to its end. */
    case 5:
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 2]);
        o->act[2]++; /* on to the next piece */
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 7 and 8: tell the dog "I pushed you off" and play the kick to its end. Only other code sets piece 7
       (which code is not traced yet). */
    case 7:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Piece 9: the dying animation plays to its end. */
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 10: health 0. A computer character starts dying at once (action 4, step 10) and drops what it holds; a
       player character picks its end through Char_PickEndAction. The "falling dead" mark (status bit 0x40000, File
       2 0x100000) is cleared:
       what it is for is not known yet. */
    case 10:
        o->status &= VER(~0x40000, ~0x100000);
        o->hp = 0; /* no health left */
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
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}
