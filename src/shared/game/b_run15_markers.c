/* GAME.BIN: the marker record table of the map screen (both games). */

#include "common.h"
#include "ver.h"

/* One marker entry (8 bytes); the map screen shows it once marked. */
typedef struct {
    u8 pad0[6];
    u8 marked; /* 0x06 */
    u8 pad7;
} MarkerEntry;

/* A group of marker entries: the number of entries and then the entries themselves. */
typedef struct {
    s32 count;
    MarkerEntry entries[1];
} MarkerGroup;

/* The loaded marker records: where the groups start and end. */
typedef struct {
    s32 loaded;
    MarkerGroup *end;    /* 0x04 */
    MarkerGroup *groups; /* 0x08 */
    u8 padC[0x0C];
    u8 *admitted;        /* 0x18 */
} MarkerTable;

extern MarkerTable D_00720990[];
extern void func_006AB4B0(void);
extern void func_006A7BE0(s32 room, s32 *groups);

/* Finds the index-th marker group. With countOut it returns the group's entries and stores how many there are;
   without, it marks every entry of the group and returns NULL. */
void *select_marker_group(s32 index, s32 *countOut) {
    s32 count;
    s32 i;
    MarkerTable *tab = D_00720990;
    MarkerGroup *g;
    MarkerEntry *e;
    s32 j;

    if (countOut != NULL) {
        *countOut = 0;
    }
    if (tab->loaded == 0) {
        return NULL;
    }
    g = tab->groups;
    for (i = 0; i < index; i++) {
        e = g->entries;
        g = (MarkerGroup *)(e + g->count);
    }
    if (g >= tab->end) {
        return NULL;
    }
    count = g->count;
    e = g->entries;
    if (e == NULL) {
        return NULL;
    }
    if (countOut != NULL) {
        *countOut = count;
        return e;
    }
    for (j = 0; j < count; j++) {
        e->marked = 1;
        e++;
    }
    return NULL;
}

/* Admits the map room and marks every entry of the marker groups its door records point to. */
s32 admit_map_room_and_mark_its_door_record_groups_candidate(s32 room);
#ifdef NON_MATCHING   /* same 89 instructions; 52 words differ only in register choice: the loop counters and temporaries sit in other registers (a0/v0 instead of a1/v1) and the zero of the count starts in another slot */
s32 admit_map_room_and_mark_its_door_record_groups_candidate(s32 room) {
    s32 groups[16];
    s32 i;
    s32 used;
    s32 j;
    s32 idx;
    MarkerGroup *g;
    MarkerEntry *e;
    s32 k;
    MarkerTable *tab;

    func_006AB4B0();
    tab = D_00720990;
    used = 0;
    if (D_00720990[0].loaded != 0) {
        tab->admitted[room] = 1;
        for (i = 15; i >= 0; i--) {
            groups[i] = -1;
        }
        func_006A7BE0(room, groups);
        for (i = 0; i < 16; i++) {
            if (groups[i] != -1) {
                used++;
            }
        }
        for (k = 0; k < 16; k++) {
            idx = groups[k];
            if (idx != -1) {
                g = tab->groups;
                for (j = 0; j < idx; j++) {
                    g = (MarkerGroup *)(g->entries + g->count);
                }
                if (g < tab->end) {
                    e = g->entries;
                    if (e != NULL && *(s16 *)e != -1) {
                        for (j = 0; j < g->count; j++) {
                            e->marked = 1;
                            e++;
                        }
                    }
                }
            }
        }
    }
    return used;
}
#endif
