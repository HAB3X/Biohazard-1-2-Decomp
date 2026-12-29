// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_tilt_f2.c */
/* The giant caterpillar (enemy type 33), File 2: how its long body tilts and bends where the floor goes up or down. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "caterpillar_tilt_f2.h"

/* Finds the floor's height under a point "distance" ahead of the caterpillar (behind it when below 0), from 100 above
   its feet. "kind" gets the floor's kind; a kind other than 1 is looked for again on every floor layer (0xFF). */
#define FIND_FLOOR_AT(point, distance, kind)                                  \
    offset.x = 0.0f;                                                          \
    offset.y = 0.0f;                                                          \
    offset.z = distance;                                                      \
    Actor_RotateVector(t, (f32 *)&offset, (f32 *)&gCaterpillarTurnedPoint);                \
    point.x = t->pos[0] + gCaterpillarTurnedPoint.x;                                       \
    point.y = 100.0f + t->pos[1];                                             \
    point.z = t->pos[2] + gCaterpillarTurnedPoint.z;                                       \
    Char_FindFloor((Actor *)t, (f32 *)&point, 1);                       \
    kind = t->floorKind;                                                      \
    if (kind != 1) {                                                          \
        Char_FindFloor((Actor *)t, (f32 *)&point, 0xFF);                \
    }                                                                         \
    point.y = t->floorY

/* BEND_UP moves a bend toward "end" over "frames" frames and stops it there; BEND_BACK brings it back to 0 the same
   way. */
#define BEND_UP(bend, end, frames)                                            \
    if (bend < end) {                                                         \
        bend += (s16)(end / (frames / gFrameStep));                           \
    }                                                                         \
    if (bend > end) {                                                         \
        bend = end;                                                           \
    }
#define BEND_BACK(bend, from, frames)                                         \
    if (bend > 0) {                                                           \
        bend -= (s16)(from / (frames / gFrameStep));                          \
    }                                                                         \
    if (bend < 0) {                                                           \
        bend = 0;                                                             \
    }

/* Tilts the caterpillar to the floor under it: what the player sees is its long body lying along a slope, and its
   front bending while it rears up (animations 0x12D, 0x12E and 0x131).

   When the game runs it: every frame, from Caterpillar_UpdateF2, except in rooms 25 and 27.
   In: t, the caterpillar; back, not 0 when it moves backward; most, the most its tilt may change in a frame; behind,
   how far behind to look at the floor; ahead, used in place of "behind" when it moves backward (how far to look ahead
   comes from a small table). Out: nothing. Its floor height is put back at the end without its fraction; in the two
   motions where it lies flat it keeps the height the first search found.

   Steps: find the floor here; in two of its motions (two entries of its motion table, D_0073C59C and D_0073C5A2) it
   lies flat. Else find the floor ahead
   and behind and decide the slope (1 up, -1 down, 0 flat; turned round when moving backward). Work out the pitch to
   the floor ahead and turn toward it, a little faster each frame up to "most". Then bend the front by the animation
   playing.

   @bug: on a slope down the front bend should go to -0x400 (about -5.6 degrees) over 30 frames, but it is compared
   with and divided from 0xFC00, the same number written with no minus sign (so read as a large positive one); it is
   set to -0x400 at once. */
void Caterpillar_TiltToFloor(Thing *t, s32 back, s16 most, f32 ahead, f32 behind) {
    BendState *s = (BendState *)t;
    Vec3 near;
    s16 ang[3];
    Vec3 offset;
    f32 reach;
    f32 step;
    s16 floor;
    u8 kindHere;
    u8 kindNear;
    u8 kindFar;

    /* Keep the floor height to put back at the end; moving backward, look "ahead" that far behind. */
    floor = (s32)t->floorY;
    reach = behind;
    if (back != 0) {
        reach = ahead;
    }
    /* The floor under it; in two motions it lies flat. */
    D_00766768 = *(Vec3 *)t->pos;
    D_00766768.y += 100.0f;
    Char_FindFloor((Actor *)t, (f32 *)&D_00766768, 1);
    kindHere = t->floorKind;
    if (t->motionTracks[0].motion == D_0073C59C[0] || t->motionTracks[0].motion == D_0073C5A2[0]) {
        s->pitch = 0;
        s->bendA = 0;
        s->bendB = 0;
        s->slope = 0;
        return;
    }
    /* How far ahead to look, from a small table in the game's data (D_0073C938 to D_0073C940; every entry is 100 game
       units). */
    switch (s->slope) {
    case -1:
        if (kindHere == 1) {
            ahead = D_0073C938[0];
        } else {
            ahead = D_0073C93C[0];
        }
        break;
    default:
        ahead = D_0073C940[0];
        break;
    }
    /* The floor ahead and behind; which way the slope goes. */
    FIND_FLOOR_AT(D_00766788, ahead, kindNear);
    FIND_FLOOR_AT(D_00766778, reach, kindFar);
    if (kindNear != 1 && kindFar != 1 && kindHere != 1) {
        s->slope = 0;
    } else {
        if (D_00766788.y < D_00766778.y) {
            s->slope = -1;
        } else {
            s->slope = 1;
        }
        if (back != 0) {
            if (s->slope == -1) {
                s->slope = 1;
            } else {
                s->slope = -1;
            }
        }
    }
    /* The pitch to the floor ahead, when that floor is of kind 1 or 5 or more away in height. */
    step = D_00766788.y - D_00766768.y;
    if (step < 0.0f) {
        step *= -1.0f;
    }
    ang[0] = 0;
    if (s->slope == -1) {
        D_00766768 = *(Vec3 *)t->pos;
        near = D_00766788;
        if (kindNear == 1 || kindHere == 1 || step >= 5.0f) {
            Geom_PitchAndHeadingTo(ang, (f32 *)&near, (f32 *)&D_00766768);
        }
    } else {
        D_00766768 = *(Vec3 *)t->pos;
        near = D_00766788;
        if (kindNear == 1 || kindHere == 1 || step >= 5.0f) {
            Geom_PitchAndHeadingTo(ang, (f32 *)&near, (f32 *)&D_00766768);
        }
    }
    /* Turn the pitch toward it, the step growing by most/15 each frame up to most. */
    s->turnStep += (s16)(most / 15);
    if (s->turnStep > most) {
        s->turnStep = most;
    }
    if (ang[0] < 0) {
        s->pitch -= s->turnStep;
        if (s->pitch < ang[0]) {
            s->pitch = ang[0];
        }
    } else if (ang[0] > 0) {
        s->pitch += s->turnStep;
        if (s->pitch > ang[0]) {
            s->pitch = ang[0];
        }
    } else {
        s->pitch = 0;
    }
    /* Bend the front by the animation: 0x131 bends it from frame 130, 0x12D holds it bent, 0x12E brings it back from
       frame 46; any other keeps it straight. Up a slope the two bends go to 0x1000 and 0x2000 (about 22 and 45
       degrees; 0x10000 is a full turn); down, to -0x400 and 0x3000 (about -5.6 and 67 degrees). */
    s->unkD56 = 0;
    switch (t->motionTracks[0].motion) {
    case 0x131:
        switch (s->slope) {
        case 1:
            if (*(f32 *)t->motionTracks >= 130.0f) {
                BEND_UP(s->bendA, 0x1000, 30);
                BEND_UP(s->bendB, 0x2000, 30);
            }
            break;
        case -1:
            if (*(f32 *)t->motionTracks >= 130.0f) {
                if (s->bendA > 0xFC00) {
                    s->bendA -= (s16)(0xFC00 / (30 / gFrameStep));
                }
                if (s->bendA < 0xFC00) {
                    s->bendA = -0x400;
                }
                BEND_UP(s->bendB, 0x3000, 30);
            }
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    case 0x12D:
        switch (s->slope) {
        case 1:
            s->bendA = 0x1000;
            s->bendB = 0x2000;
            break;
        case -1:
            s->bendA = -0x400;
            s->bendB = 0x3000;
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    case 0x12E:
        switch (s->slope) {
        case 1:
            if (*(f32 *)t->motionTracks >= 46.0f) {
                BEND_BACK(s->bendA, 0x1000, 80);
                BEND_BACK(s->bendB, 0x2000, 80);
            }
            break;
        case -1:
            if (*(f32 *)t->motionTracks >= 46.0f) {
                if (s->bendA < 0) {
                    s->bendA += (s16)(0xFC00 / (80 / gFrameStep));
                }
                if (s->bendA > 0) {
                    s->bendA = 0;
                }
                BEND_BACK(s->bendB, 0x3000, 80);
            }
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    default:
        s->bendA = 0;
        s->bendB = 0;
        break;
    }
    t->floorY = floor;
}
