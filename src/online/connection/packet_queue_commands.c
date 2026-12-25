/* BOTH GAMES | online > connection > packet_queue_commands.c */
/* The online game's queue of received commands (a command is one message from another player's console, such as "this
   zombie was hit"): storing each one as it arrives, putting them in order of their time stamps, and handing out the
   next one that is due. Each command sits in a node, a slot in a fixed pool that also holds links to the node before
   and after it, so the commands form a chain (a linked list). There are two lists, a and b; bit 7 of a mode or flag
   byte picks b.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/aqcmd02.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/aqcmd.h"
#include "collection_f2.h"
#include "online_connection_decls.h"

AQNODE *AQGetFreeNode(AQLIST *l);
s32 AQListHasRoom(AQUNIT *u, u8 flag);

void CngNetAQcommandSort(AQLIST *l);
void MakePointerList(AQNODE **v, AQLIST *l);
void UpdateAQcommandList(AQLIST *l, AQNODE **v);
void AQQuickSort(AQNODE **v, int n);
void AQQuickSortSub(AQNODE **v, int lo, int hi);

/* AQGetFreeNode: AQ stands for online packet queue.
   AQGetFreeNode (AQ: the message queue between consoles). The queue keeps the commands that come in from the other
   consoles in a fixed store of places ("nodes"), each holding one command and links to the commands before and after it
   in the list (a chain). This answers the first free place in the store (0 when all are in use; a place's mark 0x20
   says it is in use). Each place takes the command's size (esize) plus 8 bytes: the two links, then the command from
   its time stamp on. CngNetAQdataToObj asks it for each command that arrives from another player in an online game.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: no MH1 symbol; named for what it does
AQNODE *AQGetFreeNode(AQLIST *l) {
    u8 *p = l->base;
    int i;
    int n = l->max;

    for (i = 0; i < n; i++) {
        if (!(((AQNODE *)p)->flag & 0x20)) {
            return (AQNODE *)p;
        }
        p += l->esize;
        p += 8;
    }
    return 0;
}

/* Reads one received command from the message m and puts it at the end of one of the queue's two lists of received
   commands: the first, or the second when mode has its top mark set (0x80). Answers 1, or 0 when the list is full. The
   online game runs it for each command in a block of data (a packet) from another console (CngNetAQDataTrans2Work).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F2A0
int CngNetAQdataToObj(AQUNIT *w, void *m, u8 mode) {
    AQNODE *n;
    AQLIST *l;
    AQPKT p;
    u8 *len;
    int k;

    if (mode & 0x80) {
        l = &w->b;
    } else {
        l = &w->a;
    }
    /* Refuse when the list is full or has no free place. */
    if (AQListHasRoom(w, mode) == 0) {
        return 0;
    }
    n = AQGetFreeNode(l);
    if (n == 0) {
        return 0;
    }
    /* Add the place at the end of the list: the old last one links on to it. */
    if (l->count == 0) {
        n->prev = 0;
        l->head = n;
    } else {
        n->prev = l->tail;
        l->tail->next = n;
    }
    l->tail = n;
    n->next = 0;
    /* Read the command's heading (player, kind, length, time stamp, id, a byte at 0x0A, flags), then its body,
       rounded up to 4 bytes. The byte at 0x0A is always made 0x7F or 0xFF (its top bit kept, the other seven set);
       what it marks is not known yet. */
    p.pl = CngNet_MSG_ReadU16(m);
    p.kind = CngNet_MSG_ReadU8(m);
    len = &p.len;
    *len = CngNet_MSG_ReadU8(m);
    p.time = CngNet_MSG_ReadU32(m);
    p.id = CngNet_MSG_ReadU16(m);
    p.x0A = (CngNet_MSG_ReadU8(m) & 0xFF) | 0x7F;
    p.flags = CngNet_MSG_ReadU8(m);
    k = *len;
    k = (k % 4 != 0) ? p.len + (4 - k % 4) : k;
    CngNet_MSG_Read(m, p.data, k - AQPKT_HEAD_SIZE);
    /* Copy it into the node, mark the node in use and the list as needing a sort. */
    memcpy((u8 *)n + 8, (u8 *)&p + 4, l->esize);   /* from p.time on, after the node's prev and next */
    n->flag = n->flag | 0x20;
    l->count = l->count + 1;
    l->dirty = 1;
    return 1;
}

/* Takes the next command that is due from the first list of received commands, or the second when mode has its top mark
   set (0x80), and answers it (0 when none is due by now: its time stamp is later than now). The list is first sorted by
   time stamp when a command came since the last sort. The answer points at the command's time stamp; the command's own
   data starts 8 bytes after it. The online game asks it each frame for the other players' commands to carry out
   (get_next_received_command).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F430
u8 *CngNetAQcommandExec(AQUNIT *w, u8 mode, u32 now) {
    AQLIST *l;
    AQNODE *n;

    if (mode & 0x80) {
        l = &w->b;
    } else {
        l = &w->a;
    }
    if (l->count == 0) {
        return 0;
    }
    /* Sort the list when new commands came in. */
    if (l->dirty != 0) {
        CngNetAQcommandSort(l);
        l->dirty = 0;
    }
    n = l->head;
    /* The earliest is due: unlink it, free its node and hand it over. */
    if (n->time <= now) {
        l->head = n->next;
        n->prev = 0;
        n->next = 0;
        n->flag = n->flag & 0xDF;
        l->count = l->count - 1;
        return (u8 *)n + 8;
    }
    return 0;
}

/* AQListHasRoom: AQ stands for online packet queue.
   AQListHasRoom (AQ: the message queue between consoles). Answers 1 while the list of received commands that flag picks
   (the first, or the second when its top mark 0x80 is set) has room for another command, else 0. CngNetAQdataToObj asks
   it before it stores each command that arrives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: no MH1 symbol; named for what it does
s32 AQListHasRoom(AQUNIT *u, u8 flag) {
    AQLIST *l = (flag & 0x80) ? &u->b : &u->a;

    if (l->count < l->max) {
        return 1;
    }
    return 0;
}

/* Puts a list of received commands in order of time stamp, earliest first: makes a plain list of its places (at most
   256), sorts that and links the places again in the new order. CngNetAQcommandExec calls it only when a new command
   has come in since the last sort, before it hands out the next command due.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F4F0
void CngNetAQcommandSort(AQLIST *l) {
    AQNODE *v[256];

    MakePointerList(v, l);
    AQQuickSort(v, l->count);
    UpdateAQcommandList(l, v);
}

/* Copies the places of a list of received commands, from first to last, into the plain list v, for the sort. Called by
   CngNetAQcommandSort.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F540
void MakePointerList(AQNODE **v, AQLIST *l) {
    int i = 0;
    AQNODE *n;

    for (n = l->head; n != 0; n = n->next) {
        v[i++] = n;
    }
}

/* Links the places of a list of received commands again in v's sorted order: the first in v becomes the list's first,
   the last its last, and each is linked to the ones before and after it. Called by CngNetAQcommandSort.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F580
void UpdateAQcommandList(AQLIST *l, AQNODE **v) {
    int i;
    AQNODE *n;

    l->head = v[0];
    l->tail = v[l->count - 1];
    for (i = 0; i < l->count; i++) {
        n = v[i];
        if (i - 1 < 0) {
            n->prev = 0;
        } else {
            n->prev = v[i - 1];
        }
        if (i + 1 < l->count) {
            n->next = v[i + 1];
        } else {
            n->next = 0;
        }
    }
}

/* AQQuickSort: AQ stands for online packet queue.
   AQQuickSort (AQ: the message queue between consoles). Sorts n received commands by time stamp, earliest first (a
   quick sort: split the list around a middle value, then sort each side the same way). Nothing to do for fewer than 2.
   Called by CngNetAQcommandSort.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F620
void AQQuickSort(AQNODE **v, int n) {
    if (n > 1) {
        AQQuickSortSub(v, 0, n - 1);
    }
}

/* Sorts the part of the list from place lo to place hi by time stamp, around the time of the command in the middle:
   moves the earlier ones to the front and the later ones to the back, then sorts each side the same way. Called by
   AQQuickSort, and by itself for each side.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F650
void AQQuickSortSub(AQNODE **v, int lo, int hi) {
    int i = lo;
    int j = hi;
    u32 pivot = v[(lo + hi) / 2]->time;

    /* Walk in from both ends, swapping each pair that is on the wrong side of the middle time. */
    for (;;) {
        while (v[i]->time < pivot) {
            i++;
        }
        while (v[j]->time > pivot) {
            j--;
        }
        if (i < j) {
            AQSwap(&v[i], &v[j]);
            i++;
            j--;
            continue;
        }
        break;
    }
    /* Sort the front side, then the back side, when they hold more than one command. */
    if (lo < i - 1) {
        AQQuickSortSub(v, lo, i - 1);
    }
    if (j + 1 < hi) {
        AQQuickSortSub(v, j + 1, hi);
    }
}
