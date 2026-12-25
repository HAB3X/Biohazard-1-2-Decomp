// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > type 58 > type_58_run_actions_f2.c */
/* File 2's enemy type 58 (a thing that can be broken): running the actions of being broken, by its variant. */

#include "common.h"
#include "type_58_run_actions_f2.h"

/* Breaks: runs the function of its variant, and cannot be hit any more.
   File 2 only. */
void Enemy58_RunBreakAction(Thing *t) {
    ((ActorF2 *)t)->noHitTimer = 0xFF;
    jtbl_0073F1B0[((ActorF2 *)t)->unk4](t);
}

/* Is broken: runs the function of its variant, and cannot be hit.
   File 2 only. */
void Enemy58_RunBrokenAction(Thing *t) {
    ((ActorF2 *)t)->noHitTimer = 0xFF;
    jtbl_0073F1D0[((ActorF2 *)t)->unk4](t);
}

/* Once: hides it and takes its health.
   File 2 only. */
void Enemy58_HideOnceBroken(ActorF2 *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        break;
    }
}
