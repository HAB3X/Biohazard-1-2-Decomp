/* GAME.BIN: table dispatchers and the phase bodies glued behind them */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*jtbl_006E4A10[])(Thing *);

/* Runs the handler for the actor's current substate. */
void func_006657A0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs the handler for the actor's current substate and sets its mode byte to 1. */
void func_006657C0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}
