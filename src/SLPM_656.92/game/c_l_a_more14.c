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

static void func_005B9B60(Thing *t);
static void variant_e_transition_field_reads_without_state_mutation_candidate_006979A0(Thing *t);
static void func_006F70A0(Thing *t);

static void func_005B9B60(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

static void variant_e_transition_field_reads_without_state_mutation_candidate_006979A0(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

static void func_006F70A0(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}
