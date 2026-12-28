// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > hit_leave_mark_behind_f2.c */
/* The mark that a hit leaves on the wall or the floor, in File 2. */

#include "common.h"
#include "hit_leave_mark_behind_f2.h"
#include "enums/floor_kind.h"

/* What trace_contact_surface finds. */
#define SURFACE_WALL 1
#define SURFACE_FLOOR 2

/* The effects that are left as marks. */
#define EFFECT_WALL_MARK 3
#define EFFECT_FLOOR_MARK 4

#define TRACE_LENGTH 300.0f

/* Leaves a mark on the wall behind the one who was hit, a little to one side at random; with no wall
   within 300 units along `dir`, on the floor within 300 units below that point. None is left when fewer than 16 effects
   are free, or over water.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_LeaveTracedMark(f32 *pos, f32 *dir) {
    u8 floorKind;
    s32 triKind;
    Vec3 hit;
    Vec3 step;
    Vec3 normal;
    Vec3 start;
    Vec3 end;
    Vec3 jitter;
    Mat44 basis;
    Obj250L *e;
    s32 id;
    s32 kind;
    f32 s;
    f32 c;

    if (D_0023BDC0 < 16) {
        return;
    }
    start = *(Vec3 *)pos;
    end = *(Vec3 *)dir;
    step.x = TRACE_LENGTH * end.x;
    step.y = TRACE_LENGTH * end.y;
    step.z = TRACE_LENGTH * end.z;
    end.x = step.x + start.x;
    end.y = step.y + start.y;
    end.z = step.z + start.z;
    kind = trace_contact_surface(&start.x, &end.x, &hit.x, &basis);
    if (kind == 0) {
        /* match: the three parts go in through a cast; as members, 29 instructions differ. */
        ((f32 *)&step)[0] = 0.0f;
        ((f32 *)&step)[1] = -1.0f;
        ((f32 *)&step)[2] = 0.0f;
        normal.x = TRACE_LENGTH * step.x;
        normal.y = TRACE_LENGTH * step.y;
        normal.z = TRACE_LENGTH * step.z;
        start.x = normal.x + end.x;
        start.y = normal.y + end.y;
        start.z = normal.z + end.z;
        if (Grid_FirstTriangleHit(&end, &start, &hit, &normal, 0, 0, &triKind)) {
            flmatInit(&basis);
            Coll_PutOnFloor(&step.x, (f32 *)&basis, 0xFF);
            flmatSetTrans(&basis, 0.0f, 0.0f, 0.0f);
            kind = SURFACE_FLOOR;
        } else {
            return;
        }
    }
    if (kind == SURFACE_WALL) {
        id = EFFECT_WALL_MARK;
    } else {
        end = hit;
        id = EFFECT_FLOOR_MARK;
        /* match: a cast here too; as end.y, 2 differ. */
        ((f32 *)&end)[1] += 100.0f;
        Coll_GetFloorHeight(&end.x, &floorKind, FLOOR_KIND_WATER);
        if (floorKind == FLOOR_KIND_WATER) {
            return;
        }
    }
    if ((e = Effect_AllocForId(id)) == NULL) {
        return;
    }
    e->active = 1;
    e->kind = 8;
    e->unk4 = kind;
    e->update = tick_surface_mark;
    e->draw = Actor_DrawByKind;
    e->id = id;
    e->unk23A = Effect_FindModelIndex(id);
    e->unk30 = 0;
    e->unk1F4 = D_00363950;
    s = Angle_Sin16(random_number(1));
    c = Angle_Cos16(random_number(1));
    if (kind == SURFACE_FLOOR) {
        flmatInit(&basis);
        flmatRotY33(&basis, flConvertStoR(get_yaw_between_points(&hit.x, pos)));
        hit.x += 50.0f * c;
        hit.z += 50.0f * s;
    } else {
        e->unk_94 = random_number(1);
        jitter.x = 10.0f * c;
        jitter.y = 0.0f;
        jitter.z = 1.0f;
        flvecApplyMat33_2(&jitter, &basis);
        hit.x -= jitter.x;
        hit.y += 10.0f * s;
        hit.z += jitter.z;
    }
    flmatCopy(&e->mtxCopy, &basis);
    flmatSetTrans(&e->mtxCopy, hit.x, hit.y, hit.z);
    e->mtx = &e->mtxCopy;
    e->flags = 0x18193;
}
