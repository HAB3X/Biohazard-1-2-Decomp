// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    f32 v[3];
} ThingVec;
void Char_FindFloor(Thing *t, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* A free thing, put first in the list (last with back). */
void update_surface_and_probe_signed_offset_state_candidate(Thing *t, s8 *s) {
    f32 p[3];
    f32 v[4];
    f32 w[3];
    u8 kind;

    Char_FindFloor(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = Coll_GetFloorHeight(t->pos, &kind, 1);
    }
    if (t->unkBA5 == 0) {
        t->pos[1] = t->unk170;
    }
    switch (s[1]) {
    case 0:
        v[2] = 18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    case 1:
        *(ThingVec *)p = *(ThingVec *)t->pos;
        break;
    case -1:
        v[2] = -18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    }
    if ((s[1] = classify_floor_basis_up_heading_relative_to_work_yaw_candidate(t, p)) != 0) {
        t->unk174 = 1;
    }
}
