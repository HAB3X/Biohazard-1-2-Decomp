// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > motion events > mot_event_effect_f2.c */
/* The effects in the motions of File 2's characters. */

#include "common.h"
#include "mot_event_effect_f2.h"
#include "enums/actor_type.h"

/* Makes the effect of a motion when it passes its frame: a step or blow at a bone, splashes, the flash of the weapon,
   or the flare of what is in the hand.
   File 2 only. */
void MotEvent_Effect(s32 frame, EffectMaker *o, u16 a, u16 b, u16 c, f32 speed) {
    EffectPlace **bones = o->model->bones;
    f32 pos[4];
    EffectPlace m;
    u8 *obj;
    HeldEffect *e;

    if (Motion_PassesFrame((DrawObjFull *)o, 1, frame, speed)) {
        switch (a) {
        case 0:
            if ((u8)gGame.unk60 != 0 && o->type == ACTOR_TYPE_ENEMY && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            flmatSetXYZ33(&m, gContactEffectOffsets[c].rx, gContactEffectOffsets[c].ry, 0.0f);
            m.f[12] = gContactEffectOffsets[c].ofs[0];
            m.f[13] = gContactEffectOffsets[c].ofs[1];
            m.f[14] = gContactEffectOffsets[c].ofs[2] + gContactEffectOffsets[c].dy;
            flmatMul2(&m, bones[b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            Effect_SpawnContactByKind(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1:
            o->status |= 0x80000000;
            func_00631C50(o);
            break;
        case 6:
            if (D_003137BA[0] == 0x1B && D_003137BC[0] == 0xF) {
                Effect_StartOwnerEffect(o, b);
            }
            break;
        case 3:
            Eff_SpawnWaterSplash(o, b);
            break;
        case 4:
            if (gRoomItems[o->hand].obj != NULL) {
                Effect_SpawnWeaponCasing(o, gRoomItems[o->hand].obj + 0x1C0, o->weaponKind - 1);
            }
            break;
        case 5:
            obj = gRoomItems[o->hand].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, o->mtx);
                e = (HeldEffect *)Effect_Spawn(&m, pos, 0xFF, b, 0, 0x1A193, Effect_FollowParentAndPlaySound);
                if (e != NULL) {
                    e->o = o;
                    e->obj = obj;
                }
            }
            break;
        case 8:
            Effect_StartFiveFlares(o, gRoomItems[o->hand].obj);
            break;
        case 7:
            Effect_SpawnTintedAtSurface(o, o->pos);
            break;
        }
    }
}
