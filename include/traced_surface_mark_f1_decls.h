/* FILE 1 ONLY | include > traced_surface_mark_f1_decls.h */
#ifndef TRACED_SURFACE_MARK_F1_DECLS_H
#define TRACED_SURFACE_MARK_F1_DECLS_H

#include "common.h"
#include "thing.h"

#define MARK_REACH 300.0f       /* how far it looks for a wall, then for the floor */

/* What the look along the blow found (trace_contact_surface), and what the mark is on (Obj250L.unk4). */
enum MarkSurface {
    MARK_ON_NOTHING = 0,
    MARK_ON_WALL = 1,
    MARK_ON_FLOOR = 2
};

void tick_surface_mark(Obj250L *e);
extern u8 Actor_DrawByKind[];
extern u8 gEffectData[];
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, Mat44 *basis);
s32 Grid_FirstTriangleHit(f32 *start, f32 *end, f32 *hit, f32 *normal, s32 a, s32 b, s32 *triKind);
void Coll_PutOnFloor(f32 *normal, Mat44 *m, s32 mask);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *Effect_AllocForId(s16 id);
s16 Effect_FindModelIndex(s32 id);
f32 Angle_Sin16(s16 a);
u16 random_number(s32 n);
f32 Angle_Cos16(s16 a);
f32 flConvertStoR(u16 a);
s32 func_00340140(f32 *a, f32 *b); /* SUBMAIN.BIN's get_yaw_between_points; game code calls it by address */
#endif
