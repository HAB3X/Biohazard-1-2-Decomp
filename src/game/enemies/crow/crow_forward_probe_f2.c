/* FILE 2 ONLY | game > enemies > crow > crow_forward_probe_f2.c */
/* File 2 code that has no folder of its own yet: the crow's forward probe against the room.

   Games: File 2 only.
   Versions: Japanese. */
#include "object.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"

/* Looks for a wall in front of the flying crow: it tests a straight line of the given length (in game units) from the
   crow, pointing the way it faces (tilted by its nose-up or nose-down angle, and turned by an extra angle it is given),
   against the room's walls and floors. When the line hits one it returns 1, with the point it hit and the direction
   that surface faces (so the crow can swerve away); else 0.
   File 2's copy of probe_variant_e_forward, which File 1's flying steps use to swerve from walls. No C code calls this
   copy; File 2's flying steps that do are still machine code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Crow_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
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
    if (Grid_ShortenSegment(o->pos, end, point,
            forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
