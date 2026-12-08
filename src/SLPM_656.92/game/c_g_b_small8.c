#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
extern s16 D_24B270;
extern s16 D_24B2A4;
extern u8 D_00476DD0[];
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);

s8 func_006D4F90(Thing *t);
s8 func_006DE4B0(Thing *t);

/* Checks the four players in turn for one the actor may act on from behind; returns its index or -1. */
s8 func_006D4F90(Thing *t) {
    u8 *p = D_00476DD0;

    t->rot[1] ^= -0x8000;
    for (D_24B270 = 0; D_24B270 < 4; D_24B270++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return D_24B270;
        }
        p += 0x1100;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Checks the four players in turn for one the actor may act on from behind; returns its index or -1. */
s8 func_006DE4B0(Thing *t) {
    u8 *p = D_00476DD0;

    t->rot[1] ^= -0x8000;
    for (D_24B2A4 = 0; D_24B2A4 < 4; D_24B2A4++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0xD, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return D_24B2A4;
        }
        p += 0x1100;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}
