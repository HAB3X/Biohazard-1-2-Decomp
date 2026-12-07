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
void *memset(void *p, s32 c, u32 n);
void consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement(DrawObjFull *o);
void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o);
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o);
void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o);

void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o) {
    u8 i;

    switch (*(s8 *)((s32)o + 0xB50)) {
    case 0:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        FIELD(o, s32, 0x4E4) = 0;
        FIELD(o, s32, 0x4E8) = 0;
        FIELD(o, s32, 0x4EC) = 0;
        for (i = 0; i < 12; i++) {
            memset((u8 *)o + (i << 5) + 0x1E4, 0, 0x20);
        }
        break;
    case 1:
        o->visible = 1;
        FIELD(o, s8, 0xB50)++;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    case 2:
        consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement(o);
        service_scripted_motion_callback_only_for_secondary23(o);
        break;
    }
    if (o->unkBA4 & 2) {
        o->unk54A |= 0x40;
    }
}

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
