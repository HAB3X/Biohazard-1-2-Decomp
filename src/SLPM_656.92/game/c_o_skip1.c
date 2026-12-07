#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

void func_005B0640(DrawObjFull *o, s32 b, f32 a);

void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o) {
    func_005B0640(o, 10, 1.0f);
}

s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
