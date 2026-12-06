/* GAME.BIN: script ops that walk the room's zone list (D_0023BD90, by prev) and change the zones with a given id. */

#include "common.h"

/* A zone of the room's list D_0023BD90 (aots.c has the door view of it), walked from the last one by prev. */
typedef struct AotRec {
    u8 unk0[0x28];
    struct AotRec *prev;    /* 0x28 */
    u8 unk2C[4];
    u8 kind;                /* 0x30 */
    u8 unk31[0xB];
    u8 enabled;             /* 0x3C */
    u8 unk3D[3];
    s32 id;                 /* 0x40 */
    s32 id2;                /* 0x44 */
    u8 unk48[0x68 - 0x48];
    s32 unk68;              /* 0x68 */
    u8 unk6C[0x86 - 0x6C];
    s16 unk86;              /* 0x86 */
} AotRec;

extern s16 D_0023BD88;
extern AotRec *D_0023BD90;

s32 script_op_set_type_one_halfword86(s32 *args) {
    AotRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk86 = v;
        }
    }
    return 0;
}

s32 script_op_set_type_four_word68(s32 *args) {
    s32 id = args[0];
    s32 v = args[1];
    AotRec *a;

    for (a = D_0023BD90; a != NULL; a = a->prev) {
        if (a->kind == 4 && a->id2 == id) {
            a->unk68 = v;
        }
    }
    return 0;
}

s32 func_0065CDF0(s32 *args) {
    AotRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

s32 func_0065CD90(s32 *args) {
    AotRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

s32 script_op_enable_records_matching_two_words(s32 *args) {
    AotRec *a;
    s32 id = args[0];
    s32 id2 = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->id == id) {
            if (a->id2 == id2) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}
