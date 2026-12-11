/* GAME.BIN (File 1 only): resource triplet modes */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct ResNode {
    u8 pad0[0x28];
    struct ResNode *next;
    u8 pad2C[4];
    u8 kind;
    u8 pad31[0xF];
    s32 recIdx;
    s16 mode;
    u16 a;
    u16 b;
    u16 c;
} ResNode;

typedef struct {
    u8 pad0[3];
    s8 live;
    u16 key;
    u16 id;
    u8 pad8[0x34];
} ResRecord;

extern s16 D_0023BD88;
extern ResNode *D_0023BD90;
extern ResRecord D_003967D0[];

/* Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values;
   returns 0. */
s32 script_op_set_matching_resource_triplet(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = D_0023BD90;
    while (n != NULL) {
        rec = &D_003967D0[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 1;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values;
   returns 0. */
s32 script_op_set_matching_resource_two(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = D_0023BD90;
    while (n != NULL) {
        rec = &D_003967D0[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 2;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

extern DrawObjFull D_00476DD0[];
extern s8 D_0023BE14;
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);

/* Script command: for the player of character args[0], selects the attached resource of the first slot whose record id
   equals args[2]; ids 400 to 420 are looked up in the extra item list, the others in the four-slot list. Returns 0. */
s32 script_op_select_actor_type_resource_candidate(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    s32 n;
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    obj = D_00476DD0;
    for (n = 0; n < D_0023BE14; n++, obj++) {
        if (obj->active == 0 || obj->unkB98 != who) {
            continue;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 0x20; i++) {
                slot = obj->unkC88[i];
                if (slot != 0 && id == D_003967D0[slot].id) {
                    select_actor_attached_resource_candidate(obj, slot);
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                slot = obj->unkC84[i];
                if (slot != 0 && id == D_003967D0[slot].id) {
                    select_actor_attached_resource_candidate(obj, slot);
                    break;
                }
            }
        }
    }
    return 0;
}
