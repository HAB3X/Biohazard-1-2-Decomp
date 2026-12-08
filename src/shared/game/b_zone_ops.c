/* GAME.BIN: script ops that walk the room's zone list (D_0023BD90, by prev) and change the zones with a given id. */

#include "common.h"
#include "zonerec.h"

/* Script command: sets a halfword on every kind 1 zone record with the given id; returns 0. */
s32 script_op_set_type_one_halfword86(s32 *args) {
    ZoneRec *a;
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

/* Script command: sets a word on every kind 4 zone record with the given second id; returns 0. */
s32 script_op_set_type_four_word68(s32 *args) {
    s32 id = args[0];
    s32 v = args[1];
    ZoneRec *a;

    for (a = D_0023BD90; a != NULL; a = a->prev) {
        if (a->kind == 4 && a->at44.id2 == id) {
            a->unk68 = v;
        }
    }
    return 0;
}

/* Script command: disables every kind 1 zone record with the given id; returns 0. */
s32 func_0065CDF0(s32 *args) {
    ZoneRec *a;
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

/* Script command: enables every kind 1 zone record with the given id; returns 0. */
s32 func_0065CD90(s32 *args) {
    ZoneRec *a;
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

/* Script command: enables every zone record with the given id and second id; returns 0. */
s32 script_op_enable_records_matching_words(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 id2 = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->id == id) {
            if (a->at44.id2 == id2) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}
