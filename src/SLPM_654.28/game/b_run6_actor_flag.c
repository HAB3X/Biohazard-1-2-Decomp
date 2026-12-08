/* GAME.BIN (File 1 only): set flag on actor pair match */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_00476DD0[];
extern u32 D_0023BE14;

u8 *Char_Get(s32 kind, s32 id);
s32 get_actor_primary_or_fallback_related_identity_byte(void *t);
void EvFlag_PutAsOurs(s32 id, s32 on);

/* Script command: sets an event flag when a character matching the two given bytes is found; returns 0. */
s32 script_op_set_flag_on_actor_pair_match(s32 *args) {
    s32 flag;
    u8 a;
    u8 b;
    u32 i;
    u8 *c;

    flag = args[2];
    a = args[0];
    b = args[1];
    for (i = 0; i < D_0023BE14; i++) {
        c = Char_Get(2, get_actor_primary_or_fallback_related_identity_byte(D_00476DD0 + i * 0x10E0));
        if (c != NULL && c[3] == a && c[4] == b) {
            EvFlag_PutAsOurs(flag, 1);
            break;
        }
    }
    return 0;
}
