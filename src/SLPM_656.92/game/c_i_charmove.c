// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

void Char_SaveStart(DrawObjFull *o);
f32 func_00340100(s16 a);
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o);
f32 func_003400C0(s16 a);
u8 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Char_SaveStart(DrawObjFull *o);
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o);
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);

s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o) {
    u32 c;

    if (o->unkBA0 & 0x28) {
        return 0;
    }
    if (o->unkB98 == 1 && o->kind == D_0048BF7D[0] && ((c = o->ctrl.cur) & 0x10) && (c & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 0x1F;
        o->act[2] = 10;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
    s32 kind;
    f32 p[3];

    if (mask == 0) {
        mask = 0xFFFF003E;
    }
    p[0] = o->unk38[0] + dist * func_003400C0(o->unk92);
    p[2] = o->unk38[2] + dist * func_00340100(o->unk92);
    p[1] = 10.0f + o->unk38[1];
    o->unk540 = shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, p, o->unk528, o->unk534, mask, b, &kind);
    if (o->unk540) {
        return kind;
    }
    return 0;
}
