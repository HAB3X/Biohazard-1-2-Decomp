// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"

typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
}
Aot;
extern Aot *D_00386410[0x80];
extern Aot *D_0023BD8C;
extern Aot *D_0023BD90;
void *memset(void *p, s32 c, u32 n);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a);
Aot *func_00590BF0(s32 a);
Aot *func_00590BF0(s32 at);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a);

Aot *func_00590BF0(s32 at) {
    Aot *a;

    if (D_0023BD88 == 0) {
        return NULL;
    }
    D_0023BD88--;
    a = D_00386410[D_0023BD88];
    memset(a, 0, sizeof(Aot));
    if (D_0023BD90 == NULL) {
        D_0023BD8C = a;
        D_0023BD90 = a;
        a->next = NULL;
        a->prev = NULL;
    } else if (at == 0) {
        a->prev = D_0023BD90;
        a->next = NULL;
        D_0023BD90->next = a;
        D_0023BD90 = a;
    } else {
        a->prev = NULL;
        a->next = D_0023BD8C;
        D_0023BD8C->prev = a;
        D_0023BD8C = a;
    }
    return a;
}

void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a) {
    a->on = 0;
    a->p.b[0x2E] = 0;           /* 0x6E */
    a->p.h[8] = 0;              /* 0x50 */
    a->p.h[9] = 0xFFFF;         /* 0x52 */
    a->p.b[0x2D] = 0;
    a->p.h[0x14] = 0;
    a->p.h[0x15] = 0;
    a->p.w[0xD] = -1;           /* 0x74 */
    a->p.b[0x2C] = 0xFF;
    a->p.h[0xB] = 0;            /* 0x56 */
}
