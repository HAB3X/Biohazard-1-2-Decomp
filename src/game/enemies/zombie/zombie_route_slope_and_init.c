/* BOTH GAMES | game > enemies > zombie > zombie_route_slope_and_init.c */
/* The zombie: lying along a slope.

   How the games differ: the one function here is File 1's.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "zombie_slope.h"
#include "zombie_route_slope_and_init_decls.h"



#ifdef VERSION_F1
/* Tilts a lying or crawling zombie to follow the slope of the floor.

   What the player sees: on stairs or a ramp, the zombie's front and back halves tip to lie on the slope.
   When the game runs it: every frame while a zombie gets up or staggers after a hit, from frame 100 of its motion
   (Zombie_StandUp, Zombie_ReactByHitSide, Zombie_RecoverFromHit).
   In: t, the zombie; reverse, not 0 when it lies the other way round (so the slopes are measured the other way).
   Out: nothing; its two tilt angles (pushA for the front half, pushB for the back) each move by up to 200 a call
   toward the slope's angle (angles: 0x10000 is a full turn, so 200 is about one degree).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse) {
    Vec3 frontPos;
    Vec3 backPos;
    s16 frontAng[4];
    s16 backAng[4];
    ZombieSavedFloor saved;

    /* Find the floor under one bone at the front and one at the back (a bone is one moving part of the model's
       skeleton: bones 9 and 20, or 7 and 14 for the zombie's second body type; which parts they are is not known
       yet), from 200 units above each. Finding a floor changes the zombie's own floor values, so they are kept and
       put back. */
    saved = *(ZombieSavedFloor *)&t->floorY;
    if (Zombie_HasAltBody(t)) {
        frontPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[7]->world[3];
        frontPos.y += 200.0f;
        Char_FindFloor(t, &frontPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &frontPos.x, 0xFF);
        }
        frontPos.y = t->floorY;
        backPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[14]->world[3];
        backPos.y += 200.0f;
        Char_FindFloor(t, &backPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &backPos.x, 0xFF);
        }
        backPos.y = t->floorY;
    } else {
        frontPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[9]->world[3];
        frontPos.y += 200.0f;
        Char_FindFloor(t, &frontPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &frontPos.x, 0xFF);
        }
        frontPos.y = t->floorY;
        backPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[20]->world[3];
        backPos.y += 200.0f;
        Char_FindFloor(t, &backPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &backPos.x, 0xFF);
        }
        backPos.y = t->floorY;
    }
    *(ZombieSavedFloor *)&t->floorY = saved;
    /* The slope from each of those points to the zombie's middle. */
    if (reverse == 0) {
        Geom_PitchAndHeadingTo(frontAng, &frontPos.x, t->pos);
        Geom_PitchAndHeadingTo(backAng, t->pos, &backPos.x);
    } else {
        Geom_PitchAndHeadingTo(frontAng, t->pos, &frontPos.x);
        Geom_PitchAndHeadingTo(backAng, &backPos.x, t->pos);
    }
    /* move each tilt 200 a frame toward its slope's pitch (frontAng[0], backAng[0]); 0 on flat floor */
    if (frontAng[0] < 0) {
        t->pushA.v -= 200;
        if (t->pushA.v < frontAng[0]) {
            t->pushA.v = frontAng[0];
        }
    } else if (frontAng[0] > 0) {
        t->pushA.v += 200;
        /* @bug: clamps pushA.v against backAng[0] instead of frontAng[0] when frontAng[0] is positive. */
        if (t->pushA.v > backAng[0]) {
            t->pushA.v = backAng[0];
        }
    } else {
        t->pushA.v = 0;
    }
    if (backAng[0] < 0) {
        t->pushB.v -= 200;
        if (t->pushB.v < backAng[0]) {
            t->pushB.v = backAng[0];
        }
    } else if (backAng[0] > 0) {
        t->pushB.v += 200;
        if (t->pushB.v > backAng[0]) {
            t->pushB.v = backAng[0];
        }
    } else {
        t->pushB.v = 0;
    }
}
#endif
