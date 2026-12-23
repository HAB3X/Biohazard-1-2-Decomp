/* BOTH GAMES | game > talk > speech > draw_text_bank_and_apply_flags.c */
/* GAME.BIN: small functions of the actors and the text bank. */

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

/* Queues an entry of the text bank with its lines 0x16 apart, then applies its extra commands.
   Both games. */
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
