/* GAME.BIN: table dispatchers and the phase bodies glued behind them */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*jtbl_006E4A10[])(Thing *);

void func_006657A0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

void func_006657C0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
}
