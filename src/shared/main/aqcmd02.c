/* Online packet queue: executing the received commands and sorting them by time.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/aqcmd02.c. */
#include "mh1/types.h"

typedef struct AQNODE {
    struct AQNODE *prev;    /* 0x00 */
    struct AQNODE *next;    /* 0x04 */
    u32 time;               /* 0x08 packet time (sort key) */
    u8 x0C[3];
    u8 flag;                /* 0x0F bit 0x20: node in use */
} AQNODE;

typedef struct AQLIST {
    AQNODE *head;           /* 0x00 */
    AQNODE *tail;           /* 0x04 */
    u8 count;               /* 0x08 */
    u8 max;                 /* 0x09 nodes in the pool */
    u8 esize;               /* 0x0A node size minus 8 */
    u8 dirty;               /* 0x0B list needs sorting */
    u8 *base;               /* 0x0C node pool */
} AQLIST;

typedef struct AQUNIT {
    u8 x00[8];
    AQLIST a;               /* 0x08 */
    AQLIST b;               /* 0x18 */
} AQUNIT;

void AQQuickSortSub(AQNODE **v, int lo, int hi);

void MakePointerList(AQNODE **v, AQLIST *l);

void UpdateAQcommandList(AQLIST *l, AQNODE **v);

void AQQuickSort(AQNODE **v, int n);

void CngNetAQcommandSort(AQLIST *l);

// src: MH1 0x0022F430
/* The first free node of the list's pool, 0 when there is none. */
AQNODE *func_001C7A50(AQLIST *l) {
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
    if (l->dirty != 0) {
        CngNetAQcommandSort(l);
        l->dirty = 0;
    }
    n = l->head;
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

// src: MH1 0x0022F4F0
/* 1 while the list the packet's top flag bit picks has room. */
s32 func_001C7A10(AQUNIT *u, u8 flag) {
    AQLIST *l = (flag & 0x80) ? &u->b : &u->a;

    if (l->count < l->max) {
        return 1;
    }
    return 0;
}

void CngNetAQcommandSort(AQLIST *l) {
    AQNODE *v[0x100];

    MakePointerList(v, l);
    AQQuickSort(v, l->count);
    UpdateAQcommandList(l, v);
}

// src: MH1 0x0022F620
/* The list's nodes in order, into v. */
void MakePointerList(AQNODE **v, AQLIST *l) {
    int i = 0;
    AQNODE *n;

    for (n = l->head; n != 0; n = n->next) {
        v[i++] = n;
    }
}

void AQQuickSort(AQNODE **v, int n) {
    if (n > 1) {
        AQQuickSortSub(v, 0, n - 1);
    }
}
