#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

extern DrawObjFull D_00476DD0[8];
extern u8 D_0048BFF8[];
extern u8 D_0048BFFC[];
extern DrawObjFull D_00476DD0[];
void serialize_actor_state_message_candidate(DrawObjFull *p, s32 what);
void memcpy(void *dst, const void *src, s32 n);
void publish_changed_local_actor_action_payloads_once_per_service(void);

void publish_changed_local_actor_action_payloads_once_per_service(void) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];
    u8 *a;
    u8 *b;
    s32 i;

    if (p->active == 0) {
        return;
    }
    for (a = p->unkC84, b = D_0048BFF8, i = 0; i < 4; i++, a++, b++) {
        if (*a != *b) {
            if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                serialize_actor_state_message_candidate(p, 0xC);
                memcpy(D_0048BFF8, p->unkC84, 4);
            }
            break;
        }
    }
    if (p->unkB98 == 6) {
        for (b = D_0048BFFC, a = &p->unkC88[1], i = 0; i < 4; i++, a++, b++) {
            if (*a != *b) {
                if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                    serialize_actor_state_message_candidate(p, 0xF);
                    memcpy(D_0048BFFC, &p->unkC88[1], 4);
                }
                break;
            }
        }
    }
    FIELD(&D_0048BF60, u8, 0xA0) = 0;
}
