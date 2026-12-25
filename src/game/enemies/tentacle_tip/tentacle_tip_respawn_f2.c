/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_respawn_f2.c */
/* The tentacle tip, File 2: coming back at its respawn point after it was killed.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "tentacle_tip_respawn_f2_decls.h"

/* A killed tentacle tip waits out of sight, then comes back at its respawn point.

   What the player sees: the tentacle is gone for a while, then comes out again at another place.
    Runs every frame while the tentacle tip is in action 5, step 0 (File 2's table of hidden steps).
   In: t, the tentacle tip. params[9], the tenth number of its placement record, is the number of its respawn point in
   the room's file. Out: nothing.
   Name: worked out from what it does.

   The pieces, by the number in act[2]. "Stop" sets the piece to 0xFF (255), which no piece handles: the tip then
   stays hidden for good, and the player never sees it again in that room.
        0     hide it, at full colour and its type's size; if its enemy set's record says it stays dead (2), stop
        1     wait (timer1); then move to the respawn point, tell the other players (message 0x32: its hidden step)
              and start action 5, step 1. With no respawn point in the room: stop

   How the games differ: File 1's copy refills its health and starts step 9.

   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_RespawnF2(Thing *t) {
    SpawnRecord *record;
    f32 f;

    /* Every frame: walls do not stop it and it is not put on the floor. */
    t->moveFlags |= 1;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        if (gEnemySets[t->set].respawn == 2) {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            record = (SpawnRecord *)Epp_LookUpRespawnPoint(gOptionsRoom[0], gOptionsRoom[1], t->params[9]);
            /* Take the respawn point's place and heading; it (unkC2B) and its set note hidden step 2 (step 1 written
               plus one). */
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
