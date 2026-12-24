/* BOTH GAMES | game > enemies > zombie > zombie_route_slope_and_init.c */
/* A zombie's random route point, its pose on a slope, and File 2's start-up. */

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
/* Samples the floor height under two body bones of the zombie (preserving its own floor fields) and steps its two
   slope push angles toward the incline between those bones and its origin.
   File 1 only. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse) {
    Vec3 frontPos;
    Vec3 backPos;
    s16 frontAng[4];
    s16 backAng[4];
    ZombieSavedFloor saved;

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
    if (reverse == 0) {
        Geom_PitchAndHeadingTo(frontAng, &frontPos.x, t->pos);
        Geom_PitchAndHeadingTo(backAng, t->pos, &backPos.x);
    } else {
        Geom_PitchAndHeadingTo(frontAng, t->pos, &frontPos.x);
        Geom_PitchAndHeadingTo(backAng, &backPos.x, t->pos);
    }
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
