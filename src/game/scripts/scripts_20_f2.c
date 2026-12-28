/* FILE 2 ONLY | game > scripts > scripts_20_f2.c */
/* GAME.BIN (File 2): two room script ops for the players' points (a score: the results screen shows them, each point
   worth 10), and the task that slides a door along its own forward line.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "game_scripts_f2_decls.h"
#include "world_state.h"

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;


/* Room script op 0x115: sets the four players' points to 0. Points are a score kept for each player (the results
   screen shows them; each is worth 10 in the score), not places. Answers 0 (go on). Runs from a room's script, for
   example as a points game starts. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_ClearPlayerTally(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        gWorldState.points[i] = 0;
    }
    return 0;
}

/* Room script op 0x116: adds up the four players' points (their scores, see op 0x115) into script counter args[0]
   (a number the room's script keeps). The script can then test the total, for example to see whether the players
   scored enough. Answers 0 (go on). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SumPlayerTally(u32 *args) {
    u32 i;
    s32 n = args[0];
    s32 sum = 0;

    for (i = 0; i < 4; i++) {
        sum += gWorldState.points[i];
    }
    gScriptCounters[n] = sum;
    return 0;
}

