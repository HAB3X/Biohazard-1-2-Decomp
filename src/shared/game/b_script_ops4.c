/* GAME.BIN: script ops that store a session counter and set a halfword on a door zone's pair or on the kind-13 zones. */

#include "common.h"
#include "zonerec.h"

extern s32 D_0048BF00[][2];
extern u8 D_0048BF7D[];

s32 is_idle(void);
ZoneRec *Zone_FindDoorSub(u8 id, s32 which);

s32 script_op_store_session_counter(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];
    s32 p;

    if (is_idle() == 1) {
        p = D_0048BF7D[0];
    } else {
        p = 0;
    }
    D_0048BF00[p][n] = v;
    return 0;
}

s32 script_op_set_linked_actor_halfword66(u32 *args) {
    ZoneRec *z;
    u32 id = args[0];
    u16 v = args[1];

    z = Zone_FindDoorSub(id, 0);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
    } else if (z->kind == 2) {
        z->unk66 = v;
        z = Zone_FindDoorSub(id, 1);
        z->unk66 = v;
    }
    return 0;
}

s32 func_0065FF50(u32 *args) {
    s32 id = args[0];
    s16 v = args[1];
    ZoneRec *a;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 0xD) {
            if (a->at44.id2 == id) {
                a->enabled = 1;
                a->unk62 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}
