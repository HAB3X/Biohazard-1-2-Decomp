/* GAME.BIN (File 2 only): a record clear, an actor state choice and the target-gated per-state dispatch. */

#include "common.h"
#include "thing.h"

extern void (*D_0074EC88[])(Thing *);

void *memset(void *dst, s32 c, u32 n);
u8 *func_006EFE00(u8 *a);

/* Clears 0x174 bytes of an object, marks it as in use and sets its id to -1. */
void func_006BDE30(u8 *p) {
    memset(p, 0, 0x174);
    p[4] = 1;
    *(s16 *)(p + 6) = -1;
}

/* Puts the actor in action 3 with substate 7 or 6, by a flag. */
void func_006F74C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Copies a byte into a record and into the record found for it; returns the record, or NULL when none is found. */
u8 *func_006ED5A0(u8 *a, u8 *b) {
    u8 *r;

    a[0x2A] = b[1];
    r = func_006EFE00(a);
    if (r == NULL) {
        return NULL;
    }
    r[0xC48] = b[1];
    return r;
}

/* Runs the handler for the actor's current substate when it has a target. */
void func_006F4D00(Thing *t) {
    if (t->target != NULL) {
        D_0074EC88[t->act[1]](t);
    }
}
