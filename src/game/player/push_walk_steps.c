// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > push_walk_steps.c */
/* Online: which walking step another machine's character shows while it is moved smoothly to the place it reached
   there.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "grabbed.h"
#include "push_walk_steps.h"

/* START_NEW_STEP and START_OTHER_STEP: start a step of action 1 unless the character is in it already.
   START_NEW_STEP looks at the step only; START_OTHER_STEP also at the action, for when it may be in another action by
   now. */
#define START_NEW_STEP(step)                                                  \
    if (o->act[1] != step) {                                                  \
        start_step(o, 1, step);                                               \
    }
#define START_OTHER_STEP(step)                                                \
    if (o->act[0] != 1 || o->act[1] != step) {                                \
        start_step(o, 1, step);                                               \
    }

/* IS_BACKWARDS: whether it walks backwards: the place is more than a quarter turn (0x4000) from where it faces, but
   the heading it ends with is within a quarter turn of it. */
#define IS_BACKWARDS(o, way)                                                  \
    ((u16)((way) - (o)->rot[1] + 0x4000) >= 0x8000 && (u16)((o)->pushEndHeading - (o)->rot[1] + 0x4000) < 0x8000)

/* Picks the walking step that fits how fast another machine's character is being moved to its place (pushStep, game
   units a frame) and turned (pushTurn, a frame; 0x10000 is a full turn): standing, turning on the spot, walking,
   backing away, or running.
   Runs every frame of such a move (Char_StepNetPush, online only, for characters this machine does not run); you see
   the other player walk or run to where they are. In: o, the character. Out: nothing.
   Name: worked out from what it does ("push" here is that online move towards the reported place, pushStep and
   pushEnd, not the pushing of an object).

   Each way of moving has its own steps (step numbers of action 1, in hex), and it keeps to the way it is in:
     usual (set 0)        0 stand, 1 and 2 turn, 3 walk (under 3.5 a frame), 6 run, 9 back away
     set 1 (0x4A to 0x55) 0x4A stand, 0x4B and 0x4C turn, 0x4D walk (under 1.2), 0x50 run, 0x53 back away
     set 2 (0x74 to 0x7C) 0x74 stand, 0x75 and 0x76 turn, 0x77 walk, 0x7A back away (the way of moving step 0x63
                          leads into after a climb)
     sitting at a wall    0x81, edging sideways 0x82 and 0x83
     step 0xCD            0xCD, its sideways moves 0xD0 and 0xD1
     a shouldered pair    (motionKind 0x16) 0x98 stand, 0x9B forward, 0x9E back
   Speeds are in game units a frame. Under 0.5 a frame counts as standing; turns under 128 a frame (of the 65536 in a
   full turn; in set 0 under 0x100, or 0x40 while mark 0x80 is set in its status) count as not turning. That status
   mark (File 2: 0x20; what else it changes is not known yet) also stops backing away in set 0.

   How the games differ: in File 2 a character with its weapon up (mark 0x40000 in its status) stays in action 2
   (aiming):
   it walks aiming (step 0x32) when moved 0.6 a frame or more, and stands aiming (step 1, or step 2 at piece 0x1E for
   weapons with flag 8 in gWeapons) when slower, keeping its count in act[3]. File 2's shouldered pair also stands
   when moved under 0.5 a frame.

   Games: Both games.
   Versions: Japanese. */
void Char_ChoosePushStep(DrawObjFull *o) {
    f32 dist = flvecCalcLength(o->pushStep);
    s16 heading = Geom_HeadingTo(o->pos, o->pushEnd);
    s16 way;
    s32 least;
#ifdef VERSION_F2
    u8 volleys;
#endif

    /* motionKind 0x15 (not named yet) keeps its step. */
    if (o->motionKind == 0x15) {
        return;
    }
#ifdef VERSION_F2
    /* File 2: weapon up. D_002492A4 is a number kept in the game's data: 0.6 game units a frame. */
    if (o->status & 0x40000) {
        if (o->act[0] == 2) {
            switch (o->act[1]) {
            case 0x32:
                if (dist <= D_002492A4) {
                    if (o->act[2] < 0x14) {
                        start_step(o, 2, 1);
                    } else if (gWeapons[(u16)o->weaponKind][0] & 8) {
                        volleys = o->act[3];
                        o->act[0] = 2;
                        o->act[1] = 2;
                        o->act[2] = 0x1E;
                        o->act[3] = 0;
                        Char_SaveStart(o); /* remember where it stands as this begins */
                        o->act[3] = volleys;
                    }
                }
                break;
            case 1:
                if (dist >= D_002492A4) {
                    start_step(o, 2, 0x32);
                }
                break;
            case 2:
                if ((gWeapons[(u16)o->weaponKind][0] & 8) && o->pushTime != 0 && dist >= D_002492A4) {
                    volleys = o->act[3];
                    o->act[0] = 2;
                    o->act[1] = 0x32;
                    o->act[2] = 0x14;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    o->act[3] = volleys;
                }
                break;
            }
        } else {
            start_step(o, 2, 0);
        }
        return;
    }
#endif
    /* Only action 1 has walking steps. */
    if (o->act[0] != 1) {
        return;
    }
    /* Step 0xCD and its sideways moves: no move left or under 0.5 a frame stays at 0xCD; else the side the place is
       on picks 0xD1 or 0xD0. */
    switch (o->act[1]) {
    case 0xCD:
    case 0xD0:
    case 0xD1:
        if (o->pushTime == 0) {
            START_NEW_STEP(0xCD);
        } else if (dist < 0.5f) {
            START_NEW_STEP(0xCD);
        } else if (get_shorter_turn_direction(o->rot[1], heading) == 1) {
            START_OTHER_STEP(0xD1);
        } else {
            START_OTHER_STEP(0xD0);
        }
        return;
    }
    /* Against a wall: the same, with 0x81, 0x83 and 0x82. */
    switch (o->act[1]) {
    case 0x81:
    case 0x82:
    case 0x83:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x81);
        } else if (dist < 0.5f) {
            START_NEW_STEP(0x81);
        } else if (get_shorter_turn_direction(o->rot[1], heading) == 1) {
            START_OTHER_STEP(0x83);
        } else {
            START_OTHER_STEP(0x82);
        }
        return;
    }
    /* Step set 2: stand, turn on the spot, or walk forwards or backwards. */
    switch (o->act[1]) {
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x74);
        } else if (dist < 0.5f) {
            if (flAbs(o->pushTurn) < 128.0f) {
                START_OTHER_STEP(0x74);
            } else if (o->pushTurn >= 0) {
                START_OTHER_STEP(0x76);
            } else {
                START_OTHER_STEP(0x75);
            }
        } else {
            way = Geom_HeadingTo(o->pos, o->pushEnd);
            if (IS_BACKWARDS(o, way)) {
                START_NEW_STEP(0x7A);
            } else {
                START_NEW_STEP(0x77);
            }
        }
        return;
    }
    /* A shouldered pair: stand, or walk forwards when the place is within a quarter turn ahead, else backwards. */
    if (o->motionKind == 0x16) {
        if (o->pushTime == 0 || VER(0, dist < 0.5f)) {
            START_NEW_STEP(0x98);
        } else if ((u16)(Geom_HeadingTo(o->pos, o->pushEnd) - o->rot[1] + 0x4000) <= 0x8000) {
            START_NEW_STEP(0x9B);
        } else {
            START_NEW_STEP(0x9E);
        }
        return;
    }
    /* Step set 1: stand, turn, walk forwards or backwards, or run. */
    switch (o->act[1]) {
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x4A);
        } else if (dist < 0.5f) {
            if (flAbs(o->pushTurn) < 128.0f) {
                START_OTHER_STEP(0x4A);
            } else if (o->pushTurn >= 0) {
                START_OTHER_STEP(0x4C);
            } else {
                START_OTHER_STEP(0x4B);
            }
        } else if (dist < kOnePointTwo) {
            way = Geom_HeadingTo(o->pos, o->pushEnd);
            if (IS_BACKWARDS(o, way)) {
                START_NEW_STEP(0x53);
            } else {
                START_NEW_STEP(0x4D);
            }
        } else {
            START_NEW_STEP(0x50);
        }
        return;
    }
    /* The usual steps (set 0): stand, turn on the spot, walk, back away, or run. */
    if (o->pushTime == 0) {
        if (o->act[0] != 1 || o->act[1] != 0) {
            stand_again(o, 10.0f);
        }
    } else if (dist < 0.5f) {
        least = o->status & VER(0x80, 0x20) ? 0x40 : 0x100;
        if (flAbs(o->pushTurn) < least) {
            if (o->act[0] != 1 || o->act[1] != 0) {
                stand_again(o, 10.0f);
            }
        } else if (o->pushTurn >= 0) {
            START_OTHER_STEP(2);
        } else {
            START_OTHER_STEP(1);
        }
    } else if (dist < 3.5f) {
        way = Geom_HeadingTo(o->pos, o->pushEnd);
        if (IS_BACKWARDS(o, way) && !(o->status & VER(0x80, 0x20))) {
            START_NEW_STEP(9);
        } else {
            START_NEW_STEP(3);
        }
    } else {
        START_NEW_STEP(6);
    }
}
