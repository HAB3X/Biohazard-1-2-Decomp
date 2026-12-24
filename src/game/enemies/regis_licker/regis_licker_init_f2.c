/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_init_f2.c */
/* The Regis Licker, File 2: setting it up.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "regis_licker.h"
#include "game_enemies_regis_licker_types.h"
#include "regis_licker_init_f2_decls.h"
#include "enums/scenario.h"

/* Action 0: sets a Regis Licker up.

   When the game runs it: on its first frame in the room.
   In: enemy, the Regis Licker. Out: nothing; it starts in one of three ways:
        no health, or the room's record says it is dead: lying dead (action 4, step 1)
        the room's record gives it a start delay in seconds: waiting that long (action 1, step 2)
        otherwise: standing (action 1, step 0)
   In the scenarios numbered from SCENARIO_SHOWDOWN_1 up to 0x17 its height is fixed: 300 when dead, 611 when alive.

   How the games differ: File 1's copy sets a height in one room only, and gives it a round shadow.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_InitF2(Thing *enemy) {
    RegisInitView *o = (RegisInitView *)enemy;
    u8 seconds;

    Mtx_SetAngles(o->angleX, o->angleY, o->angleZ, (Mat44 *)o->rot);
    o->visible = 1; /* drawn */
    o->castsShadow = VER(1, 0);   /* File 2 casts no blob shadow */
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    /* Its shadow, hit shapes and body sphere. */
    o->shadow = D_00249C10[0];
    o->unk1D8 = D_00249C14[0];
    o->unkC70 = *D_00249C18[0];
    o->unk1AC = o->unkC70;
    o->unk1BC = o->unk1AC;
    o->flagsC94 |= 0x40;
    o->flagsC94 |= 0x201;
    o->drawFlags = 0x20FFFF;
    o->unk194 = 0;
    o->unk551 = 4;
    o->lookBone = 0xE;
    o->unkCE8 = 0;
    o->unkCFC = 0;
    o->unkF6 = 0;
    memset(o->unkBE8, 0, 4);
    memset(&o->timerC, 0, 8);
    o->timerC = 0;
    /* How it starts (see the list above). */
    if (!(o->health > 0 && !(gEnemySetsDead[o->set * 0x60] & 1))) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 3;
        o->act[3] = 0;
        o->health = 0;
    } else {
        seconds = gEnemySetsStartDelay[o->set * 0x60];
        if (seconds > 0) {
            o->timerE = (s16)seconds * 60 / gFrameStep;
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkC36 = 1;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            RegisLicker_SetStepTimers((Thing *)o);
            o->unkC36 = 1;
        }
    }
    if (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario < 0x18) {
        if (o->health <= 0) {
            o->pos.y = 300.0f;
        } else {
            o->pos.y = 611;
        }
    }
    gEnemySetsStartDelay[o->set * 0x60] = 0; /* the start delay is used up */
    o->posBefore = o->pos;
    RegisLicker_StartFirstMotion((Thing *)o);
}
