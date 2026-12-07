#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

void func_340560(f32 *a, f32 *b, f32 *c);
f32 flvecCalcLength(f32 *v);

/* Everyone has seen the message to its end (offline: we have). */
s32 prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBBB) == 0) {
        if (FIELD(o, u8, 0xCE3) == 0) {
            if (FIELD(o, u8, 0xCDA) == 1) {
                switch (FIELD(o, u8, 0xCDB)) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    func_340560((f32 *)((u8 *)o + 0xCC8), (f32 *)((u8 *)o + 0xCBC), (f32 *)((u8 *)o + 0x38));
                    d = flvecCalcLength((f32 *)((s32)o + 0xCC8));
                    FIELD(o, s16, 0xCD8) = FIELD(o, s16, 0xCD6) - o->unk92;
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        FIELD(o, u8, 0xCE2) = 0;
                    } else {
                        FIELD(o, u8, 0xCE2) = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}
