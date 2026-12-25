/* FILE 1 ONLY | game > sound > sound_position_ticks_f1.c */
/* A room sound task that waits for an event flag, File 1.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "game_sound_decls.h"

/* A room sound task of the scenario "Outbreak" (its table D_006DA3A0): at one fixed place (D_006DA790: 8000, 110,
   13655 game units) it plays sound 0x73 once, if event flag 1 (the value 2 in the first word of the event flags,
   bank 6) is not set yet; when that flag is set it plays sound 0x74 and ends. Which sounds 0x73 and 0x74 are has not
   been checked (ScriptJob_SpinModelWithSound also plays them for a spinning room part).

   When the game runs it: once a frame while the task lives. In: o, the task. Out: nothing.
   Pieces (act[0]): 0 start, running on into 1; 1 wait for the flag.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void tick_position_sounds(DrawObjFull *o) {
    Vec3 pos = D_006DA790;

    switch (o->act[0]) {
    case 0:
        if (!(gWorldState.flagBanks[6][0] & 2)) {
            request_bank2_sound_remapped((f32 *)&pos, 0x73);
            o->act[0]++;
        }
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        if (gWorldState.flagBanks[6][0] & 2) {
            request_bank2_sound_remapped((f32 *)&pos, 0x74);
            Task_Free(o);
        }
    }
}
