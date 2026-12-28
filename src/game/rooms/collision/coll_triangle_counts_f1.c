// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > rooms > collision > coll_triangle_counts_f1.c */
/* One function of File 1: Coll_TriangleCounts. */

#include "common.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
#include "coll_triangle_counts_f1_decls.h"


/* Coll_TriangleCounts: Coll_ stands for collision.
   Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its
   flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off
   (gCollGrids.unk40[0]), and a kind-1 (door) triangle's switch is shut (with open: or opening).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open) {
    s32 ok;
    s32 i;
    u32 k;
    u32 mask;
    s32 j;

#ifdef VERSION_F2
    if ((u16)want != 0xFFFF) {
        ok = 0;
        for (i = 0; i < 16; i++) {
            if (((u16)want & (1 << i)) && *(u8 *)&t->info == i) {
                ok = 1;
            }
        }
        if (ok == 0) {
            return 0;
        }
    }
#else
    ok = 0;
    if ((u8)want != 0xFFFF) {
        for (i = 0; i < 16; i++) {
            if (((u16)want & (1 << i)) && *(u8 *)&t->info == i) {
                ok = 1;
            }
        }
    }
    if (ok == 0) {
        return 0;
    }
#endif
    if (!((t->info & 0xFFFF0000) & want)) {
        return 0;
    }
    if ((u8)skip != 0xFFFF) {
        for (j = 0, mask = skip & 0xFFFF; j < 16; j++) {
            if ((mask & (1 << j)) && (t->info & 0xFF) == j) {
                return 0;
            }
        }
    }
    if ((t->info & 0xFFFF0000) & skip) {
        return 0;
    }
    if ((t->info & 0xFFFF0000) & gCollGrids.unk40[0]) {
        return 0;
    }
    if ((t->info & 0xFF) == 1) {
        k = (((t->info & 0xFFFF0000) >> 16) & 0xF00) >> 8;
        if (open != 0 && D_004747C0[k][0x14] != 2) {
            return 1;
        }
        if (D_004747C0[k][1] == 2) {
            if (!(((t->info & 0xFFFF0000) >> 16) & 0x40)) {
                return 0;
            }
        }
    }
    return 1;
}
