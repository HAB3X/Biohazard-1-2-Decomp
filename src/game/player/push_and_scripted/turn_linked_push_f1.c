// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > turn_linked_push_f1.c */
/* Two characters pushing one object together: turning them around their shared pivot. On its own because it is built
   with another compiler setting (3.0b38 -O4) than the push files around it.
   Games: File 1 only.
   Versions: Japanese.
   Includes enemy code matched by zm2283145. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "vu0.h"
#include "turn_linked_push_f1_decls.h"

/* Adds two vectors, for the paired push turn below.
   Name: worked out from what it does (zm's fork calls it Vec3_Add, a name another function has).
   Games: File 1 only.
   Versions: Japanese. */
static inline void Push_AddVec3(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Turns a character and its linked partner around their shared push pivot, for the paired push steps 0x98 to 0xA0
   (two characters pushing one object together), and places both on the new heading.
   Name: first given by zm's fork.
   Games: File 1 only.
   Versions: Japanese. */
void Char_TurnLinkedPush(DrawObjFull *o) {
    f32 base[4];
    f32 v[4];
    Mat44 m;
    DrawObjFull *partner;
    u16 mul;

    partner = Char_GetLinked(o);
    mul = gOptions.halfRate ? 2 : 1;
    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, o->unk92, 0, &m);
    v[0] = D_00239DE4;
    v[1] = 0.0f;
    v[2] = D_00239DE8;
    flvecApplyMat33_2(v, &m);
    Push_AddVec3((Vec3 *)base, (Vec3 *)o->pos, (Vec3 *)v);
    if (o->status & 0x2000) {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(mul * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(mul * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(mul * 0x180);
            break;
        case 0x9D:
            o->unk92 += (s16)(mul * 0x180);
            break;
        case 0x9F:
            o->unk92 -= (s16)(mul * 0x120);
            break;
        case 0xA0:
            o->unk92 += (s16)(mul * 0x120);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    } else {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(mul * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(mul * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(mul * 0x80);
            break;
        case 0x9D:
            o->unk92 += (s16)(mul * 0x80);
            break;
        case 0x9F:
            o->unk92 -= (s16)(mul * 0x60);
            break;
        case 0xA0:
            o->unk92 += (s16)(mul * 0x60);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    }
    partner->unk92 = o->unk92;
    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, o->unk92, 0, &m);
    v[0] = D_00239DEC;
    v[1] = 0.0f;
    v[2] = D_00239DF0;
    flvecApplyMat33_2(v, &m);
    Push_AddVec3((Vec3 *)partner->pos, (Vec3 *)base, (Vec3 *)v);
    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, o->unk92, 0, &m);
    v[0] = D_00239DF4;
    v[1] = 0.0f;
    v[2] = D_00239DF8;
    flvecApplyMat33_2(v, &m);
    Push_AddVec3((Vec3 *)o->pos, (Vec3 *)base, (Vec3 *)v);
}
