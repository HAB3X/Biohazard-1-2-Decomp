// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    f32 v[3];
} MoveVec;
extern s8 D_0048BF88[];
void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
void Char_MoveCollSphere(DrawObjFull *o);
void func_00637630(DrawObjFull *o);

void func_00637630(DrawObjFull *o) {
    MoveVec v;
    MoveVec v2;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (D_0048BF88[0] == 0 && o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    if (!(o->unk54A & 1)) {
        *(MoveVec *)o->unkCF4 = *(MoveVec *)o->unk38;
        if (o->unkBA0 & 0x20) {
            o->unk190 = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->unkCF4[0] = o->unk38[0] - o->unkCF4[0];
        o->unkCF4[1] = o->unk38[1] - o->unkCF4[1];
        o->unkCF4[2] = o->unk38[2] - o->unkCF4[2];
    } else {
        Char_MoveCollSphere(o);
    }
    if (!(o->unk54A & 2)) {
        if (o->unk54F != 0x14) {
            switch (o->unk174) {
            case 1:
                break;
            case 3:
                y = o->unk38[1];
                d = o->unk184 - 160.0f - y;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y + d;
                } else {
                    o->unk170 = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->unk38[1];
                d2 = o->unk170 - y2;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y2 + d2;
                } else {
                    o->unk170 = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->unkD90 == 0 || (o->unk54A & 0x4000)) {
                o->unk38[1] = o->unk170;
            }
            o->unk176 = func_005445D0(o->unk38);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->unk820;
            query_floor_height_and_return_class_with_local_scratch_candidate(b[2]->world[3], &o->unk175, 0xFF);
            o->unk176 = func_005445D0(b[2]->world[3]);
        }
    } else {
        if ((o->unkBA0 & 0x1000000) && (o->unkBA0 & 0x400) && o->unk38[1] < o->unk170) {
            o->unk38[1] = o->unk170;
        }
    }
    switch (o->unk174) {
    case 1:
        break;
    case 2:
        o->unk553 = 0;
        break;
    case 3:
        o->unk553 = 0;
        break;
    }
    if (!(o->unk54A & 1) || ((o->unk54A & 1) && (o->unkBA0 & 0x1000000))) {
        if (!(o->unk54A & 2)) {
            func_0054B4F0(o->unk38, o->unk44, v.v);
            *(MoveVec *)o->unk38 = v;
            return;
        }
    }
    if ((o->unkBA0 & 0x1000000) && (o->unkBA0 & 0x400)) {
        func_0054B4F0(o->unk38, o->unk44, v2.v);
        *(MoveVec *)o->unk38 = v2;
    }
}
