/* FILE 2 ONLY | online > lobby > accounts and records > account_page_f2.c */
/* NETWK.BIN, File 2: the account page of the lobby entry picked (File 1's AccountPage_Draw in
   account_screens.c draws a page of the mail folders).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "collection_f2.h"
#include "online_lobby_decls.h"
#include "netwk_ranking.h"
#include "account_page_f2_decls.h"

/* Code note: the choosing state (NetF2Choice) is kept as a type of its own here, which rebuilds the original's code. */
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
u32 strlen(const char *);

/* AccountPage_Draw: draws the page that shows one of the player's online accounts.

   What the player sees: two lines of text about the account, the account's name centred near the top, two amounts
   each with a label, and "n / total" (which account of how many) centred below. When the game runs it: once a frame
   while the page is up. The numbers in the calls are places on the 640 by 448 screen and letter sizes in dots; a
   line is centred by starting it half its own width left of the middle (0x140, 320).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void AccountPage_Draw(void) {
    char buf[32];
    char *rec;
    s32 n;
    s32 len;
    s8 *sel;
    char *name;

    /* n: which account is shown (byte 7 of the lobby's choices). */
    sel = (s8 *)gLobbySelection;
    n = sel[7];
    /* The two lines about the account, from its records in gAccountTexts (257 bytes, 0x101, a line; which texts they
       are is not read yet), at 312 and 334 dots down. */
    draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x100D);
    draw_tagged_text_default_font(120.0f, 334.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x1A17);
    /* The account's name, 20-dot letters, centred at 72 dots down (each pair of bytes is one 20-dot letter). */
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    name = gAccountList + n * 0x104 + 0xD;
    draw_lobby_text(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    /* The two amounts, 16-dot letters: each a label (D_005DCE80, D_005DCE84), then the amount (a 33-byte text in the
       account's record, put in place by the pattern f2_D_005F9290) followed by the word after it (D_005DCD7C). They are
       the account's amount used (the text at 0x2522) and its total (0x266C), the two numbers AccountList_Build reads
       from the same texts; what they count is not known yet. */
    ui_draw_set_size(0x10);
    draw_lobby_text(0x158, 0xE8, 0, D_005DCE80[0][0]);
    rec = gAccountTexts + n * 0x21;
    sprintf(buf, f2_D_005F9290, rec + 0x2522, D_005DCD7C[0][0]);
    draw_lobby_text(0x198, 0xF8, 0, buf);
    draw_lobby_text(0x168, 0xC0, 0, D_005DCE84[0][0]);
    sprintf(buf, f2_D_005F9290, rec + 0x266C, D_005DCD7C[0][0]);
    draw_lobby_text(0x198, 0xD0, 0, buf);
    /* "n / total": which account this is, of how many, centred at 288 down. */
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(buf, f2_D_005F9298, sel[7] + 1, gAccountCount);
    len = (strlen(buf) >> 1) * 0x14;
    draw_lobby_text(0x140 - len / 2, 0x120, 0, buf);
}
