/* GAME.BIN: more script ops over the room's zone list (D_0023BD90, by prev) and the sound sources' flag. */

#include "common.h"
#include "zonerec.h"

/* A sound source of D_003941A0 (0x68 bytes): in use, and its flags. */
typedef struct {
    u8 used;
    u8 flags;
    u8 unk2[0x66];
} SoundSrcRec;

extern SoundSrcRec D_003941A0[];

/* Script command: sets a value and a byte on every kind 0 zone record with the given id; returns 0. */
s32 func_0065C9A0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];
    u8 b = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = b;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: enables every kind 0 and kind 2 zone record with the given id; returns 0. */
s32 func_0065CE50(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else if (a->kind == 2) {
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

/* Script command: disables every kind 0 and kind 2 zone record with the given id; returns 0. */
s32 func_0065CED0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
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

/* Script command: enables every kind 9 zone record with the given id and sets its second id; returns 0. */
s32 func_0065D640(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 9) {
            if (a->id == id) {
                a->enabled = 1;
                a->at44.id2 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: sets flag 1 on the numbered record of a table of 32, if it is in use; returns 0. */
s32 script_op_set_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags |= 1;
    return 0;
}

/* Script command: clears flag 1 on the numbered record of a table of 32, if it is in use; returns 0. */
s32 script_op_clear_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags &= ~1;
    return 0;
}
