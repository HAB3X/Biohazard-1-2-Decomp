#include "common.h"
#include "game.h"
#include "object.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    s8 mode;            /* 0x25 */
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 */
} ItemUse;
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x30 - 9];
    f32 m[16];          /* 0x30: (kind 1) the player's turn when it started, inverted */
    f32 at[3];          /* 0x70: (kind 1) what the camera looked at then */
} CamFollow;
typedef struct {
    u8 unk0[0x54];
    s32 unk54;          /* 0x54: which view (D_006D7A60, D_006D7A90) */
} DoorDef;
extern ItemUse D_003AEF50;
extern DrawObjFull D_00476DD0[];
extern f32 D_006D7AC0[3];
extern f32 D_006D7ACC[3];
extern f32 D_006D7AD8[3];
extern f32 D_006D7A60[][3];
extern f32 D_006D7A90[][3];
extern u16 D_0023A918; extern u16 D_24980A;
extern u8 D_00470090[];
void func_005A9080();
s32 find_first_byte_id_in_sixteen_entry_current_resource_lookup(u8 door);
void *Zone_FindDoor(u8 id);
void flmatGetTrans(f32 *out, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
extern f32 D_00249800;
extern f32 D_00249804;

void func_005A9080(CamFollow *t) {
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    f32 m[16];
    f32 b[3];
    f32 a[3];
    DoorDef *d;

    if ((u8)D_003AEF50.mode == 0 || (u8)D_003AEF50.mode == 4) {
        func_005436F0(t);
        return;
    }
    switch (t->kind) {
    case 1:
        switch (t->step) {
        case 0:
            t->step++;
            flmatGetTrans((f32 *)&D_00306320.target, (f32 *)p->model->unk82C);
            func_003404F0((f32 *)&D_00306320.target, (f32 *)&D_00306320.target, D_006D7AC0);
            if (p->unkB9B != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.pos, b, (f32 *)&D_00306320.target);
            D_00306320.fov = D_0023A918;
            D_00306320.roll = 0;
            flmatInvert(t->m, m);
            *(Vec3 *)t->at = D_00306320.target;
            break;
        case 1:
            flmatGetTrans(b, (f32 *)p->model->unk82C);
            func_00340560(b, b, t->at);
            flvecApplyMat33(a, b, t->m);
            a[0] = a[1] = 0.0f;
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.target, t->at, b);
            if (p->unkB9B != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.pos, b, (f32 *)&D_00306320.target);
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            t->step++;
            d = Zone_FindDoor(find_first_byte_id_in_sixteen_entry_current_resource_lookup((u8)p->unkABB));
            flmatGetTrans(b, (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
#ifdef VERSION_F2
            if (p->unkB9B != 2) {
                b[1] += D_00249800 * p->unkB4[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            } else {
                b[1] += D_00249804 * p->unkB4[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54 + 4], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            }
#else
            b[1] += 95.0f * p->unkB4[1];
            flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
#endif
            func_003404F0((f32 *)&D_00306320.pos, b, a);
            flvecApplyMat33(a, D_006D7A90[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            func_003404F0((f32 *)&D_00306320.target, b, a);
            D_00306320.fov = D_24980A;
            D_00306320.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    D_0048AEA0[0] = 0;
    D_0048AEA0[1] = 1;
    D_0048AEA0[2] = 1;
    D_0048AEA0[3] = 1;
}
