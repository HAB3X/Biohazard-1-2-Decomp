// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > collision > coll_triangle_counts_f2.c */
/* Which walls of a room File 2 asks for. */

#include "common.h"
#include "coll_triangle_counts_f2.h"

/* Coll_TriangleCounts: Coll_ stands for collision. Tells whether a triangle of the room counts: it is of a kind and
   flag that is wanted and of none to skip, and a door is shut.
   File 2 only. */
s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open) {
    u32 info;
    u32 hi;
    s32 door;
    s32 ok = 0;
    s32 k;

    if ((u16)want != 0xFFFF) {
        for (k = 0; k < 16; k++) {
            if (((u16)want & (1 << k)) && *(u8 *)&t->info == k) {
                ok = 1;
            }
        }
        if (ok == 0) {
            return 0;
        }
    }
    hi = t->info & 0xFFFF0000;
    info = t->info;
    if (!((t->info & 0xFFFF0000) & want)) {
        return 0;
    }
    if ((u8)skip != 0xFFFF) {
        for (k = 0; k < 16; k++) {
            if (((u16)skip & (1 << k)) && (t->info & 0xFF) == k) {
                return 0;
            }
        }
    }
    if (hi & skip) {
        return 0;
    }
    if (hi & gCollGrids.offFlags[0]) {
        return 0;
    }
    if ((info & 0xFF) == 1) {
        door = ((hi >> 16) & 0xF00) >> 8;
        if (open != 0 && D_004747C0[door][0x14] != 2) {
            return 1;
        }
        if (D_004747C0[door][1] == 2) {
            if (!((hi >> 16) & 0x40)) {
                return 0;
            }
        }
    }
    return 1;
}
