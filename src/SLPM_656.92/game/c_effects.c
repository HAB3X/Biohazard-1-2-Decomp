// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

void func_00341EB0(DrawObjFull *obj);
void periodically_emit_effect7_at_owner_floor_when_status_and_room_admit(Obj250L *p);

Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player);

void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player) {
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(7)) != NULL) {
        select_render_work_resource_variant_candidate(p, 7, -1);
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = periodically_emit_effect7_at_owner_floor_when_status_and_room_admit;
        p->draw = func_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->unkC = (s16)func_001ADEF0(1) & 0xF;
    }
}

