// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > mark_room_seen_f2.c */
/* How File 2 marks a room on the map. */

#include "common.h"
#include "mark_room_seen_f2.h"

/* Marks a room as seen on the map, with everything that belongs to its parts.
   File 2 only. */
void mark_room_seen(s32 room) {
    s32 parts[16];
    s32 i;
    s32 k;
    MarkerEntry *f;
    s32 used;
    MarkerGroup *g;
    MapData *t;
    s32 h;
    s32 part;
    s32 j;
    s32 n;

    reload_map_if_loaded();
    used = 0;
    t = &gMapData;
    if (gMapData.buf != NULL) {
        t->seen[room] = 1;
        for (i = 15; i >= 0; i--) {
            parts[i] = -1;
        }
        list_room_map_parts(room, parts);
        for (h = 0; h < 16; h++) {
            if (parts[h] != -1) {
                used++;
            }
        }
        for (k = 0; k < 16; k++) {
            part = parts[k];
            if (part != -1) {
                g = t->groups;
                for (j = 0; j < part; j++) {
                    f = g->entries;
                    g = (MarkerGroup *)(g->count * 8 + (u32)f);
                }
                if (g < t->end) {
                    f = g->entries;
                    n = g->count;
                    if (f != NULL) {
                        j = 0;
                        if (*(s16 *)f != -1) {
                            for (; j < n; j++) {
                                f->marked = 1;
                                f++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (used != 0) {
        return;
    }
}
