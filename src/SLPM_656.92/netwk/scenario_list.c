/* NETWK.BIN, File 2: the scenario list screen's entry choice. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

/* one entry of the list the cursor walks: 4 bytes from 0x1A of the front work */
typedef struct {
    s8 kind;                        /* 0x0 */
    s8 unk1;
    u8 id;                          /* 0x2 */
    s8 unk3;
} F2ListEntry;
typedef struct {
    u8 unk0[0x1A];
    F2ListEntry e[1];               /* 0x1A */
} F2ListView;

#ifdef NON_MATCHING   /* 9 instructions differ: the original has one block for the four "found" returns, before the loop's step */
/* 1 when one of the four listed rooms holds the entry idx: the same kind and id, where the kinds differ by the
   entry with id 6 and the room's id 0x5B. */
static s32 func_005A8A80(NetFrontWork *w, s32 idx) {
    NetMiniData *m;
    s32 k;
    s8 *kind;
    u8 *id;

    kind = &((F2ListView *)w)->e[idx].kind;
    id = &((F2ListView *)w)->e[idx].id;
    for (k = 0; k < 4; k++) {
        m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
        if (((NetListedView *)w)->rec[k].name[0] != 0) {
            if (*kind == 0) {
                if (m->kind != 0) {
                    if (*id == 6 && m->id - 1 == 0x5A) {
                        return 1;
                    }
                } else if (m->id == *id) {
                    return 1;
                }
            } else if (m->kind == 0) {
                if (m->id == 6 && *id - 1 == 0x5A) {
                    return 1;
                }
            } else if (m->id == *id) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* 23 instructions differ: the original has one block for the four "found" stores, before the loop's step */
/* 1 when each entry of the list is held by one of the four listed rooms (the test of func_005A8A80 for every entry). */
s32 func_005A88F0(NetFrontWork *w) {
    s32 i;
    s32 k;
    s32 found;
    NetMiniData *m;
    s8 *kind;
    u8 *id;

    i = 0;
    for (;;) {
        kind = &((F2ListView *)w)->e[i].kind;
        id = &((F2ListView *)w)->e[i].id;
        found = 0;
        for (k = 0; k < 4; k++) {
            m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
            if (((NetListedView *)w)->rec[k].name[0] != 0) {
                if (*kind == 0) {
                    if (m->kind != 0) {
                        if (*id == 6 && m->id - 1 == 0x5A) {
                            found = 1;
                        }
                    } else if (m->id == *id) {
                        found = 1;
                    }
                } else if (m->kind == 0) {
                    if (m->id == 6 && *id - 1 == 0x5A) {
                        found = 1;
                    }
                } else if (m->id == *id) {
                    found = 1;
                }
            }
        }
        if (found == 0) {
            return 0;
        }
        i++;
        if (i >= ((NetListView *)w)->count) {
            return 1;
        }
    }
}
#endif
