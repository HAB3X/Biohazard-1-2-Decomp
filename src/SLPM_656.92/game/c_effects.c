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
void dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers(Obj250L *e);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player);
Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b);
void create_render_work_with_callback_and_owner_candidate(void *owner, void *update, s32 b, u8 list);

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

Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b) {
    Obj250L *e = func_00620280(NULL, 1, 0);

    if (e == NULL) {
        return NULL;
    }
    e->unk0 = 1;
    e->unk4 = b;
    e->unk30 = b;
    FIELD(e, u8, 0x1FE) = 1;
    e->target = target;
    e->update = dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers;
    e->draw = func_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

void create_render_work_with_callback_and_owner_candidate(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = func_00620280(NULL, list, 1);

    if (e != NULL) {
        e->unk0 = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = func_00341EB0;
        FIELD(e, void *, 0x28) = owner;
    }
}
