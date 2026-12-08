/* GAME.BIN (File 1 only): resource triplet modes */

#include "common.h"
#include "ver.h"
#include "thing.h"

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
    u8 pad6[0x36];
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
