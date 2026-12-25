/* BOTH GAMES | game > game flow > room change > results.c */
/* GAME.BIN: decoding the results screen's event text.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "result_work.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
extern ResultWork *gResultWork;

/* Turns one line of one page of the results screen's event text back into plain text and returns it, for the results
   screen to show. The text is stored with every bit of every byte flipped (a simple scramble); each page is 4,096 bytes
   (0x1000) and each line 64 (0x40). The line is written into the working record's line store (gResultWork->line).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *ResultScreen_DecodeLine(s32 page, s32 line) {
    s8 *src = (s8 *)gResultWork->eventText;
    u8 *dst = (u8 *)gResultWork->line;
    s32 i;
    s32 n;

    src += page * 0x1000;
    src += line * 0x40;
    n = strlen((char *)src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return (u8 *)gResultWork->line;
}
