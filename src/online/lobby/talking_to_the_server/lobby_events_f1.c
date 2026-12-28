/* FILE 1 JP/US ONLY | online > lobby > talking to the server > lobby_events_f1.c */
/* NETWK.BIN, File 1: what the lobby screens do with the events the server pushes (messages it sends without being
   asked): a message from another player, a room member leaving; and the drawing of the ID and handle windows and of the
   message boxes' text. (File 2's lobby_events_f2.c has the same handlers with other data.) Each function stands alone;
   read them in any order. A widget is one thing on a lobby screen (a box, a line of text) with its own small task, run
   each frame in steps.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "netwk_config_list.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "online_lobby_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "cri/string_2.h"
#include "engine_drawing_decls.h"
#include "netwk_widget.h"
#include "lobby_events_f1_decls.h"

void cnLBS_Get_RoomLeaveUser(char *);
int find_first_name_row(void *, s32, char *);

/* a received message as cnLBS_Get_RecvMessage fills it */
typedef struct {
    char id[8];                     /* 0x00 */
    char name[0x14];                /* 0x08 */
    char text[0x80];                /* 0x1C */
} F1Recv; /* 0x9C */

/* the front-end work: the log of received messages starts at 0x984, 0x9D bytes each */
typedef struct { u8 b[0x9D]; } F1Line;
typedef struct { u8 pad[0x984]; F1Line line[9]; } F1Work;

/* one text line of a lobby layout table: size, colour, position and the string pointer */
typedef struct {
    s8 end;                         /* 0x00 */
    s8 size;                        /* 0x01 */
    s8 color;                       /* 0x02 */
    u8 pad3;
    s16 x;                          /* 0x04 */
    s16 y;                          /* 0x06 */
    char *text;                     /* 0x08 */
} LobbyTextEnt; /* 0xC */

/* the lobby layout screen's work */
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 kind;                        /* 0x02 */
    s8 show;                        /* 0x03 */
    s8 step;                        /* 0x04 */
    s8 unk5;
    u8 pad6[0x1C];
    u16 unk22;
    u8 pad24[8];
    u32 unk2C;
    s32 unk30;
} LobbyLayoutWork;

extern LobbyTextEnt *D_005DD7C0[];

unsigned int strlen(const char *);

/* Draws the windows for choosing and confirming the player's ID and handle name (the name others see) on the login
   screens: their rows of text ("ID:", "HN:", and 未登録, "not registered", for an empty one), then what the window's kind
   adds. Runs every frame while one of those windows is up (a widget, one thing on a lobby screen with its own small
   task, run each frame in steps; the lobby's widget table starts it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_id_and_handle_windows(LobbyLayoutWork *w) {
    char buf[80];
    s8 *sel;
    ConfigList *rec;
    s32 i;
    LobbyTextEnt *e;
    s32 c;
    s32 x;

    switch (w->step) {
    case 0:
        /* Step 0: set the widget up: for widget kind 0x25 a colour word becomes 0xFF000000, and for every window kind
           but 8 and 5 another setting becomes 1 (what these two settings change on screen is not known yet). There is
           no break: step 0 runs straight on into step 1 in the same frame. */
        w->step++;
        if (w->unk22 == 0x25) {
            w->unk2C = 0xFF000000;
        }
        if (w->kind != 8 && w->kind != 5) {
            w->unk30 = 1;
        }
    case 1:
        /* Step 1: when the "please wait" box (message box 0x4C) is the one being closed, this window ends too (step 2
           next frame; a byte of the box notes, D_0062E66E, is cleared). Until then, draw its rows of text from the
           layout table, then what its kind adds. Positions are in pixels across the 640-wide screen. */
        if (gModalCloseId[0] == 0x4C) {
            w->step++;
            w->unk5 = 0;
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            return;
        } else if (w->show != 0) {
            for (e = D_005DD7C0[w->kind];; e++) {
                ui_draw_set_size(e->size);
                ui_draw_set_color(e->color);
                draw_lobby_text(e->x, e->y, 2, e->text);
                if (e->end != 0) {
                    break;
                }
            }
            sel = gLobbySelection;
            rec = &gLoginUsers;
            /* Kind 9: the three saved IDs and handle names ("not registered" for an empty one); the other kinds their
               own lines. */
            switch (w->kind) {
            case 9:
                w->unk1 = 0;
                ui_draw_set_size(0x14);
                for (i = 0; i < 3; i++) {
                    c = sel[6] == i ? 0xF : 0xE;
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0xA0, i * 0x38 + 0x5E, 2, *D_005DE248[0]);
                    ui_draw_set_color(0x10);
                    if (rec->ids[i][0] == 0) {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, *D_005DE1E0[0]);
                    } else {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, rec->ids[i]);
                    }
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0x118, i * 0x38 + 0x5E, 2, *D_005DE24C[0]);
                    ui_draw_set_color(0x11);
                    if (rec->names[i][0] == 0) {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, *D_005DE1E0[0]);
                    } else {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, rec->names[i]);
                    }
                }
                break;
            case 1:
                /* Kinds 1 and 2: the chosen ID (widened to full-width characters) and handle name; kind 2 widens the
                   name too. Kinds 3 and 7: the chosen handle name alone. */
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[6]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                draw_lobby_text(0xC5, 0x86, 2, rec->names[sel[6]]);
                break;
            case 2:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[6]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                Text_WidenToDoubleByte(rec->names[sel[6]], buf);
                draw_lobby_text(0xC5, 0x86, 2, buf);
                break;
            case 3:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[6]]);
                break;
            case 7:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[6]]);
                break;
            case 8:
                /* Kind 8: the table's next line of text followed by the room's password (as typed on the
                   on-screen keyboard), centred together on the screen. */
                ui_draw_set_color(e[1].color);
                ui_draw_set_size(e[1].size);
                sprintf(buf, D_005F2A18, e[1].text, D_005FFF42);
#ifdef VERSION_F1_US    /* half-width text */
                x = 0x140 - (s32)strlen(buf) * 10 / 2;
#else
                x = 0x140 - (s32)(strlen(buf) >> 1) * 0x14 / 2;
#endif
                draw_lobby_text(x, 0xD3, 2, e[1].text);
#ifdef VERSION_F1_US
                x += e[1].size / 2 * 0xC;
#else
                x += e[1].size / 2 * 0xB;
#endif
                ui_draw_set_color(0x12);
                draw_lobby_text(x, 0xD3, 2, D_005FFF42);
                break;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        return;
    }
}

/* Hears event 3: a message (mail) from another player has arrived. Unless the sender is on the block list (D_008B5440:
   up to 30 ids; the player adds a sender to it after a yes/no question, add_name_to_first_free_slot), it moves the kept
   messages down one place (8 at most) and puts the new one first: the sender's 8-byte id, 16-byte name and 128-byte
   text. It then sets four marks on the new message: one is a slide-in offset of -32 (-0x20), the others are set to 1
   (what they mark is not known yet). File 2's copy, func_0054CAC0, also plays the arrival sound; File 1 does not. Runs
   when that news arrives, any time after the login (LobbyLogin_RunStep sets it to hear event 3).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_0054DA20(NET_RES(res)) {
    NET_RES_TAKE(res)
    F1Recv m;
    s32 j;
    s32 i;

    memset(&m, 0, sizeof(m));
    cnLBS_Get_RecvMessage(m.id, m.name, m.text);
    if (find_first_name_row(D_008B5440, 0x1E, m.id) == -1) {
        for (j = 6, i = 7; i > 0; i--, j--) {
            ((F1Work *)gNetFront)->line[i] = ((F1Work *)gNetFront)->line[j];
        }
        strncpy(D_0062EBB5, m.id, 8);
        strncpy(D_0062EBBD, m.name, 0x10);
        strncpy(D_0062EBD1, m.text, 0x80);
        D_0062EBB4[0] = 1;
        D_0062EBB2[0] = -0x20;
        D_0062EBB1[0] = 1;
        D_0062EBB3[0] = 1;
        D_0062EBB0[0]++;
        if (D_0062EBB0[0] > 8) {
            D_0062EBB0[0] = 8;
        }
    }
}

/* the front-end work seen from room i * 0x3A8 on: one of the four rooms it lists */
typedef struct {
    u8 unk0[0x2C24];
    char id[8];                     /* 0x2C24 */
    char name[0x14];                /* 0x2C2C */
    u8 data[0xF0];                  /* 0x2C40 */
} F1RoomAt;
#define F1_ROOM(i) ((F1RoomAt *)(gNetFront + (i) * 0x3A8))

/* Hears event 0x25, the server's news that a player left the annex (_sub_InOutRoomMember's kind 5), while front end
   screen 0xE (File 1's room screen) is up: takes the player out of the screen's four member places (id, name and short
   profile) and out of its four member records, moving the rest up and clearing the last. The player sees the member go
   from the list. Runs when that news arrives, any time after the login (LobbyLogin_RunStep sets it to hear event 0x25).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomMember_Leave(NET_RES(res)) {
    NET_RES_TAKE(res)
    char id[272];
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;

    if (gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(id);
        /* Find the member by their ID in the room's list, and close the gap. */
        for (i = 0; i < 4; i++) {
            F1RoomAt *r = F1_ROOM(i);

            if (strcmp(r->id, id) == 0) {
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        for (j = i + 1; i < 4; i++, j++) {
            F1RoomAt *from = F1_ROOM(j);
            F1RoomAt *to = F1_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        /* Clear the last place, which the move has emptied. */
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        p = (u8 *)(gScreenWorkMem[0] + 0xD8588);
        /* The same in the room screen's four member records (0x820 bytes each, 2,080): clear the leaver's, move the
           rest up, then clear the fourth (0x1860 bytes in: 3 records on). */
        for (i = 0; i < 4; i++, p += 0x820) {
            if (strcmp((char *)p + 4, id) == 0) {
                memset(p, 0, 0x820);
                break;
            }
        }
        q = p + 0x820;
        for (j = i + 1; i < 4; i++, j++, p += 0x820, q += 0x820) {
            memcpy(p, q, 0x820);
        }
        memset((u8 *)(gScreenWorkMem[0] + 0xD8588) + 0x1860, 0, 0x820);
    }
}

/* one line of a modal's text table: drawn while its kind is 0, then the terminating line is drawn too */

void set_text_cell_20(f32, f32);

/* Gives back y moved by d (the callers pass -20: a text line drawn 20 pixels above its place in the table). A helper of
   draw_message_box_text, used every frame a message box is drawn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline f32 Raised(f32 y, f32 d) {
    return y + d;
}

/* Draws the text of one numbered message box (modal) inside a lobby web page's dialog box: its lines from the message
   box table (D_005DD390, by the box's number; each in its colour, 20 pixels above its place), then what some boxes add
   after their lines: a word from the lobby's text table (D_005DF1FC) 190 pixels to the right of the next line (boxes
   0x1D, 0x23, 0x31, 0x32, 0x58, and 0x66 to 0x70 but not 0x6D), of the next two lines (0x2C, 0x72), or, for box 0x2D,
   that word and the number 123 (0x7B). Boxes 0x18 and 0x51 have no lines of their own here. Runs every frame the
   browser's dialog box shows a numbered message (BrowserDlg_DrawMsgBox).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_message_box_text(s64 modal) {
    F1ModalLine *l;
    u8 idx;
    s8 id;
    char buf[8];

    if (modal != 0) {
        set_text_cell_20(1.0f, 1.0f);
        idx = modal;
        id = modal; /* Code note: the original takes the signed copy before the table lookup. */
        l = D_005DD390[idx];
        /* The box's lines: up to and including the one marked last (kind not 0). */
        if (id != 0x18 && id != 0x51) {
            while (!l->kind) {
                set_lobby_text_colour(l->style);
                Lobby_DrawTextAlignedPlain(l->x, Raised(l->y, -20.0f), 2, l->text);
                l++;
            }
            set_lobby_text_colour(l->style);
            Lobby_DrawTextAlignedPlain(l->x, Raised(l->y, -20.0f), 2, l->text);
        }
        /* What the box adds, by its number. */
        switch (idx) {
        case 0x31:
        case 0x32:
        case 0x1D:
        case 0x23:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x58:
        case 0x69:
        case 0x6C:
        case 0x6F:
        case 0x6E:
        case 0x70:
        case 0x6A:
        case 0x6B:
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            break;
        case 0x2C:
            /* Two added lines. */
        case 0x72:
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            set_lobby_text_colour(l[2].style);
            Lobby_DrawTextAlignedPlain(l[2].x + 0xBE, Raised(l[2].y, -20.0f), 2, D_005DF1FC[0]);
            break;
        case 0x2D:
            /* One added line and the number. */
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            memset(buf, 0, 8);
            sprintf(buf, D_005F2B08, 0x7B);
            set_lobby_text_colour(l[2].style);
            Lobby_DrawTextAlignedPlain(l[2].x + 0xBE, Raised(l[2].y, -20.0f), 2, buf);
            break;
        }
    }
}

/* Draws a message box's text, as a widget task (one thing on a lobby screen with its own small task, run each frame in
   steps). Step 0 sets the blink count; step 1 draws the box's lines from the message box table (D_005DD390, by the
   box's number) and then what that box adds: a player's id and handle with a closing word, a word from the lobby's text
   table, blinking lines, the chosen profile's name inside a sentence, or the "ID: <id> HN: <handle>" line of a player's
   id and handle (boxes 0xA5 to 0xAA). It ends when the box's channel is closed, and step 2 frees the widget. Runs every
   frame while a message box is up (the message box code starts it).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005511B0(NetWidget *w) {
    char buf[80];
    char num[8];
    F1ModalLine *e;
    char *nm;
    s8 n;
    s16 x;
    s32 len;

    switch (w->step) {
    case 0:
        /* Step 0: start the blink count at 0x3F (63 frames, about 2 seconds at 30 a second). When the box is already
           being closed, go straight to step 2. */
        w->step++;
        w->drawn = 1;
        D_0062EB78[0] = 0x3F;
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        }
        break;
    case 1:
        /* Step 1: while the box is open, draw its lines, then what its kind adds (by the box's number): */
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
            break;
        }
        /* The box's own lines from the message box table (boxes 0x18 and 0x51 draw theirs below, blinking). */
        e = D_005DD390[w->channel];
        if (w->channel != 0x18 && w->channel != 0x51) {
            while (1) {
                ui_draw_set_color(e->style);
                ui_draw_set_size(e->size);
                draw_lobby_text(e->x, e->y, e->align, e->text);
                if (e->kind != 0) {
                    break;
                }
                e++;
            }
        }
        switch (w->channel) {
        case 0x3C:
            /* Box 0x3C: a player's id and handle (the record the box was opened with: the id, then the handle 8
               bytes on), then a closing word. */
            nm = w->unk10;
            ui_draw_set_color(0x12);
            draw_lobby_text(e[1].x, e[1].y, e[1].align, nm);
            memset(buf, 0, sizeof(buf));
            memcpy(buf, nm + 8, 0x10);
            n = strlen(buf);
            draw_lobby_text(e[2].x, e[2].y, e[2].align, buf);
            ui_draw_set_color(0);
            draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DE228[0]);
            break;
        case 0x20:
        case 0x16:
            /* Boxes 0x20 and 0x16, and the next three groups (0x15, 0x05, 0x83; 0x5D, 0x60; 0x5E, 0x61), all do the
               same: the id and handle of the player the lobby keeps for these questions (D_0062F09D, D_0062F0A5),
               then a closing word. */
            ui_draw_set_color(0x12);
            draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062F09D);
            n = strlen(D_0062F0A5);
            ui_draw_set_color(0x11);
            draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062F0A5);
            ui_draw_set_color(0);
            draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DE228[0]);
            break;
        case 0x15:
        case 0x5:
        case 0x83:
            ui_draw_set_color(0x12);
            draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062F09D);
            n = strlen(D_0062F0A5);
            ui_draw_set_color(0x11);
            draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062F0A5);
            ui_draw_set_color(0);
            draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DE228[0]);
            break;
        case 0x5D:
        case 0x60:
            ui_draw_set_color(0x12);
            draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062F09D);
            n = strlen(D_0062F0A5);
            ui_draw_set_color(0x11);
            draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062F0A5);
            ui_draw_set_color(0);
            draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DE228[0]);
            break;
        case 0x5E:
        case 0x61:
            ui_draw_set_color(0x12);
            draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062F09D);
            ui_draw_set_color(0x11);
            n = strlen(D_0062F0A5);
            draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062F0A5);
            ui_draw_set_color(0);
            draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DE228[0]);
            break;
        case 0x31:
        case 0x32:
        case 0x1D:
        case 0x23:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x58:
        case 0x69:
        case 0x6C:
        case 0x6F:
        case 0x6E:
        case 0x70:
        case 0x6A:
        case 0x6B:
            /* These boxes: a word from the lobby's text table (D_005DF18C) 204 pixels right of the next line. */
            ui_draw_set_color(e[1].style);
            draw_lobby_text(4.0f + (200.0f + (f32)e[1].x), e[1].y, 2, D_005DF18C[0]);
            break;
        case 0x2C:
        case 0x72:
            ui_draw_set_color(e[1].style);
            draw_lobby_text(4.0f + (200.0f + (f32)e[1].x), e[1].y, 2, D_005DF18C[0]);
            ui_draw_set_color(e[2].style);
            draw_lobby_text(4.0f + (200.0f + (f32)e[2].x), e[2].y, 2, D_005DF18C[0]);
            break;
        case 0x2D:
            /* Box 0x2D: the same word, then the number 123 (0x7B) on the line after. */
            ui_draw_set_color(e[1].style);
            draw_lobby_text(200.0f + (f32)e[1].x, e[1].y, 2, D_005DF18C[0]);
            memset(num, 0, 8);
            sprintf(num, D_005F2B08, 0x7B);
            ui_draw_set_color(e[2].style);
            draw_lobby_text(200.0f + (f32)e[2].x, e[2].y, 2, num);
            break;
        case 0x9E:
            /* Box 0x9E skips its first line, then runs on into box 0x51's code. */
            e++;
        case 0x51:
            /* Box 0x51 (and 0x9E): blinking lines. The blink count runs down from 0x3F once a frame (30 a second);
               the lines show while its 0x20 bit is set: about one second on, one second off. */
            ui_draw_set_size(e->size);
            if (D_0062EB78[0]-- == 0) {
                D_0062EB78[0] = 0x3F;
            }
            if (D_0062EB78[0] & 0x20) {
                /* Code note: the original makes the test as a value and flips it; a plain "not" builds other code. */
                while ((e->kind != 0) ^ 1) {
                    ui_draw_set_color(e->style);
                    draw_lobby_text(e->x, e->y, 2, e->text);
                    e++;
                }
                ui_draw_set_color(e->style);
                draw_lobby_text(e->x, e->y, 2, e->text);
            }
            break;
        case 0x18:
            /* Box 0x18: two sets of lines in turn. The count runs down from 0xFF once a frame; while its 0x80 bit is
               clear the first set shows, else the set after it: each for 128 frames (about 4 seconds). */
            if (D_0062EB78[0]-- == 0) {
                D_0062EB78[0] = 0xFF;
            }
            if (!(D_0062EB78[0] & 0x80)) {
                while (1) {
                    ui_draw_set_color(e->style);
                    draw_lobby_text(e->x, e->y, 2, e->text);
                    if (e->kind != 0) {
                        break;
                    }
                    e++;
                }
            } else {
                e++;
                while (1) {
                    ui_draw_set_color(e->style);
                    draw_lobby_text(e->x, e->y, 2, e->text);
                    if (e->kind != 0) {
                        break;
                    }
                    e++;
                }
            }
            break;
        case 0x77:
        case 0x78:
        case 0x7B:
        case 0x1F:
            /* These boxes add nothing. */
            break;
        case 0xA0:
            /* Box 0xA0: the chosen profile's name inside each of the next two lines, centred. */
            nm = (char *)resolve_profile_label_record(D_0062E6CD[0]);
            sprintf(buf, D_005F2B10, nm, e[1].text);
            ui_draw_set_size(e[1].size);
            len = strlen(buf);
            x = 320 - e[1].size / 2 * len / 2;
            ui_draw_set_color(4);
            draw_lobby_text(x, e[1].y, 2, nm);
            x += (s16)(e[1].size / 2 * (s32)strlen(nm));
            ui_draw_set_color(e[1].style);
            draw_lobby_text(x, e[1].y, 2, e[1].text);
            sprintf(buf, D_005F2B10, nm, e[2].text);
            len = strlen(buf);
            x = 320 - e[2].size / 2 * len / 2;
            ui_draw_set_color(4);
            draw_lobby_text(x, e[2].y, 2, nm);
            x += (s16)(e[2].size / 2 * (s32)strlen(nm));
            ui_draw_set_color(e[2].style);
            draw_lobby_text(x, e[2].y, 2, e[2].text);
            break;
        case 0xA5:
            /* Box 0xA5: the line "ID: <id>  HN: <handle>" (the labels draw_id_and_handle_windows uses; the handle part
               only when there is a handle), centred, then the chosen profile's name inside each of the next two
               lines. */
            ui_draw_set_size(e[1].size);
            if (D_0062F142[0] != 0) {
                sprintf(buf, D_005F2B18, *D_005DE248[0], D_0062F13A, *D_005DE24C[0], D_0062F142);
            } else {
                sprintf(buf, D_005F2B28, *D_005DE248[0], D_0062F13A);
            }
            len = strlen(buf);
            x = 320 - e[1].size / 2 * len / 2;
            ui_draw_set_color(0x12);
            draw_lobby_text(x, e[1].y, 2, *D_005DE248[0]);
            x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DE248[0]));
            ui_draw_set_color(0x10);
            draw_lobby_text(x, e[1].y, 2, D_0062F13A);
            len = e[1].size / 2;
            x += (s16)(len * (s32)strlen(D_0062F13A) + 18);
            ui_draw_set_color(0x12);
            draw_lobby_text(x, e[1].y, 2, *D_005DE24C[0]);
            x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DE24C[0]));
            ui_draw_set_color(0x11);
            draw_lobby_text(x, e[1].y, 2, D_0062F142);
            x += (s16)(e[1].size / 2 * (s32)strlen(D_0062F142));
            ui_draw_set_color(0);
            nm = (char *)resolve_profile_label_record(D_0062E6CD[0]);
            sprintf(buf, D_005F2B28, nm, e[2].text);
            len = strlen(buf);
            x = 320 - e[2].size / 2 * len / 2;
            ui_draw_set_color(4);
            draw_lobby_text(x, e[2].y, 2, nm);
            ui_draw_set_color(0);
            x += (s16)(e[2].size / 2 * (s32)strlen(nm));
            draw_lobby_text(x, e[2].y, 2, e[2].text);
            sprintf(buf, D_005F2B28, nm, e[3].text);
            x = 320 - e[3].size / 2 * len / 2;
            ui_draw_set_color(4);
            draw_lobby_text(x, e[3].y, 2, nm);
            ui_draw_set_color(0);
            x += (s16)(e[3].size / 2 * (s32)strlen(nm));
            draw_lobby_text(x, e[3].y, 2, e[3].text);
            break;
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
            /* Boxes 0xA6 to 0xAA: the "ID: <id>  HN: <handle>" line alone. */
            ui_draw_set_size(e[1].size);
            if (D_0062F142[0] != 0) {
                sprintf(buf, D_005F2B18, *D_005DE248[0], D_0062F13A, *D_005DE24C[0], D_0062F142);
            } else {
                sprintf(buf, D_005F2B28, *D_005DE248[0], D_0062F13A);
            }
            len = strlen(buf);
            x = 320 - e[1].size / 2 * len / 2;
            ui_draw_set_color(0x12);
            draw_lobby_text(x, e[1].y, 2, *D_005DE248[0]);
            x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DE248[0]));
            ui_draw_set_color(0x10);
            draw_lobby_text(x, e[1].y, 2, D_0062F13A);
            len = e[1].size / 2;
            x += (s16)(len * (s32)strlen(D_0062F13A) + 18);
            if (D_0062F142[0] != 0) {
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DE24C[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DE24C[0]));
                ui_draw_set_color(0x11);
                draw_lobby_text(x, e[1].y, 2, D_0062F142);
            }
            break;
        }
        break;
    case 2:
        /* Step 2: free the widget. */
        release_overlay_callback_record(w);
        break;
    }
}

/* A text this file uses. */
char D_005F2A18[] = "%s %s";
