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
extern s8 D_0048BF88[];
u32 append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(s8 who, u8 *items, s32 n);
void *memset(void *p, s32 c, u32 n);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 a);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 step);
void Char_SaveStart(DrawObjFull *o);

void Char_CheckDeath(DrawObjFull *o) {
    s32 f;

    if (D_0048BF88[0] == 0 && D_0023BB98 != 1 && o->unk544 == 0) {
        switch (o->act[0]) {
        case 1:
        case 2:
            f = o->unkBA0;
            if (!(f & 0x1E8)) {
                if (o->type == 1) {
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                } else if (o->unkBA4 & 0x100) {
                    select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(o, 0);
                }
            } else if (f & 0x20) {
                if (o->unkC5E != 0) {
                    o->unkC5E--;
                }
                if (o->unkC5E == 0 && (o->unkBA4 & 0x100)) {
                    o->unkBA0 |= 0x140;
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else if (!(f & 0x8)) {
                o->unkBA0 = f | 0x140;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 3;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
}
