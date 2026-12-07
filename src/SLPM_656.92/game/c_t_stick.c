// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_0048C01D[];
extern u8 D_003AEF54[];
extern f32 D_00306344[3];
extern u16 D_006DEC10[5][2];
extern u16 D_006DEBF0[5][2];
s32 func_00346C50(const f32 *a, const f32 *b);
void *memset(void *p, s32 c, u32 n);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);

/* File 2's copy of Player_SetStickButtons (src/shared/game/charmove.c has both games in one function). Its File 2 branch
   reads the computer-partner flag through unkB9C, a different byte from the one File 2 reads (isNpc, 0xBB4), so the
   shared function stays out of File 2. File 2's stick-out status is bit 0x800000 and its free turn on a held back
   button is bit 0x20; the nearest-target search is File 2's own (func_006328D0); the function also waits out a floor of
   kind 3, keeps the stick's heading (unkBCE) turning with it across a camera cut, and leaves it in action 2, 0x32. */
void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
    if (o->unkBD0 || D_0048C01D[0]) {
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor_candidate(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
        o->unkFAA = 0;
        o->unkFA8 = 0;
        o->unkBA0 &= ~0x800000;
        if (o->unk174 != 3 && (o->unkBA0 & 0x20) && (o->ctrl.cur & 2)) {
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->unkBA0 |= 0x800000;
    switch (o->unk54F) {
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->unkB98 == 1 && o->unk54F == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !o->isNpc) {
        if (o->unkFAA) {
            o->unkBCE += (s16)((o->ctrl.rangle & 0xFFF0) - (o->unkFA8 & 0xFFF0));
        }
        o->unkFAA = 1;
        o->unkFA8 = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->unk92;
    if (!(o->unkFAA && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->unkBCE = a;
    }
    for (i = 0; i < 5; i++) {
        if (o->unk54F == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->unkFAA) {
        if ((u16)(o->unkFA8 - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->unk54F == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (o->isNpc) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if ((o->unkBA0 & 0x20) && o->unk174 != 3) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->unkFAA) {
            hold = 1;
        }
        r = (s32)func_006328D0(o, 0, -0x8000, 0, o->unk54F == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->unk54F == 2 && o->unkFAA && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}
