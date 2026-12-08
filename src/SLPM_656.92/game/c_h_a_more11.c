#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"

extern u8 D_004747C0[][0x60];
extern u16 D_003065AC[];
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);

extern u16 D_0048AFB0[][6];

void actor_interaction_completion_dispatch(u8 *o);

/* Publishes interaction code 0x12 or 0x27 for the actor, depending on its door's state, unless the actor is in one
   of three special states. */
void actor_interaction_completion_dispatch(u8 *o) {
    if (o[0xAB9] != 0x2B && o[0xAB9] != 0x2C && o[0xAB9] != 0x2A) {
        if (D_004747C0[o[0xAD0]][1] != 0) {
            publish_actor_pending_interaction_code_candidate(o, 0x12);
        } else {
            u16 t = D_0048AFB0[D_003065AC[0]][0];

            if ((t & (1 << o[0xAD0])) == 0) {
                publish_actor_pending_interaction_code_candidate(o, 0x27);
            }
        }
    }
}

