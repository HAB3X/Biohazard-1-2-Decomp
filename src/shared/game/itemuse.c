/* Using an item from the menu (D_003AEF50: the mode, its step, a timer, and the effect entries
   of 0x198 bytes). */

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

/* The camera task that follows a player while it uses an item. */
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
extern f32 D_006D7AC0[3];       /* (kind 1) what it looks at: up from the player's model */
extern f32 D_006D7ACC[3];       /* the eye from there (D_006D7AD8 in danger) */
extern f32 D_006D7AD8[3];
extern f32 D_006D7A60[][3];     /* (kind 2) the eye, per view, in the door's frame (File 2: four more, in danger) */
extern f32 D_006D7A90[][3];     /* what it looks at */
extern u16 D_0023A918;          /* the field of view */
extern u8 D_00470090[];

void func_005A9080();
void create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate(void);
void func_005A94E0(void);
s32 find_first_byte_id_in_sixteen_entry_current_resource_lookup(u8 door);
void *Zone_FindDoor(u8 id);
void flmatGetTrans(f32 *out, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* Once a frame. */
#ifdef NON_MATCHING /* first draft; File 1: 145 instructions differ (original: 228), File 2: 160 instructions differ (original: 204) */
void tick_camera_override_modes_effect_tasks_duration_and_view_publication_candidate(void) {
    ItemUse *f = &D_003AEF50;
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    u8 *o;

    switch (D_003AEF50.mode) {
    case 1:
        switch (f->step) {
        case 0:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                break;
            }
            f->step++;
        case 1:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                f->mode = 0;
                break;
            }
            o = create_callback_task(0, func_005A9080);
            if (o != NULL) {
                o[4] = 1;
                create_callback_task(0, create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate);
                f->unk3 = 0xFF;
                f->step++;
            } else {
                f->mode = 0;
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA || p->unk54F == 0x3A) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 2:
        switch (f->step) {
        case 0:
            f->step++;
            RoomCam_Choose();
        case 1:
            if (p->unk54F == 0xA) {
                o = create_callback_task(0, func_005A9080);
                if (o != NULL) {
                    o[4] = 2;
                    create_callback_task(0, create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate);
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 3:
        if (f->timer != 0) {
            f->entries[f->cur].active = 0;
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        func_00345740();
        f->mode = 0;
        return;
    case 4:
        if (f->timer != 0) {
            D_0048BF60.unkB9 = 1;
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                D_003AEF50.timer--;
            }
            if (f->timer != 0xFFFE && (p->unkBA0 & 0x20000)) {
                f->timer = 0;
            }
            if (f->timer == 0) {
                f->entries[f->cur].active = 0;
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
            f->mode = 0;
            f->unk3 = 0xFF;
        }
        break;
    case 5:
        switch (f->step) {
        case 0:
            o = create_callback_task(0, func_005A94E0);
            if (o != NULL) {
                o[4] = f->unk27;
                *(s16 *)(o + 0x10) = f->unk2C;
                *(s16 *)(o + 0x12) = f->unk2E;
                *(f32 *)(o + 0x70) = f->unk30;
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        case 1:
            break;
        }
        break;
    }
    RoomCam_Choose();
}
#endif

#ifdef VERSION_F2
extern f32 D_00249800; /* (kind 2) the eye's height over the player's scale (95 in File 1; in danger D_00249804) */

extern f32 D_00249804;
#endif

#ifdef VERSION_F2
extern u16 D_24980A;
#endif
/* Each frame: the camera follows our player while it uses an item (kind 1, from behind it,
   turning with it) or looks through the door it uses (kind 2); ends with the item mode. */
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
#ifdef VERSION_F2
            D_00306320.fov = D_24980A;
#else
            D_00306320.fov = D_0023A918;
#endif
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
