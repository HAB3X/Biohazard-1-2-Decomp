// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk30;           /* 0x30 */
    u8 unk31[0x198 - 0x31];
} Unk3AEF50;
extern Unk3AEF50 D_003AEF50[];
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 Scr_AllCamerasOn(u32 *args);
s32 Scr_CameraOff(u32 *args);
s32 Scr_CameraOn(u32 *args);
extern u32 D_0048BFA0[];

s32 Scr_SetEnemyGroupGone(u32 *args);
s32 Scr_SetExamine(u32 *args);
s32 Scr_SetVar(u32 *args);
s32 func_0065C570(u32 *args);
s32 script_op_set_type_five_indexed_halfword(u32 *args);

s32 Scr_AllCamerasOn(u32 *args) {
    Unk3AEF50 *p = D_003AEF50;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk30 = 1;
    }
    return 0;
}

s32 Scr_CameraOff(u32 *args) {
    D_003AEF50[args[0]].unk30 = 0;
    return 0;
}

s32 Scr_CameraOn(u32 *args) {
    D_003AEF50[args[0]].unk30 = 1;
    return 0;
}

s32 Scr_SetEnemyGroupGone(u32 *args) {
    u32 n = args[0];

    D_0048BFA0[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

s32 Scr_SetExamine(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s16 w;

    id = args[0];
    v = args[1];
    w = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = v;
                FIELD(z, s16, 0x68) = w;
                FIELD(z, s16, 0x6A) = 0;
                z->unk74 = -1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

s32 Scr_SetVar(u32 *args) {
    s32 i = args[0];

    if ((u32)i > 7) {
        return 0;
    }
    (&D_0048BE70.unkC8)[i] = args[1];
    return 0;
}

s32 func_0065C570(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 a = args[1];
    s32 b = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk73 = 1;
                FIELD(z, u16, 0x6A) = (a << 12) | b;
            }
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk72 = 1;
                FIELD(z, u16, 0x6A) = (a << 12) | b;
            }
        }
    }
    return 0;
}

s32 script_op_set_type_five_indexed_halfword(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s32 slot;

    id = args[0];
    v = args[1];
    slot = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                slot &= 7;
                z->on = 1;
                z->unk50 = v;
                FIELD(z, u8, 0x6D) |= 1 << slot;
                *(u16 *)((u8 *)z + slot * 2 + 0x58) = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
