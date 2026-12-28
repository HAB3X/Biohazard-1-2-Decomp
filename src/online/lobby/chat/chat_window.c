/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > chat > chat_window.c */
/* NETWK.BIN: the lobby's chat window: its message log (the last 50 lines), the colours and markers of its rows, and the
   word filter that masks banned words with asterisks before a message is sent.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "chat_window_decls.h"

/* The chat log, kept in the work memory (gScreenWorkMem). */
#define CHAT_LOG ((NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100)))

/* Reads the scroll-down keys of the chat and message lists: down on the pad or the down arrow key (USB key 0x51) gives
   1 line, Page Down (USB key 0x4E) gives 5. Down on the controller is button bits 0x20002 (CTRL_MENU_DOWN 0x2 plus
   bit 0x20000). A new press counts at once; a held key repeats after 20 frames (two thirds of a second; the game runs
   30 frames a second) and then every 4 frames (about an eighth of a second). The wait is counted in D_0023C1C0.
   Answers 0 when there is nothing. Called every frame by the chat window's drawing (ChatWindow_DrawRows,
   ChatWindow_DrawRowsF2) while the window has the focus.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Chat_ReadScrollKeys(void) {
    NetPadState *pad = &gNetPad;

    /* A new press: count it and wait 20 frames before repeating. */
    if (gNetPad.unk8 & 0x20002) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x51) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4E) {
        D_0023C1C0 = 0x14;
        return 5;
    }
    /* Still waiting: nothing this frame. */
    if (D_0023C1C0 != 0) {
        D_0023C1C0--;
        return 0;
    }
    /* Held: count it again and wait 4 frames. */
    if (pad->unk0 & 0x20002) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x51) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x4E) {
        D_0023C1C0 = 4;
        return 5;
    }
    return 0;
}

#ifdef VERSION_F2
/* Answers 1 when the character code c (one byte, a number from 0 to 255) is the first half of a two-byte Japanese
   letter. In Shift-JIS, the way the game stores Japanese text, those first halves are the codes 0x80 to 0x9F and 0xE0
   to 0xFF; every other code is a letter on its own. Called for each letter when a long chat line is cut in two
   (ChatLog_AddMessage), so a two-byte letter is never split.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IsLead0(s8 c) {
    return ((u8)c >= 0x80 && (u8)c < 0xA0) || ((u8)c >= 0xE0 && (u8)c < 0x100);
}

inline s32 IsLead0(s8 c);

/* Adds a chat message to the window, unless PlayerList_MarkSeen says to leave this sender out: a line of at most 66
   letters counting the sender's name, the rest on the next line (a two-byte letter is never split). Runs when a chat
   message comes in (Chat_FetchMessage) or the server pushes a line (Chat_ShowPushedLine). File 1's copy is in
   chat_window_f1.c (64 letters, no player list).
   In: from, the sender's id; name, the sender's name; text, what they said; a, the row's marker (non-zero shows a
   button picture beside the row, update_chat_row_markers); b, c and d, colour marks for the sender's id, the name and
   the message: a digit '0' to '7' picks one of eight colours (ChatLog_SetLineColour), anything else the usual colour.
   A player's line (one with a sender id) counts 7 letters more than the name and text, but leaves the text 13 fewer
   on its first line (the id's mark takes room the width test does not count; the two numbers differ in the game
   itself); a line with no id counts and leaves 1.
   @bug buf holds 47 letters and its end mark, but the room on the first line can be up to 65 letters when the name is
   short, so such a line writes past the end of buf.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ChatLog_AddMessage(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d) {
    char buf[48];
    NetChatLog *log = CHAT_LOG;
    s32 width;
    s32 room;
    s32 n;

    if (PlayerList_MarkSeen(from, name, b) != 0) {
        return;
    }
    /* Keep the sender, the row's marker and the three colour marks. */
    strcpy(log->from[log->next], from);
    strcpy(log->name[log->next], name);
    log->unkE80[log->next] = a;
    log->unkEB2[log->next] = b;
    log->unkEE4[log->next] = c;
    log->unkF16[log->next] = d;
    /* The room for the text: 66 letters less the name and its frame (a player's line has more of it). */
    if (*from != 0) {
        width = strlen(name) + 7 + strlen(text);
        room = 0x42 - (strlen(name) + 0xD);
    } else {
        width = strlen(name) + 1 + strlen(text);
        room = 0x42 - (strlen(name) + 1);
    }
    n = 0;
    /* Too long: the first part, up to the room left, then the rest on a new line with no name. */
    if (width > 0x42) {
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
#endif

/* Empties the chat log (all 3,912 bytes). Runs when the player enters a room (Lb_mix_init_member).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clear_chat_log(void) {
    memset(CHAT_LOG, 0, F2_WEST(0xF48, 0x10D8));
}

/* Sets the text colour for one line of the chat log before a part of it is drawn. The numbers are entries in the
   lobby text's colour list (ui_draw_set_color). Kind 0, the sender's id: colour 0x10. Kind 1, the name: 0x11, or 0x15
   for the player's own name (D_0062FC0C holds it). Kind 2, the message: 0 normally, 0x14 while the chat window has the
   focus. A colour mark kept with the line ('0' to '7', from ChatLog_AddMessage) picks one of eight colours
   (D_0023B7C8) instead; for the message only while the window has no focus. Runs every frame for each line drawn
   (ChatWindow_DrawRows, ChatWindow_DrawRowsF2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ChatLog_SetLineColour(s32 i, u8 kind) {
    u8 *work = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000)));
    s32 c; /* Code note: kept as a whole number, cut to one byte at each use, as the original does. */

    /* D_002193E9 is the C library's letter-kind table; kind 4 there is a digit '0' to '9'. */
    switch (kind) {
    case 0:
        c = work[i + 0xEB2 + F2_WEST(0, 0x190)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            ui_draw_set_color(0x10);
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 1:
        c = work[i + 0xEE4 + F2_WEST(0, 0x190)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            if (strcmp((char *)work + i * F2_WEST(0x10, 0x11) + F2_WEST(0, 0x320), D_0062FC0C) == 0) {
                ui_draw_set_color(0x15);
            } else {
                ui_draw_set_color(0x11);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 2:
        c = work[i + 0xF16 + F2_WEST(0, 0x190)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4) || gChatFocus[0] != 0) {
            if (gChatFocus[0] == 0) {
                ui_draw_set_color(0);
            } else {
                ui_draw_set_color(0x14);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    }
}

void mask_dictionary_terms(char *text);

/* Answers whether the text can be sent: 0 when it holds only full-width spaces (or nothing), else 1, after masking its
   banned words (mask_dictionary_terms). Runs when the player sends a chat line.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Chat_CanSend(char *text) {
    u16 c;
    s32 i;
    s32 found;
    s32 length;

    length = strlen(text);
    found = 0;
    i = 0;
    /* Any two-byte letter that is not a full-width space (0x8140)? */
    for (length /= 2; i < length; i++) {
        c = (u16)((u8)text[i * 2] << 8) | (u8)text[i * 2 + 1];
        if (c != 0x8140) {
            found |= 1;
        }
    }
    if (!found) {
        return 0;
    }
    mask_dictionary_terms(text);
    return 1;
}

/* The task (the code a widget runs every frame) of a chat row's marker widget: while the chat window is up, it shows
   a button picture just after the sender's name on its row (w[3] is the row) when that row's marker is set
   (D_0062EB40, the lobby's chatRowFlag list) and the saved profile's mode setting is on
   (read_profile_signed_mode_byte); otherwise it hides it. Placed 4 pixels after the name's end (D_0062EB50, the
   lobby's chatRowNameEnd list), at the row's height: rows are 20 pixels apart, from y 0x60 (96) in the small window
   (w[2] set) or else 0x6D (109; File 2 0x54, 84). The picture's number is the marker plus 0x5F (File 2 0x63).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void update_chat_row_markers(s8 *w) {
    if (D_0062EB40[w[3]] == 0) {
        w[1] = 0;
    } else if (read_profile_signed_mode_byte() != 0) {
        w[1] = 1;
        *(s16 *)(w + 0x28) = ((u8)w[2] != 0 ? 0x60 : BY_GAME(0x6D, 0x54)) + w[3] * 20;
        *(s16 *)(w + 0x26) = D_0062EB50[w[3]] + 4;
        *(s16 *)(w + 0x22) = D_0062EB40[w[3]] + BY_GAME(0x5F, 0x63);
    } else {
        w[1] = 0;
    }
}

/* Clears a text (size bytes) that starts with a full-width space; masks the banned words of any other. Runs when the
   player enters a login name (config_name_entry.c).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Text_CensorEntry(u8 *text, s32 size) {
    if (text[0] == 0x81 && text[1] == 0x40) {
        memset(text, 0, size);
    } else {
        mask_dictionary_terms((char *)text);
    }
}

#include "chat_window_decls.h"

/* Looks through the text for each word of the game's banned-word list (D_00218300, a list of words ending with an
   empty one) and replaces a match with full-width asterisks when it stands alone: at the start of the text, or with
   one of the two-byte separator letters listed in D_00218290 before it
   and a separator or the end of the text after it. A match at the start is masked whatever follows. A match that does
   not stand alone stops the search for that word, so a later match of the same word stays unmasked. Runs when a chat
   line or entry is checked (Chat_CanSend, Text_CensorEntry).
   Name: worked out from what it does (first given by a fan's label list).

   Code note: three odd spellings below are there only so the rebuilt program comes out byte for byte the same as the
   original; they do not change what the function does. The outer `while` around the word loop runs once; the two
   strlen calls turn their address into a number first; and the byte after a match is read as `*(char *)((u32)&end[1])`.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void mask_dictionary_terms(char *text) {
    char *word;
    char *hit;
    char *end;
    s32 w;
    s32 len;
    s32 i;
    s32 j;
    s32 kind;
    s32 textLen;

    w = 0;
    word = D_00218300[0];
    while (*word != 0) {
        for (; *word != 0; word = D_00218300[++w]) {
            /* Each match of this word: does it start alone? */
            while ((hit = strstr(text, word)) != 0) {
                kind = 0;
                if (hit == text) {
                    kind = 2;
                } else {
                    for (i = 0; D_00218290[i] != 0; i += 2) {
                        if (hit[-2] == D_00218290[i] && hit[-1] == D_00218290[i + 1]) {
                            kind = 1;
                            break;
                        }
                    }
                }
                /* It does: does it also end alone? */
                if (kind != 0) {
                    len = strlen((char *)(u32)word);
                    textLen = strlen((char *)(u32)text);
                    if (kind != 2) {
                        end = hit + len;
                        kind = 0;
                        if (end == text + textLen) {
                            kind = 1;
                        } else {
                            for (i = 0; D_00218290[i] != 0; i += 2) {
                                if (D_00218290[i] == end[0] && D_00218290[i + 1] == *(char *)((u32)&end[1])) {
                                    kind = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (kind != 0) {
                        /* Mask it, one asterisk (0x8196) for each two-byte letter, and look again. */
                        for (j = 0; j < len / 2; j++) {
                            hit[0] = 0x81;
                            hit[1] = 0x96;
                            hit += 2;
                        }
                        continue;
                    }
                }
                break;
            }
        }
        return;
    }
}
