// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_zombie.c */
/* A character held by a zombie (action 5, step 1 in both games), from the front or from behind: bitten until it
   breaks free, pushes the zombie off or falls to the floor, where it goes on.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_by_zombie.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/character.h"

#define FLOOR_MOTIONS VER(7, 5)     /* animations of gZombieFloorMotions for each motion set */

/* Picks one of two numbers by whether the zombie holds the character from the front (`front`) or from behind
   (`behind`, when act[3] is 1). Char_HeldByZombie uses it to pick each bite's hit kind and animation.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u8 by_side(DrawObjFull *o, u8 front, u8 behind) {
    return o->act[3] ? behind : front;
}

/* A zombie has hold of the character. It waits for the zombie to reach it, is bitten again and again (each bite one
   of two animations, as gZombieBiteOrder says), and then breaks free, pushes the zombie off, or falls and is bitten
   on the floor until it dies or gets away. The zombie is moved along with the character's animation.
   Runs every frame while the character is in action 5, step 1 (entry 1 of the tables the games run for a character
   held by an enemy, D_006DD850 and D_0071EA20); you see the zombie grab and bite. In: o, the character. Out:
   nothing. The holder is kept in unkB24.
   Name: worked out from what it does.

   Pieces (act[2]; act[3] is 1 when held from behind):
     0        pairs with the zombie (grab kind GRAB_KIND_FRONT or GRAB_KIND_BEHIND) and faces it
     1        waits up to one second for the zombie to be ready
     2        the caught animation
     3 to 6   bitten (hit kinds 4 then 5 from the front, 6 then 7 from behind: the zombie bite's entries in the
              game's table of hits) until health runs out (piece 30) or the zombie sends GRAB_KILL (piece 10 with
              health left, else 30)
     10, 11   breaks free (Mark, when hit mark 1 is on, kicks the zombie off instead: gKickOffMotions; which hits put
              that mark on is not traced yet)
     20, 21   pushes the zombie off (only other code sets piece 20; which code is not traced yet)
     30, 31   falls to the floor (File 1: nothing can hit it meanwhile)
     32 to 34 bitten on the floor, by the bite order, until the zombie sends GRAB_DEAD (piece 50)
     35, 36   gets away from the floor; 37, 38 kicks it off from the floor (both set only by other code)
     50 to 52 dies
     0xFF     one second of not being hit; Mark (this machine's player, hit flag 1, run and aim held) goes straight
              into his special action (action 2, step 0x15; File 2 0x1F) at piece 10; else stands
   Animations: gZombieFrontMotions or gZombieBehindMotions, six per motion set (motionGroup), by where this code uses
   them: 0 caught, 1 and 2 bitten, 3 breaking free, 4 pushing off, 5 falling; gZombieFloorMotions (7 per set in File
   1, 5 in File 2): 0 and 1 bitten, 2 getting away, 3 kicking off, 4 dying. Frames: 30 a second; a count halved under
   gOptions.halfRate is given in sixtieths of a second.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldByZombie(DrawObjFull *o) {
    Enemy *by = NULL;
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
        /* Let go: while waiting, only an offline game stands; breaking free, falling, on the floor or dying go on;
           bitten on the floor (33, 34) without GRAB_DEAD: get up (action 3, step 0x10); anything else stands. */
        if (freed) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 11:
            case 21:
            case 30:
            case 31:
            case 32:
            case 35:
            case 36:
            case 37:
            case 38:
            case 50:
            case 51:
            case 52:
                break;
            case 33:
            case 34:
                if (o->grabSignal != GRAB_DEAD) {
                    start_step(o, 3, 0x10);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return;
                }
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
    /* Piece 0: pair with the zombie that hit it, note which side it came from, face it, and give it one second
       (timer0) to be ready. */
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
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        by->hitWhere = o->act[3];
        by->grabKind = o->act[3] ? GRAB_KIND_BEHIND : GRAB_KIND_FRONT;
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
    /* Piece 1: keep facing it. The second runs out: stand. GRAB_READY: the caught animation. */
    case 1:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6]);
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
    /* Piece 2: when the caught animation ends, start the bites at the order's second entry. */
    case 2:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gZombieBiteOrder[0];
            o->timer2 = 1;
        }
        break;
    /* Pieces 3 and 5: the next bite animation, the one the bite order names. */
    case 3:
    case 5:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &gZombieFrontMotions[(gZombieBiteOrder[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &gZombieBehindMotions[(gZombieBiteOrder[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    /* Piece 4: the first bite's hit. Piece 6: a bite plays; at its end the next one (piece 5) and its hit. The end
       of the hold (pieces 10 and 30) is sent at once in sessions of sub-mode 1 or 2. */
    case 4:
        o->act[2] = 6;
        Char_TakeHitByKind(o, by_side(o, 4, 6));
        /* runs on into piece 6 */
    case 6:
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 10;
            } else {
                o->act[2] = 30;
            }
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            Char_TakeHitByKind(o, by_side(o, 5, 7));
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
            case 30:
                if (o->type == ACTOR_TYPE_NPC) {
                    o->status |= VER(0x10000000, 0x80000);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    o->status &= VER(~0x10000000, ~0x80000);
                } else {
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    /* Pieces 10 and 11: tell the zombie "I got away" and play the breaking-free animation to its end. */
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->character == CHARACTER_MARK && (o->hitFlags & 1)) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gKickOffMotions[0]);
        } else if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 3]);
        }
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 20 and 21: tell the zombie "I pushed you off" and play the push to its end. */
    case 20:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_KICKED_OFF;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 4]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 4]);
        }
        break;
    case 21:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 30 and 31: tell the zombie "it has me on the floor" and fall; then the floor bites start. */
    case 30:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_DOWN;
        }
#ifdef VERSION_F1
        o->moveFlags |= 4; /* for this frame: nothing can hit it */
#endif
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 5]);
        }
        break;
    case 31:
#ifdef VERSION_F1
        o->moveFlags |= 4; /* for this frame: nothing can hit it */
#endif
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gZombieBiteOrder[0];
            o->timer2 = 1;
        }
        break;
    /* Pieces 32 to 34: (from behind, turned round half a turn first) bitten on the floor; each bite's animation by the
       bite order, which starts over when its count (timer1) runs out; GRAB_DEAD from the zombie: health 0, dying. */
    case 32:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] != 0) {
            o->rot[1] += 0x8000;
        }
        /* runs on into piece 33 */
    case 33:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 0.0f,
                            &gZombieFloorMotions[(gZombieBiteOrder[o->timer2] != 0) +
                                                 (u8)o->motionGroup * FLOOR_MOTIONS]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 34:
        if (o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0; /* no health left */
            o->act[2] = 50;
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            if (--o->timer1 == 0) {
                o->timer1 = gZombieBiteOrder[0];
                o->timer2 = 1;
            }
            o->act[2] = 33;
        }
        break;
    /* Pieces 35 to 38: get away from the floor, or kick the zombie off from it. */
    case 35:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 2]);
        break;
    case 36:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 37:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 3]);
        break;
    case 38:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 50 to 52: the dying animation; then a computer character starts dying (action 4, step 10) and a player
       picks its end (Char_PickEndAction). */
    case 50:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 4]);
        break;
    case 51:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 52:
        o->status &= VER(~0x40000, ~0x100000);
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
        if (o->character == CHARACTER_MARK && (o->hitFlags & 1) && o->kind == gGamePlayerNo[0] &&
            (o->ctrl.cur & CTRL_RUN) &&
            (o->ctrl.cur & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = VER(0x15, 0x1F);
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return;
        }
        stand_again(o, 15.0f);
        return;
    }
    /* The zombie moves with the character: it is carried by the character's last move. */
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}

/* The motion of kicking a zombie off. */
MotRef gKickOffMotions[1] = { { { 0x20, 0, 304, 304 } } };

/* When the zombie's bites hurt while it holds on: three rows, each ended by 0xFF. */
u8 gZombieBiteOrder[24] = { 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF };
