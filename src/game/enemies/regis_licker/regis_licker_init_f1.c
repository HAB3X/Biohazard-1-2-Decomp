/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_init_f1.c */
/* The Regis Licker (enemy type 20), File 1: setting it up.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "regis_licker.h"
#include "game_enemies_regis_licker_types.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "game_enemies_regis_licker_decls.h"



void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void RegisLicker_StartFirstMotion(void *o);

/* Action 0: sets a Regis Licker up.

   When the game runs it: on its first frame in the room.
   In: o, the Regis Licker. Out: nothing; it starts in one of three ways:
        no health, or the room's record says it is dead: lying dead (action 4, step 1)
        the room's record gives it a start delay in seconds: waiting that long (action 1, step 2)
        otherwise: idle (action 1, step 0)
   In room 0x23 of scenario 2 its height is fixed: 300 when dead, 611 when alive.

   How the games differ: File 2's copy is RegisLicker_InitF2.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_Init(RegisInitView *o) {
    u8 seconds;

    Mtx_SetAngles(o->angleX, o->angleY, o->angleZ, (Mat44 *)o->rot);
    o->visible = 1; /* drawn */
    o->castsShadow = 1;
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    /* Its shadow, hit shapes and body sphere. */
    o->shadow = D_0023AC20[0];
    o->unk1D8 = D_0023AC24[0];
    o->unkC70 = *D_0023AC28[0];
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
    if (!(o->health > 0 && !(gEnemySets[o->set].dead & 1))) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 3;
        o->act[3] = 0;
        o->health = 0;
    } else {
        seconds = gEnemySets[o->set].startDelay;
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
    if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23) {
        if (o->health <= 0) {
            o->pos.y = 300.0f;
        } else {
            o->pos.y = 611;
        }
    }
    gEnemySets[o->set].startDelay = 0; /* the start delay is used up */
    o->posBefore = o->pos;
    RegisLicker_StartFirstMotion(o);
}
