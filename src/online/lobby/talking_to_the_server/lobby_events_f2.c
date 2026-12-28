/* FILE 2 ONLY | online > lobby > talking to the server > lobby_events_f2.c */
/* NETWK.BIN, File 2: what the game does when the lobby server sends news without being asked (a pushed event): a chat
   line, a message from another player, or a player leaving the room. The login (LobbyLogin_RunStep) sets each one up as
   the handler for its event; each stands alone.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "options.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "sce.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_talking_to_the_server_f2_decls.h"
#include "lobby_events_f2_decls.h"

/* the front-end work seen from room i * 0x3A8 on: one of the four rooms it lists */
typedef struct {
    u8 unk0[F2_WEST(0x2E6C, 0x309C)];
    char id[8];                     /* 0x2E6C */
    char name[0x14];                /* 0x2E74 */
    u8 data[0xF0];                  /* 0x2E88 */
} F2RoomAt;
#define F2_ROOM(i) ((F2RoomAt *)(gNetFront + (i) * 0x3A8))

void cnLBS_Get_RoomLeaveUser(char *);

/* a received message as cnLBS_Get_RecvMessage fills it */
typedef struct {
    char id[8];                     /* 0x00 */
    char name[0x14];                /* 0x08 */
    char text[0x80];                /* 0x1C */
} F2Recv; /* 0x9C */

s32 find_first_name_row(u8 *, s32, char *);

/* a chat line as cnLBS_Get_ChatMessage fills it */
typedef struct {
    char id[8];                     /* 0x000 */
    char name[0x14];                /* 0x008 */
    char text[0x100];               /* 0x01C */
    u8 kind;                        /* 0x11C: 4 is a room's line */
    u8 unk11D;
    u8 unk11E;
    u8 unk11F;
} F2Chat;

void cnLBS_Get_ChatMessage(F2Chat *);

/* Hears event 5: a chat line came from the server. Adds it to the chat log on screen (ChatLog_AddMessage), unless it
   does not belong there. A line of kind 0 is always shown. On front end screen 4 (a room's screen) only a room's line
   (kind 4) from one of the four players listed is shown; on the other screens a room's line is left out. Runs when that
   news arrives, any time after the login (LobbyLogin_RunStep sets it to hear event 5).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Chat_ShowPushedLine(NetResult res) {
    F2Chat m;
    s32 i;
    s32 kind;

    cnLBS_Get_ChatMessage(&m);
    kind = m.kind;
#if defined(NETFRONT_REGIONAL)
    if (kind != 0) {
        /* the US and PAL discs: a room's line (4) in the room, a line of kind 0xC on screen 0xC, both only from a
           member of the room; any line but a room's on screens 2 and 0xE; nothing elsewhere */
        s32 mode = gNetFront[0];
        char *name;

        if (mode == 4) {
            if ((u8)kind != 4) {
                return;
            }
        members:
            for (i = 0, name = m.name; i < 4; i++) {
                if (F2_ROOM(i)->id[0] != 0 && strcmp(F2_ROOM(i)->name, name) == 0) {
                    goto show;
                }
            }
            return;
        } else if (mode == 0xC) {
            if ((u8)kind == 0xC) {
                goto members;
            }
            return;
        } else if (mode == 2 || mode == 0xE) {
            if ((u8)kind == 4) {
                return;
            }
        } else {
            return;
        }
    }
#else
    if (kind != 0) {
        /* In a room: only a room's line from a listed player. */
        if (gNetFront[0] == 4) {
            if ((u8)kind != 4) {
                return;
            }
            for (i = 0; i < 4; i++) {
                if (F2_ROOM(i)->id[0] != 0 && strcmp(F2_ROOM(i)->id, m.id) == 0) {
                    goto show;
                }
            }
            return;
        } else if ((u8)kind == 4) {
            /* Elsewhere: a room's line is not shown. */
            return;
        }
    }
#endif
show:
    ChatLog_AddMessage(m.id, m.name, m.text, m.kind, m.unk11D, m.unk11E, m.unk11F);
}

/* Hears event 3: a message (mail) came from another player. Unless the sender is on the block list (D_008B5440, up to
   30 ids), moves the kept messages down one place (8 at most), puts the new one first, sets four marks on it (one a
   slide-in offset of -32; what the others mark is not known yet) and plays the arrival sound. The player adds a sender
   to the block list after a yes/no question (add_name_to_first_free_slot, from name_entry_f2.c). Runs when that news
   arrives, any time after the login (LobbyLogin_RunStep sets it to hear event 3).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054CAC0(NetResult res) {
    F2Recv m;
    s32 j;
    s32 i;

    memset(&m, 0, sizeof(m));
    cnLBS_Get_RecvMessage(m.id, m.name, m.text);
    /* Not a blocked sender: move the kept messages down one. */
    if (find_first_name_row(D_008B5440, 0x1E, F2_WEST(m.id, m.name)) == -1) {
        for (j = 6, i = 7; i > 0; i--, j--) {
            ((NetF2Work *)gNetFront)->line[i] = ((NetF2Work *)gNetFront)->line[j];
        }
        /* The new message goes first: sender's id, name and text, marked new; one more message (8 at most), and a
           sound. */
        strncpy(D_0062EBB4 + 1, m.id, 8);
        strncpy(D_0062E7C3, m.name, 0x10);
        strncpy(D_0062E7D7, m.text, 0x80);
        D_0062EBB4[0] = 1;
        D_0062E7B8[0] = -0x20;
        D_0062E7B7[0] = 1;
        D_0062E7B9[0] = 1;
        D_0062EBB0[0]++;
        if (D_0062EBB0[0] > 8) {
            D_0062EBB0[0] = 8;
        }
        request_bank12_sound_by_event(3);
    }
}

/* Hears event 0x20: a player left the room. On front end screens 4 and 0xE (the room's screens), takes them out of the
   four member places and moves the rest up, clearing the last place. On screen 0xE, when this console made the room, it
   also sends the server the room's setting again (0x20000 when this console loads the game from the hard disk, else
   0x10000). Runs when that news arrives (LobbyLogin_RunStep sets it to hear event 0x20).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMembers_DropLeaver(NetResult res) {
    char id[272 + F2_WEST(0, 0x10)];
    s32 i;
    s32 j;
    u32 flags;
#if defined(NETFRONT_REGIONAL)
    u16 host = 0;                   /* the leaver's host mark (US and PAL) */
#endif

    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(id);
        /* Find the player who left and clear their place. */
        for (i = 0; i < 4; i++) {
#if defined(NETFRONT_REGIONAL)
            NetMiniData *d;
#endif
            F2RoomAt *r = F2_ROOM(i);

            if (strcmp(r->id, id) == 0) {
#if defined(NETFRONT_REGIONAL)
                d = (NetMiniData *)r->data;
                host = d->unkD0;
                memset(r->id, 0, NETF2_ID_LEN);
                memset(r->name, 0, 0x10);
                memset(d, 0, 0xF0);
#else
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
#endif
                break;
            }
        }
        /* Move the players after them up one place; the last place is cleared. */
        for (j = i + 1; i < 4; i++, j++) {
            F2RoomAt *from = F2_ROOM(j);
            F2RoomAt *to = F2_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
#if defined(NETFRONT_REGIONAL)
        /* when the host leaves a room that is not ours, the US and PAL discs put up the message screen */
        if (D_0062EB7E[0] == 0 && host != 0) {
            extern char D_us_0063BFF0[];

            gNetFront[0x45D] = 1;
            memset(&gNetFront[0x5EC], 0, 0x300);
            strcpy((char *)&gNetFront[0x5EC], D_us_0063BFF0);
            return;
        }
#endif
        /* The room's maker on screen 0xE: send the room's setting again. */
        flags = 0;
        if (gNetFront[0] == 0xE && D_0062EB7E[0] != 0) {
            flags |= gOptions.unk10[1] == 2 ? 0x20000 : 0x10000;
            cnLBS_Set_RoomProperty(flags, 0);
        }
    }
}

/* Hears event 0x25, the server's news that a player left the annex, while front end screen 0xC (File 2's room screen)
   is up: takes them out of the four member places, and out of the four 2,080-byte member records of the screen's work
   memory, moving the rest up and clearing the last. The player sees the member go from the list. Runs when that news
   arrives (LobbyLogin_RunStep sets it to hear event 0x25).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMember_Leave(NetResult res) {
    char id[272 + F2_WEST(0, 0x10)];
#if defined(NETFRONT_REGIONAL)
    char name[16];                /* the US and PAL discs find the player's record by name */
#endif
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;

    if (gNetFront[0] == 0xC) {
        cnLBS_Get_RoomLeaveUser(id);
        /* Find the player who left and clear their place. */
        for (i = 0; i < 4; i++) {
            F2RoomAt *r = F2_ROOM(i);

            if (strcmp(r->id, id) == 0) {
#if defined(NETFRONT_REGIONAL)
                strncpy(name, r->name, 0x10);
#endif
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        /* Move the players after them up one place; the last place is cleared. */
        for (j = i + 1; i < 4; i++, j++) {
            F2RoomAt *from = F2_ROOM(j);
            F2RoomAt *to = F2_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        /* The same for the member records: clear the leaver's, move the rest up, clear the last. */
        p = (u8 *)(gScreenWorkMem[0] + F2_WEST(0xC3048, 0xC90D8));
        for (i = 0; i < 4; i++, p += F2_WEST(0x820, 0x830)) {
            if (strcmp((char *)p + 4, F2_WEST(id, name)) == 0) {
                memset(p, 0, F2_WEST(0x820, 0x830));
                break;
            }
        }
        q = p + F2_WEST(0x820, 0x830);
        for (j = i + 1; i < 4; i++, j++, p += F2_WEST(0x820, 0x830), q += F2_WEST(0x820, 0x830)) {
            memcpy(p, q, F2_WEST(0x820, 0x830));
        }
        memset((u8 *)(gScreenWorkMem[0] + F2_WEST(0xC3048, 0xC90D8)) + 0x1860, 0, F2_WEST(0x820, 0x830));
    }
}
