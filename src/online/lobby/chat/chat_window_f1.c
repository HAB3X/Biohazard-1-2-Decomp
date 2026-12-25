/* FILE 1 JP/US ONLY | online > lobby > chat > chat_window_f1.c */
/* NETWK.BIN, File 1: adding a message to the chat window and the markers beside its rows.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "online_lobby_chat_f1_decls.h"

/* IsLead0: says whether a character code (one byte, a number from 0 to 255) is the first half of a two-byte Japanese
   letter. In Shift JIS, the way the game stores Japanese text, those first halves are 0x80 to 0x9F and 0xE0 and
   above. Out: 1 or 0. Called for each letter when ChatLog_AddMessage cuts a long chat line in two.
   Name: worked out from what it does.
   Games: File 1 JP/US only.
   Versions: Japanese. */
static inline s32 IsLead0(s8 c) {
    return ((u8)c >= 0x80 && (u8)c < 0xA0) || ((u8)c >= 0xE0 && (u8)c < 0x100);
}

inline s32 IsLead0(s8 c);

/* ChatLog_AddMessage: adds a line of chat to the lobby's chat window.

   What the player sees: "name: text" appears at the bottom of the chat window; a long message runs on to a second
   line. In: from, the sender's id; name, the sender's name; text, what they said; a, b, c and d, four values kept
   with the line (what they hold is not known yet). A line holds 64 columns: the name, the text, and the marks
   around the name. A line from a player (one with a sender id) counts 7 columns more than the name and text, and
   leaves 13 columns fewer for the text on its first line (the sender's id mark takes room the width test does not
   count: the two numbers differ in the game itself); a line with no id counts and leaves 1. If the message is
   longer, it is cut where the room runs out, never in the middle of a two-byte Japanese letter, and the rest goes
   on a second line with no name. Runs when a chat message comes in (Chat_FetchMessage).
   @bug buf holds 47 letters and its end mark, but the room on the first line can be up to 63 letters when the name is
   short, so such a line writes past the end of buf.
   Name: worked out from what it does.

   Games: File 1 JP/US only.
   Versions: Japanese. */
void ChatLog_AddMessage(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d) {
    char buf[48];
    NetChatLog *log = (NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100));
    s32 width;
    s32 room;
    s32 n;

    strcpy(log->from[log->next], from);
    strcpy(log->name[log->next], name);
    log->unkE80[log->next] = a;
    log->unkEB2[log->next] = b;
    log->unkEE4[log->next] = c;
    log->unkF16[log->next] = d;
    /* How wide the whole line is, and how much room the text has on the first line. */
    if (*from != 0) {
        width = strlen(name) + 7 + strlen(text);
        room = 0x40 - (strlen(name) + 0xD);
    } else {
        width = strlen(name) + 1 + strlen(text);
        room = 0x40 - (strlen(name) + 1);
    }
    /* Too long: cut the first line where the room runs out, keeping two-byte letters whole. */
    n = 0;
    if (width > 0x40) {
        do {
            if (IsLead0(*text)) {
                if (n + 1 >= room) {
                    break;
                }
                buf[n] = *text;
                buf[n + 1] = text[1];
                n += 2;
                text += 2;
            } else {
                buf[n] = *text;
                text++;
                n++;
            }
        } while (n < room);
        buf[n] = 0;
        strcpy(log->line[log->next], buf);
        advance_chat_window_line();
        log->name[log->next][0] = 0;
        strcpy(log->line[log->next], text);
        advance_chat_window_line();
    } else {
        strcpy(log->line[log->next], text);
        advance_chat_window_line();
    }
}

/* alloc_chat_row_marker_cbs: makes the small marks drawn beside the rows of the chat window: 10 of them for kind 0,
   5 for any other kind. In: kind. Each is one of the lobby's "widgets" (things it runs every frame), run by
   update_chat_row_markers. It stops early if no more can be had. ("cbs" in the fan label: callbacks, the code a
   widget runs.) Runs when a room's member list or the hand-over screen's room summary is built
   (MemberList_BuildWidgets, build_joined_room_summary, RoomDetail_Build).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US only.
   Versions: Japanese. */
void alloc_chat_row_marker_cbs(u8 kind) {
    s32 i;
    s32 n;

    for (i = 0, n = kind ? 5 : 0xA; i < n; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            break;
        }
        t[0] = 1;
        t[1] = 0;
        t[2] = kind;
        t[3] = i;
        *(void (**)(void))(t + 0xC) = (void (*)(void))update_chat_row_markers;
    }
}
