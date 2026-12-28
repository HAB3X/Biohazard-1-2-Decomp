/* FILE 1 ONLY | game > enemies > licker > licker_init_f1.c */
/* How File 1 sets up a licker. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "licker_init_f1_decls.h"


/* Action 0 of the Licker: initializes its ceiling height, surface alignment, timers, and starting action.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_Init(LickerView *o) {
    u8 floor;

    Mtx_SetAngles(o->angleX, o->angleY, o->angleZ, o->rotMtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    o->shadow = D_0023ACA4[0];
    o->unk1D8 = D_0023ACA8[0];
    o->unkC70 = *D_0023ACAC[0];
    o->unk1AC = o->unkC70;
    o->unk1BC = o->unk1AC;
    o->enemyFlags |= 0xC4;
    o->enemyFlags |= 0x201;
    o->drawFlags = 0x20FFFF;
    o->unk194 = 0;
    o->unk551 = 3;
    o->lookBone = 0x10;
    o->unkCE8 = 0;
    o->unkCFC = 0;
    if (gOptionsScenario[0] == 0) {
        o->unkD28 = 500.0f;
        D_0047092C[0] = 500.0f;
    } else if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x1B) {
        o->unkD28 = 1400.0f;
        D_0047092C[0] = 1400.0f;
    } else if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x1F) {
        o->unkD28 = 600.0f;
        D_0047092C[0] = 600.0f;
    } else if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x16) {
        f32 y = -0x57B;
        o->unkD28 = y;
        D_0047092C[0] = y;
    }
    if (o->posture != 0) {
        if (Licker_ProbeSurfaces((Thing *)o, &o->unkD00, &o->unkD0C)) {
            Quat_AlignToAxis(o->unkD18, &o->unkD00, (s8)o->posture);
            if (o->posture == 1) {
                Vec3_Add(&o->pos, &o->unkD0C, &o->unkD00);
            }
        } else {
            o->posture = 0;
        }
    } else {
        o->unkD00.x = 0.0f;
        o->unkD00.y = 1.0f;
        o->unkD00.z = 0.0f;
    }
    Licker_ClearLookHistory((Actor *)o);
    o->unkF7 = 0;
    memset(o->unkBE8, 0, 4);
    memset(&o->timerC, 0, 8);
    o->unkBDA = 0xB6;
    o->unkBDC = 0x16C;
    o->unkD2C = Coll_GetFloorHeight(&o->pos.x, &floor, 0xFF);
    if (o->unkC2B != 0) {
        o->act[0] = 5;
        o->act[1] = o->unkC2B - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (gEnemySetsDead[o->set * 0x60] & 3) {
        D_0071A050[o->set * 0x60] = 0;
        o->posture = 0;
        o->act[0] = 4;
        o->act[1] = o->unkB9E;
        o->act[2] = 5;
        o->act[3] = 0;
        if ((u8)o->act[1] != 3 && (u8)o->act[1] != 7) {
            o->act[1] = 7;
        }
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->health <= 0) {
            o->health = o->maxHealth;
        }
        Licker_SetStepTimers(o);
    }
    o->tellOthers = 7;
    Licker_StartFirstMotion((Thing *)o);
}
