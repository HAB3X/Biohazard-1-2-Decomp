#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

extern u8 func_00341EB0[];
extern u8 D_0036397C[];
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap(Obj250L *e);

void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant);

void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant) {
    s32 i;
    Obj250L *e;

    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = func_00620280(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->unk0 = 1;
            e->unk4 = i;
            e->unk30 = i;
            FIELD(e, u8, 0x1FE) = variant;
            e->update = initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap;
            e->draw = func_00341EB0;
            e->unk1F4 = D_0036397C;
        }
    }
}

