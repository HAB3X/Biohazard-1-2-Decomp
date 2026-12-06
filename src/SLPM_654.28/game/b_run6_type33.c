/* GAME.BIN (File 1 only): type 33 arm toggle */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[0x1C - 3];
    s16 timer;
    u8 pad1E[0x2A - 0x1E];
    u8 id;
    u8 pad2B[0x2F - 0x2B];
    u8 armed;
    s8 arg0;
    s8 arg1;
    s8 on;
    u8 pad33[0x60 - 0x33];
} SceneRec;

extern SceneRec D_0071A030[0x100];
extern Thing D_003FFCA0[0x32];

s32 script_op_set_armed_type33_toggle(u8 *args) {
    u8 id;
    Thing *t;
    s32 i;
    u8 on;
    SceneRec *r;

    id = args[0];
    on = args[4] & 1;
    r = D_0071A030;
    i = 0;
    do {
        if (r->id == id && r->type == 0x33 && r->armed != 0) {
            if (on != 0) {
                r->on = 1;
            } else {
                r->on = 0;
            }
        }
        i++;
        r++;
    } while (i < 0x100);
    t = D_003FFCA0;
    i = 0;
    do {
        if (t->active != 0 && FIELD(t, u8, 0xC2B) == id && t->kind == 0x33 && FIELD(t, u8, 0xBAC) != 0) {
            if (on != 0) {
                FIELD(t, s8, 0xBAF) = 1;
            } else {
                FIELD(t, s8, 0xBAF) = 0;
            }
        }
        i++;
        t++;
    } while (i < 0x32);
    return 0;
}
