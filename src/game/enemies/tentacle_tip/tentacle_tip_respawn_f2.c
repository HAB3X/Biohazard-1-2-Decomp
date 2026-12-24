/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_respawn_f2.c */
/* Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor
   when the room has none, and starts action 5, step 9. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "tentacle_tip_respawn_f2_decls.h"

/* Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when
   the room has none, and starts action 5, step 9.
   File 2 neither refills its health nor clears its dead flag, and stops (step 0xFF) when its set has staysDead 2 or
   the room has no respawn point; it starts step 1 instead of 9.
   File 2 only. */
void TentacleTip_RespawnF2(Thing *t) {
    SpawnRecord *record;
    f32 f;

    t->moveFlags |= 1;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        if (gEnemySets[t->set].staysDead == 2) {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            record = (SpawnRecord *)Epp_LookUpRespawnPoint(gOptionsRoom[0], gOptionsRoom[1], t->params[9]);
            /* File 2 gives up when the room has no respawn point, and starts step 1 instead of 9 */
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->unkC2B = 2;
                gEnemySets[t->set].hiddenStep = 2;
                Enemy_SendChangedMessage(t, 0x32);
                TentacleTip_StartActionSavingOld(t, 5, 1);
            } else {
                t->act[2] = 0xFF;
            }
        }
        break;
    }
}
