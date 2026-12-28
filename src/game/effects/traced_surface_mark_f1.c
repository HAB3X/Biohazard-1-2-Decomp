// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > effects > traced_surface_mark_f1.c */
/* The mark File 1 leaves on the wall or floor behind someone who was hit. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "enums/floor_kind.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "traced_surface_mark_f1_decls.h"


/* Leaves a mark on what is behind someone who was hit. From the hit it looks 300 units on along the blow for a wall
   (effect 3); with none there it looks 300 units down from that point for the floor (effect 4). Water takes no mark. A
   mark on the floor faces away from the hit, up to 50 units off the spot; one on a wall is turned at random, up to 10
   units off. In: pos, where the hit landed; dir, the way the blow went (one unit long).
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_LeaveTracedMark(f32 *pos, f32 *dir) {
    u8 floorKind;
    s32 triKind;
    Vec3 hit;
    Vec3 step;
    Vec3 drop;  /* the way down; the trace then puts the floor's slope here, which nothing reads */
    Vec3 from;
    Vec3 to;
    Vec3 jitter;
    Mat44 basis;
    s32 surface;
    Obj250L *e;
    s32 id;
    f32 s;
    f32 c;

    from = *(Vec3 *)pos;
    to = *(Vec3 *)dir;
    step.x = MARK_REACH * to.x;
    step.y = MARK_REACH * to.y;
    step.z = MARK_REACH * to.z;
    to.x = step.x + from.x;
    to.y = step.y + from.y;
    to.z = step.z + from.z;
    surface = trace_contact_surface(&from.x, &to.x, &hit.x, &basis);
    if (surface == MARK_ON_NOTHING) {
        /* No wall: look straight down from the end of the first look. */
        /* match: these three and to's height below are written as array elements; as plain members (step.x) the
           compiler reads them back in another order and 31 instructions differ. */
        ((f32 *)&step)[0] = 0.0f;
        ((f32 *)&step)[1] = -1.0f;
        ((f32 *)&step)[2] = 0.0f;
        drop.x = MARK_REACH * step.x;
        drop.y = MARK_REACH * step.y;
        drop.z = MARK_REACH * step.z;
        from.x = drop.x + to.x;
        from.y = drop.y + to.y;
        from.z = drop.z + to.z;
        if (Grid_FirstTriangleHit(&to.x, &from.x, &hit.x, &drop.x, 0, 0, &triKind) != 0) {
            flmatInit(&basis);
            Coll_PutOnFloor(&step.x, &basis, 0xFF);
            flmatSetTrans(&basis, 0.0f, 0.0f, 0.0f);
            surface = MARK_ON_FLOOR;
        } else {
            return;
        }
    }
    if (surface == MARK_ON_WALL) {
        id = 3;
    } else {
        to = hit;
        id = 4;
        ((f32 *)&to)[1] += 100.0f;
        Coll_GetFloorHeight(&to.x, &floorKind, FLOOR_KIND_WATER);
        if (floorKind == FLOOR_KIND_WATER) {
            return;
        }
    }
    if ((e = Effect_AllocForId(id)) == NULL) {
        return;
    }
    e->active = 1;
    e->kind = 8;
    e->unk4 = surface;
    e->update = tick_surface_mark;
    e->draw = Actor_DrawByKind;
    e->id = id;
    e->unk23A = Effect_FindModelIndex(id);
    e->unk30 = 0;
    e->unk1F4 = D_00363950;
    s = Angle_Sin16(random_number(1));
    c = Angle_Cos16(random_number(1));
    if (surface == MARK_ON_FLOOR) {
        flmatInit(&basis);
        flmatRotY33(&basis, flConvertStoR(func_00340140(&hit.x, pos)));
        hit.x += 50.0f * c;
        hit.z += 50.0f * s;
    } else {
        e->rot[2] = random_number(1);
        jitter.y = 0.0f;
        jitter.x = 10.0f * c;
        jitter.z = 1.0f;
        flvecApplyMat33_2(&jitter, &basis);
        hit.x -= jitter.x;
        hit.y += 10.0f * s;
        hit.z += jitter.z;
    }
    flmatCopy(e->mtxCopy.m[0], &basis);
    flmatSetTrans(&e->mtxCopy, hit.x, hit.y, hit.z);
    e->mtx = &e->mtxCopy;
    e->flags = 0x18193;
}
