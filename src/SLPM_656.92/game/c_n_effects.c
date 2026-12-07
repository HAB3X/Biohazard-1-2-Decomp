// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

ItemInfo *ItemSlot_GetInfo(s32 i);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void func_00346BB0(s16 *v, s32 to, s32 step);
Thing *func_0063E0D0(u8 slot);
void func_00346CD0(s16 *angle, f32 *from, f32 *to);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth);

void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    u8 **bones;
    f32 *b;

    if (o->type == 1) {
        return;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    if (is_idle() == 1 && o->isNpc && single_actor_special_reason_or_slot_flag(o)) {
        o->unkBC8 = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_idle() == 1 && o->isNpc) || (o->ctrl.cur & 0x800)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)(*(u8 **)((u8 *)o->model + 0x84C) + 0x30);
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (u8 **)((u8 *)t->model + 0x820);
                if (bones[0] != NULL) {
                    b = (f32 *)(bones[t->unk551] + 0x30);
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (ItemSlot_GetInfo(o->unkC7C)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            func_00346CD0(angle, from, to);
            Angle_Ease(&o->unkBC8, &o->unkBC8, angle, 1.0f, 4.0f);
            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }
            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
            break;
        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
            break;
        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;
            break;
        case 2:
            o->unkBC8 = -0x2000;
            break;
        default:
            o->unkBC8 = 0;
            break;
        }
    }
}
