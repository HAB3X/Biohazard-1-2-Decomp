#include "common.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

extern u16 D_385494[][200];

u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k);

/* Returns the actor's override facing when it has one, otherwise a table angle relative to its current facing; 0
   for no actor. */
u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, 0xCB0) & 0x80) {
        return FIELD(o, u16, 0xBF4);
    }
    return D_385494[k & 3][o->unk6 * 4] + 0x7FFF + 1 - o->unk92;
}
