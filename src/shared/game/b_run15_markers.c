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
} MarkerTable;

extern MarkerTable D_00720990[];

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
