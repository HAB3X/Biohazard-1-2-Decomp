/* BOTH GAMES | game > talk > speech > draw_text_bank_and_apply_flags.c */
/* GAME.BIN: showing a text bank entry and applying its room script flags.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "game_enemies_placement_decls.h"

typedef struct {
    s32 v[7];
} TextBankParams;

s32 *draw_text_bank_entries(TextBankParams *p, s32 f);

/* Shows entry b of text bank a at screen place x c, y d, then applies the room script's flag row for that entry
   (Room_ApplyScriptFlagRow), so showing a message can set off events. You see the message's lines at the bottom of
   the screen. The bank mode a is where the text comes from: 0 the message pack (gMsgPack), 1 the main load buffer,
   2 one interaction prompt. The lines go 22 (0x16) pixels apart at size setting 24 (0x18); e goes in the draw's
   colour place (the timed-text tasks pass their line's time there), and layer f is passed on to each line. The
   timed-text tasks call it when their line comes up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Text_DrawBankAndApplyFlags(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    TextBankParams p;

    p.v[5] = 0x18;
    p.v[2] = c;
    p.v[3] = d;
    p.v[4] = e;
    p.v[6] = 0x16;
    p.v[0] = a;
    p.v[1] = b;
    draw_text_bank_entries(&p, f);
    Room_ApplyScriptFlagRow(a, b);
}
