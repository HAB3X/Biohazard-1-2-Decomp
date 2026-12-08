#include "common.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
typedef struct {
    u8 pad0[0xFD3];
    u8 unkFD3;
    u8 unkFD4;
    u8 pad1[0xFEB - 0xFD5];
    u8 unkFEB;
    u8 unkFEC;
    u8 unkFED;
    u8 unkFEE;
    u8 unkFEF;
} RouteView;

void func_006A45B0(Thing *t);
void func_006A4B00(Thing *t);
void func_00703650(Thing *t);

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it. */
void func_006A45B0(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFEF = 0;
    v->unkFEE = 0;
    v->unkFED = 0;
    v->unkFEC = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFD4 = 0;
    v->unkFD3 = 0;
    v->unkFEB = 1;
    if (!(FIELD(t, s32, 0xBB8) & 0x8000000)) {
        if (v->unkFD3 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFD4 = 0;
        }
        v->unkFD3 = 0;
        t->visible = 1;
    }
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it. */
void func_006A4B00(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFEF = 0;
    v->unkFEE = 0;
    v->unkFED = 0;
    v->unkFEC = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFD4 = 0;
    v->unkFD3 = 0;
    v->unkFEB = 1;
    if (!(FIELD(t, s32, 0xBB8) & 0x8000000)) {
        if (v->unkFD3 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFD4 = 0;
        }
        v->unkFD3 = 0;
        t->visible = 1;
    }
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it. */
void func_00703650(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFEF = 0;
    v->unkFEE = 0;
    v->unkFED = 0;
    v->unkFEC = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFD4 = 0;
    v->unkFD3 = 0;
    v->unkFEB = 1;
    if (!(FIELD(t, s32, 0xBB8) & 0x8000000)) {
        if (v->unkFD3 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFD4 = 0;
        }
        v->unkFD3 = 0;
        t->visible = 1;
    }
}
