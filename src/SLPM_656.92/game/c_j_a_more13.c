#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"

extern u8 func_00341EB0[];
extern u8 D_00363950[];
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void follow_active_type_f_parent_matrix_and_emit_effect10_each_update(Obj250L *e);

void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o);

void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o) {
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(0x12)) != NULL) {
        p->unk0 = 1;
        p->unk2 = 6;
        p->unk1 = 0;
        p->unk30 = 0;
        p->id = 0x12;
        p->unk1F4 = D_00363950;
        p->kind = 0x1A;
        p->update = follow_active_type_f_parent_matrix_and_emit_effect10_each_update;
        p->unk4 = 0;
        p->draw = func_00341EB0;
        p->target = o;
        p->unk50 = *(Mat44 *)((u8 *)o + 0x50);
        p->mtx = &p->unk50;
        p->flags = 0x8193;
    }
}
