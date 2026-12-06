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

/* A command as it arrives. */
typedef struct {
    u16 pl;
    u8 kind;
    u8 len;
    u32 time;
    u16 id;
    u8 x0A;
    u8 x0B;
    u8 data[0xF4];
} AQPKT;    /* 0x100 */

int CngNet_MSG_ReadU16();
int CngNet_MSG_ReadU8();
u32 CngNet_MSG_ReadU32();
int CngNet_MSG_Read();
void *memcpy(void *, const void *, u32);
AQNODE *find_first_inactive_fixed_slot_in_network_channel_pool(AQLIST *l);
s32 compare_two_channel_descriptor_bytes_selected_by_flag_80_candidate(AQUNIT *u, u8 flag);

void AQQuickSortSub(AQNODE **v, int lo, int hi);

void MakePointerList(AQNODE **v, AQLIST *l);

void UpdateAQcommandList(AQLIST *l, AQNODE **v);

void AQQuickSort(AQNODE **v, int n);
void AQSwap(AQNODE **a, AQNODE **b);

void CngNetAQcommandSort(AQLIST *l);

// src: MH1 0x0022F430
/* The first free node of the list's pool, 0 when there is none. */
AQNODE *find_first_inactive_fixed_slot_in_network_channel_pool(AQLIST *l) {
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

/* Reads one received command from m into a free node of the list the mode's top bit picks; 0 when it is full. */
// src: mh1-xbox CngNetAQdataToObj
/* likely: CngNetAQdataToObj (high; mh1-xbox's code) */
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
    if (compare_two_channel_descriptor_bytes_selected_by_flag_80_candidate(w, mode) == 0) {
        return 0;
    }
    n = find_first_inactive_fixed_slot_in_network_channel_pool(l);
    if (n == 0) {
        return 0;
    }
    if (l->count == 0) {
        n->prev = 0;
        l->head = n;
    } else {
        n->prev = l->tail;
        l->tail->next = n;
    }
    l->tail = n;
    n->next = 0;
    p.pl = CngNet_MSG_ReadU16(m);
    p.kind = CngNet_MSG_ReadU8(m);
    len = &p.len;
    *len = CngNet_MSG_ReadU8(m);
    p.time = CngNet_MSG_ReadU32(m);
    p.id = CngNet_MSG_ReadU16(m);
    p.x0A = (CngNet_MSG_ReadU8(m) & 0xFF) | 0x7F;
    p.x0B = CngNet_MSG_ReadU8(m);
    k = *len;
    k = (k % 4 != 0) ? p.len + (4 - k % 4) : k;
    CngNet_MSG_Read(m, p.data, k - 0xC);
    memcpy((u8 *)n + 8, (u8 *)&p + 4, l->esize);
    n->flag = n->flag | 0x20;
    l->count = l->count + 1;
    l->dirty = 1;
    return 1;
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
s32 compare_two_channel_descriptor_bytes_selected_by_flag_80_candidate(AQUNIT *u, u8 flag) {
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

/* Relinks the list in v's order. */
// src: mh1-xbox UpdateAQcommandList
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

void AQQuickSort(AQNODE **v, int n) {
    if (n > 1) {
        AQQuickSortSub(v, 0, n - 1);
    }
}

/* Sorts v[lo..hi] by packet time (quicksort around the middle element). */
// src: mh1-xbox AQQuickSortSub
void AQQuickSortSub(AQNODE **v, int lo, int hi) {
    int i = lo;
    int j = hi;
    u32 pivot = v[(lo + hi) / 2]->time;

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
    if (lo < i - 1) {
        AQQuickSortSub(v, lo, i - 1);
    }
    if (j + 1 < hi) {
        AQQuickSortSub(v, j + 1, hi);
    }
}
