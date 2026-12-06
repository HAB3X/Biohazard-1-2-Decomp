#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

void func_0055F9D0(DrawObjFull *o, s32 m, s32 x);
void lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x);

void lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x) {
    func_0055F9D0(o, FIELD(o, s32, 0x518), x);
}
