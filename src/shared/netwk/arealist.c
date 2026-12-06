/* NETWK.BIN: the room search screen's area list: the cursor of each list and the range it may move in. */
#include "common.h"
#include "mh1/types.h"

/* One list of the table D_005FFF40 (0x14A8 bytes each, 0x20 of them; D_005FFF94 says how many are in use). */
typedef struct {
    u8 row;                         /* 0x0: the list it narrows */
    u8 lo;                          /* 0x1 */
    u8 hi;                          /* 0x2 */
} NetAreaLink;

typedef struct {
    u8 unk0[0x97];
    u8 count;                       /* 0x97: how many entries */
    u8 enabled;                     /* 0x98: the cursor can move */
    u8 unk99;
    u8 cur;                         /* 0x9A: the cursor */
    u8 lo;                          /* 0x9B: the first entry it may take */
    u8 hi;                          /* 0x9C: the last */
    u8 unk9D[0x8DD - 0x9D];
    u8 linkCount[0x20];             /* 0x8DD: per cursor place, how many links */
    NetAreaLink link[0x1F][0x20];   /* 0x8FD: per cursor place, its links */
    u8 unk14AD[0x14A8 - 0x8FD - 0x1F * 0x60];
} NetAreaList;

extern NetAreaList D_005FFF40[];
extern u8 D_005FFF94[];
extern u8 D_005FFFD8[], D_005FFFDA[], D_005FFFDB[], D_005FFFDC[];

s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

#ifdef NON_MATCHING   /* the temporaries take other registers */
/* Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the
   lists it links to. */
void arealist_recompute_cursor_bounds(void) {
    s32 i;
    s32 j;
    s32 k;
    u8 last;
    u8 cnt;
    u8 lo;
    u8 hi;
    NetAreaList *a;
    NetAreaList *b;
    NetAreaLink *l;
    u8 *p;

    for (i = 0; i < 0x20; i++) {
        a = &D_005FFF40[i];
        a->lo = 0;
        last = a->count - 1;
        if ((s8)last < 0) {
            last = 0;
        }
        a->hi = last;
    }
    for (j = 0; j < D_005FFF94[0]; j++) {
        a = &D_005FFF40[j];
        cnt = a->linkCount[a->cur];
        if (cnt != 0) {
            l = a->link[a->cur];
            for (k = 0; k < cnt; k++) {
                lo = l[k].lo;
                hi = l[k].hi;
                b = &D_005FFF40[l[k].row];
                b->lo = lo;
                b->hi = hi;
                p = &b->cur;
                if (*p < lo) {
                    *p = lo;
                } else if (hi < *p) {
                    *p = hi;
                }
            }
        }
    }
}

#endif

void arealist_recompute_cursor_bounds(void);

#ifdef NON_MATCHING   /* the offset and the addresses take other registers */
/* Moves the cursor of list n one place left or right, keeping it between its range's ends. */
void arealist_cursor_move(u8 n) {
    s32 off = n * 0x14A8;
    u8 *enabled = D_005FFFD8 + off;
    u8 *cur = D_005FFFDA + off;
    u8 *lo = D_005FFFDB + off;
    u8 *hi = D_005FFFDC + off;
    u8 hiv = *hi;
    u8 c = *cur;
    u8 lov = *lo;

    if (*enabled != 0) {
        if (input_pressed(0x40004) != 0) {
            c--;
            if ((s8)c < lov) {
                c = hiv;
            }
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        } else if (input_pressed(0x80008) != 0) {
            c++;
            if (hiv < (s8)c) {
                c = lov;
            }
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    }
    *cur = c;
    arealist_recompute_cursor_bounds();
}
#endif
