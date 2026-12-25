/* FILE 1 ONLY | game > not sorted yet > variant_e_motion_chain_f1.c */
/* File 1's crow helpers: a chain of three motions before it lies down, its move and turn after a frame's pushes, and a
   look ahead for walls while it flies.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "enemy_ai.h"
#include "gamedecl.h"
#include "game_not_sorted_yet_f1_decls.h"
void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);

/* A crow plays three motions one after another (motions 0x11, 0x14 and 0x17 of its model; what each looks like is not
   known yet), each starting when the last one ends, then lies down (action 4, Crow_Down). It is row 6 of the crow's
   list of steps jtbl_006D8000, run every frame while the crow is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void tick_variant_e_stand_sequence(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Crow_SetMotion(o, 0x11, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            Crow_SetMotion(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            Crow_SetMotion(o, 0x17, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Crow_StartAction(o, 4, 0);
        }
        break;
    }
}

/* Every frame for a crow (Crow_Update calls it), after the frame's pushes: works out its turn grid (its matrix: the
   grid of numbers that holds its place and turn) from its three angles, the plain way while it attacks (action 2), else
   with Actor_BuildRotationFromTurns. It then moves the crow by its push along its own facing (turned by that grid) plus
   its push in the room, clears both pushes, and writes the new place into the grid. This is File 1's copy; File 2 has
   its own in enter_steps_and_enemy_frames_f2.c, which Enemy_RunFrameSavingPlace calls.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void apply_variant_e_deltas(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->unk90, o->rot[1], o->unk94, m);
    } else {
        Actor_BuildRotationFromTurns(o->unk90, o->rot[1], o->unk94, m);
    }
    flvecApplyMat33(moved, o->pushLocal, m->m[0]);
    o->pos[0] += moved[0] + o->pushWorld[0];
    o->pos[1] += moved[1] + o->pushWorld[1];
    o->pos[2] += moved[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    m->m[3][0] = o->pos[0];
    m->m[3][1] = o->pos[1];
    m->m[3][2] = o->pos[2];
}

/* A crow's look ahead while it flies: checks a straight line of length game units from the crow, along its upward tilt
   and its heading plus yawOffset (0x10000 is a full turn), against the room's walls and floors (the 0x20FFFF mark picks
   which kinds of surface count). When the line hits something, it answers 1 and writes the way the surface faces into
   normal and the place it was hit into hit; else 0. The crow's flying steps call it so it turns before it hits a wall
   (Crow_RoamFlyStep, Crow_ChaseFlyStep, Crow_DivePeckStep, Crow_DiveLatchStep).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->rot[1] + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    Mtx_RotAngles((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    Vec3_Add(end, end, o->pos);
    if (
        Grid_ShortenSegment(o->pos, end, point,
                                                                                               forward, 0x20FFFF, 0,
                                                                                               &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
