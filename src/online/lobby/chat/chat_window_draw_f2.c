/* FILE 2 ONLY | online > lobby > chat > chat_window_draw_f2.c */
/* NETWK.BIN, File 2: drawing the chat window's rows. The chat log keeps its last 50 lines in a ring (after line 49
   comes line 0 again); unkE78 is the first line shown and unkE7C the oldest line the player can scroll back to.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "chat_window_draw_decls.h"

#pragma push
#pragma optimization_level 4
/* Draws the chat window's rows every frame on the lobby screens that show it (MemberList_DrawTexts,
   PlazaMenu_DrawPlayerCounts). While the window has the focus the player scrolls the log with the list keys; otherwise
   the newest lines stay in view. Each row shows the sender's ID and name, then the message (at most 40 letters), each
   in its own colour. mode picks the window: 0 ten rows from y 84, 1 five rows from y 96, 2 eleven rows from y 100
   (pixels of the 640-wide layout; rows are 20 apart).
   Name: worked out from what it does.

   How the games differ: File 1's ChatWindow_DrawRows (chat_window_draw_f1.c) has two sizes (10 or 5 rows) and leaves a
   gap after the name twice as wide.

   Positions: x starts 64 pixels in; `width` is a full-width letter's width (16 pixels less the font's letter gap) and
   half of it a half-width letter's. The sender's id takes 6.5 half-width letters, then a space (f2_D_005F8C80), the
   name, two spaces (f2_D_005F8C88) and the message one full letter on.

   Code note, match: the original was built at optimization level 4 for this function (the #pragma lines),
   and sets the first line and the row counter at the end of each half of the `if`; ours does the same so it rebuilds
   byte for byte.

   Games: File 2 only.
   Versions: Japanese. */
void ChatWindow_DrawRowsF2(s32 mode) {
    f32 x;
    f32 top;
    f32 width;
    f32 half;
    f32 z;
    f32 dy;
    f32 len;
    char *text;
    s32 line;
    s32 i;
    s32 rows;
    NetChatLog *log;
    s32 d;
    s32 n;
    s16 keys;

    log = (NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100));
    ui_draw_set_size(0x10);
    width = 16.0f;
    width -= D_00239D7C;
    /* Where the window's first row is and how many rows it has. */
    switch (mode) {
    case 0:
        top = 84.0f;
        rows = 10;
        break;
    case 1:
        top = 96.0f;
        rows = 5;
        break;
    case 2:
        top = 100.0f;
        rows = 11;
        break;
    }
    /* The window has the focus: up moves the first line shown back (not past the oldest), the scroll keys move it on
       (not past the newest page). */
    if (gChatFocus[0] != 0) {
        keys = List_ReadUpKey();
        if (keys) {
            for (n = 0; n < keys; n++) {
                if (log->unkE7C != log->unkE78) {
                    d = log->unkE78 - 1;
                    if (d < 0) {
                        d += 50;
                    }
                    log->unkE78 = d;
                }
            }
        } else {
            keys = Chat_ReadScrollKeys();
            if (keys) {
                for (n = 0; n < keys; n++) {
                    d = log->next - log->unkE78;
                    if (d < 0) {
                        d += 50;
                    }
                    if (rows < d) {
                        log->unkE78++;
                        if (log->unkE78 == 50) {
                            log->unkE78 = 0;
                        }
                    }
                }
            }
        }
        line = log->unkE78;
        i = 0;
    } else {
        /* No focus: show the newest lines (all of them when there are fewer than a window's worth). */
        d = log->next - log->unkE7C;
        if (d < 0) {
            d += 50;
        }
        if (d < rows) {
            log->unkE78 = log->unkE7C;
        } else {
            d = log->next - rows;
            if (d < 0) {
                d += 50;
            }
            log->unkE78 = d;
        }
        line = log->unkE78;
        i = 0;
    }
    /* Each row: the sender's ID, a space (f2_D_005F8C80), the name, two spaces (f2_D_005F8C88), then the message. */
    for (; i < rows; i++) {
        x = 64.0f;
        z = 0.0f;
        dy = 20.0f * i;
        ((NetFrontWork *)gNetFront)->chatRowFlag[i] = 0;
        if (log->name[line][0] != 0 && log->from[line][0] != 0) {
            ChatLog_SetLineColour(line, 0);
            draw_lobby_text(x, top + dy, z, log->from[line]);
            half = width / 2.0f;
            x += 6.5f * half;
            ui_draw_set_color(0);
            draw_lobby_text(x, top + dy, z, f2_D_005F8C80);
            x += half;
            ChatLog_SetLineColour(line, 1);
            draw_lobby_text(x, top + dy, z, log->name[line]);
            len = strlen(log->name[line]);
            x += len / 2.0f * width;
            ((NetFrontWork *)gNetFront)->chatRowNameEnd[i] = x;
            ui_draw_set_color(0);
            draw_lobby_text(x, top + dy, z, f2_D_005F8C88);
            ((NetFrontWork *)gNetFront)->chatRowFlag[i] = log->unkE80[line];
            x += width;
        }
        /* The message, cut at 40 letters. */
        text = log->line[line];
        text[0x28] = 0;
        if (text != NULL) {
            ChatLog_SetLineColour(line, 2);
            draw_lobby_text(x, top + dy, z, text);
        }
        line++;
        if (line >= 50) {
            line = 0;
        }
    }
}
#pragma pop
