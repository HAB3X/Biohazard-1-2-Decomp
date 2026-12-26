// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_tilt_to_ground_f2.c */
/* How File 2's characters lie on a slope. */

#include "common.h"
#include "char_tilt_to_ground_f2.h"

/* Tilts the body to the floor under it by three points, little by little. Lets it be when the floor is uneven or
   level. Returns 1 when it does not tilt.
   File 2 only. */
s32 Char_TiltToGround(TiltedBody *o) {
    u8 kind;
    Vec3 pa;
    Vec3 pb;
    Vec3 pc;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 up;
    Mat44 m;
    Mat44 m2;

    switch (o->type) {
    case 0:
    case 1:
        if ((o->status & 8) && !(o->actionFlags & 1)) {
            o->actionFlags |= 1;
            o->tiltStep = D_002492C0;
        }
        if (!(o->actionFlags & 1)) {
            return 1;
        }
        break;
    default:
        if (!(o->actionFlags & 1)) {
            return 1;
        }
        break;
    }
    o->tilt += o->tiltStep;
    if (o->tiltStep > 0.0f) {
        if (o->tilt > 1.0f) {
            o->tilt = 1.0f;
        }
    } else if (o->tilt < 0.0f) {
        o->tilt = 0.0f;
    }
    flvecRotY(&a.x, D_002492E0 * (f32)(s32)(u16)o->turn / 65536.0f);
    flvecRotY(&b.x, D_002492E0 * (f32)(s32)(u16)(o->turn - 0x71C) / 65536.0f);
    flvecRotY(&c.x, D_002492E0 * (f32)(s32)(u16)(o->turn + 0x71C) / 65536.0f);
    pa.x = a.x + o->pos[0];
    ((f32 *)&pa)[1] = ((f32 *)&a)[1] + o->pos[1];
    ((f32 *)&pa)[2] = ((f32 *)&a)[2] + o->pos[2];
    pb.x = b.x + o->pos[0];
    ((f32 *)&pb)[1] = ((f32 *)&b)[1] + o->pos[1];
    ((f32 *)&pb)[2] = ((f32 *)&b)[2] + o->pos[2];
    pc.x = c.x + o->pos[0];
    ((f32 *)&pc)[1] = ((f32 *)&c)[1] + o->pos[1];
    ((f32 *)&pc)[2] = ((f32 *)&c)[2] + o->pos[2];
    ((f32 *)&pa)[1] = Coll_GetFloorHeight(&pa.x, &kind, 0xFF);
    pb.y = Coll_GetFloorHeight(&pb.x, &kind, 0xFF);
    pc.y = Coll_GetFloorHeight(&pc.x, &kind, 0xFF);
    b.x = pb.x - pa.x;
    ((f32 *)&b)[1] = ((f32 *)&pb)[1] - ((f32 *)&pa)[1];
    ((f32 *)&b)[2] = ((f32 *)&pb)[2] - ((f32 *)&pa)[2];
    c.x = pc.x - pa.x;
    ((f32 *)&c)[1] = ((f32 *)&pc)[1] - ((f32 *)&pa)[1];
    ((f32 *)&c)[2] = ((f32 *)&pc)[2] - ((f32 *)&pa)[2];
    flvecOuterProduct(&n.x, &b.x, &c.x);
    if (!(flAbs(((f32 *)&pa)[1] - pc.y) <= 80.0f) || !(flAbs(((f32 *)&pa)[1] - pb.y) <= 80.0f)) {
        o->actionFlags &= ~1;
        o->tilt = 0.0f;
        return 0;
    }
    up = D_006DEC58;
    if (!(flvecInnerProduct(o->floorNormal, &up.x) <= Angle_Cos16(0x100))) {
        o->actionFlags &= ~1;
        o->tilt = 0.0f;
        return 0;
    }
    Mat_MakeBasisYAxisYZ((f32 *)&m, &n.x, o->axis);
    flmatCopy((f32 *)&m2, o->mtx);
    ((f32 *)&m)[14] = 0.0f;
    ((f32 *)&m)[13] = 0.0f;
    ((f32 *)&m)[12] = 0.0f;
    ((f32 *)&m2)[14] = 0.0f;
    ((f32 *)&m2)[13] = 0.0f;
    ((f32 *)&m2)[12] = 0.0f;
    flmatBlend(o->mtx, (f32 *)&m2, (f32 *)&m, 1.0f - o->tilt, o->tilt);
    return 0;
}
