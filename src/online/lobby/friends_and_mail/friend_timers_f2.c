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
   timer; when it runs out, that friend is asked about again (an answer sets it to 5,400 frames: 3 minutes). This
   clears the 50 timers and the note of which friend to ask about next (gFriendCheckId), then switches a timer on for
   each friend in the list, noting the friend's 8-letter id. A new timer holds no time, so every friend is asked
   about soon. Runs when File 2's front end is set up for the lobby (FrontEnd_Setup) and when found friends are
   merged into the list (FriendList_MergeFound).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void FriendTimers_Fill(void) {
    s32 i, n;

    /* Clear the timers and the next-friend note (the 8-letter id and the friend's place: 12 bytes). */
    memset(gFriendTimers, 0, sizeof(gFriendTimers));
    memset(gFriendCheckId, 0, 0xC);
    /* One timer for each friend, holding the friend's id. */
    n = count_nonempty_names(tmp_friend_data, 0x32);
    for (i = 0; i < n; i++) {
        gFriendTimers[i].on = 1;
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        /* by name on the US and PAL discs */
        memcpy(&gFriendTimers[i], ((NetF2Friend *)tmp_friend_data)[i].name, 0x10);
#else
        memcpy(&gFriendTimers[i], ((NetF2Friend *)tmp_friend_data)[i].id, 8);
#endif
    }
}

/* FriendTimers_Find: finds a friend in a list of 50 entries by id. In: entry, the list (12 bytes an entry, the id
   first); name, the 8-letter id. Out: the entry's number; -1 when it is not there.
   Called when the friends' marks are updated or their timers filled.
   Name: worked out from what it does.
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

/* FriendTimers_CountDown: counts every running friend timer down by one frame (the game runs 30 frames a second).
   Runs every frame of the lobby's front end (FrontEnd_RunFrame).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FriendTimers_CountDown(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (gFriendTimers[i].on != 0 && gFriendTimers[i].frames > 0) {
            gFriendTimers[i].frames--;
        }
    }
}

/* FriendCheck_SetNext: notes which friend the server is to be asked about next (gFriendCheckId, gFriendCheckSlot),
   and raises the mark that a question is waiting (gFriendCheckWaiting), so the asking job (FriendCheck_Run) sends
   it. In: id, the friend's id; slot, the friend's place in the list.
   Called while the friend picker is up, when a friend's place needs asking again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FriendCheck_SetNext(void *id, s32 slot) {
    memcpy(gFriendCheckId, id, 8);
    gFriendCheckSlot[0] = (s16) ((s8) (slot));
    gFriendCheckWaiting[0] = 1;
}

/* FriendCheck_Reset: puts the "ask about a friend" job (FriendCheck_Run, message_dialogs_f2.c) back to its first
   step, by clearing its 12 bytes of state (gFriendCheckJob, its step and its timer among them).
   Called when the friends page or a recipient's friend list opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FriendCheck_Reset(void) {
    memset(gFriendCheckJob, 0, 0xC);
}
