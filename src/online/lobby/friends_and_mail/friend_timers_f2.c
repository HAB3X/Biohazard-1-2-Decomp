/* FILE 2 ONLY | online > lobby > friends and mail > friend_timers_f2.c */
/* NETWK.BIN, File 2: the friends' status re-check: the timers, counting them down, and picking the next friend to ask
   about.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "friend_timers_f2_decls.h"

s32 count_nonempty_names(u8 *, s32);
s32 strncmp(const char *, const char *, u32);

/* FriendTimers_Fill: starts the timers that keep the friend list up to date.

   The lobby asks the server now and then what each friend is doing (offline, in a lobby, playing). Each friend has a
   timer; when it runs out, that friend is asked about again. This clears the 50 timers and switches one on for each
   friend in the list, noting the friend's 8-letter id.

   Games: File 2 only.
   Versions: Japanese. */
void FriendTimers_Fill(void) {
    s32 i, n;

    memset(f2_D_006AE420, 0, sizeof(f2_D_006AE420));
    memset(D_006AE410, 0, 0xC);
    n = count_nonempty_names(tmp_friend_data, 0x32);
    for (i = 0; i < n; i++) {
        f2_D_006AE420[i].on = 1;
        memcpy(&f2_D_006AE420[i], ((NetF2Friend *)tmp_friend_data)[i].id, 8);
    }
}

/* FriendTimers_Find: finds a friend in a list of 50 entries by id. In: entry, the list (12 bytes an entry, the id
   first); name, the 8-letter id. Out: the entry's number; -1 when it is not there.
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendTimers_Find(char (*entry)[12], char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (entry[i][0] != 0 && strncmp(entry[i], name, 8) == 0) {
            return i;
        }
    }
    return -1;
}

/* FriendTimers_CountDown: counts every running friend timer down by one frame.
   Games: File 2 only.
   Versions: Japanese. */
void FriendTimers_CountDown(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (f2_D_006AE420[i].on != 0 && f2_D_006AE420[i].frames > 0) {
            f2_D_006AE420[i].frames--;
        }
    }
}

/* FriendCheck_SetNext: notes which friend the server is to be asked about next, and raises the mark that a question
   is waiting. In: id, the friend's id; slot, the friend's place in the list.
   Games: File 2 only.
   Versions: Japanese. */
void FriendCheck_SetNext(void *id, s32 slot) {
    memcpy(D_006AE410, id, 8);
    D_006AE418[0] = (s16) ((s8) (slot));
    f2_D_0062E23F[0] = 1;
}

/* FriendCheck_Reset: puts the "ask about a friend" job back to its start.
   Games: File 2 only.
   Versions: Japanese. */
void FriendCheck_Reset(void) {
    memset(D_006AE400, 0, 0xC);
}
