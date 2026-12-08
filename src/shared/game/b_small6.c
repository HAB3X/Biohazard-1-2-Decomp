/* GAME.BIN: small functions of the actors (sixth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 pad0[0x1B4];
    f32 value;
    u8 pad1[VER(0xC68, 0xC84) - 0x1B8];
    f32 step;
    u8 pad2[VER(0xC78, 0xC94) - VER(0xC6C, 0xC88)];
    f32 limit;
    u8 pad3[4];
    s8 active;
    s8 count;
} RampView;

/* Counts down and steps a value toward its limit, switching it off when it gets there. */
void func_006BEDC0(Thing *t) {
    RampView *r = (RampView *)t;
    s8 v;

    if (r->active != 0) {
        v = r->count - 1;
        r->count = v;
        if (v <= 0) {
            r->count = 1;
            r->value = r->value + r->step;
            if (r->step > 0.0f) {
                if (r->value >= r->limit) {
                    r->active = 0;
                    r->value = r->limit;
                }
            } else if (r->value <= r->limit) {
                r->active = 0;
                r->value = r->limit;
            }
        }
    }
}
