/* FILE 1 ONLY | game > player > char_fire_held_weapon_f1.c */
/* How File 1 fires the weapon in the hand. File 2 has its own copy in char_fire_held_weapon_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "char_fire_held_weapon_f2.h"
#include "char_fire_held_weapon_f1_decls.h"
#include "enums/weapon_kind.h"

/* Fires the held weapon: finds the muzzle, makes the shot with the character's own spread, and the sound, flash, shell
   and vibration that go with it. In action 5 only the show of it is made, not a shot.
   When the game runs it: from Char_UpdateHeldItem, on the frame a held gun is used. In: o, the character; item, the
   gun's place in the room's item list. Out: nothing.
   Name: worked out from what it does (its twin in File 2 has it).

   How the games differ: File 2 has a kind of weapon that only makes the pad shake, and starts the flash another way.

   Games: File 1 only.
   Versions: Japanese. */
void Char_FireHeldWeapon(DrawObjFull *o, u8 item) {
    f32 start[3];
    f32 muzzle[3];
    f32 spread[3] = {0};
    Mat44 turned;
    Mat44 m;
    FireModel *model;

    if (!(gWeapons[(u16)o->weaponKind].flags & 0x10)) {
        return;
    }
    model = D_003967EC[item].model;
    if (model == NULL) {
        return;
    }
    Player_StartVibration(o, 5);
    flvecApplyMat33(muzzle, gWeapons[(u16)o->weaponKind].muzzle, model->mtx);
    ((Vec3 *)muzzle)->x += model->pos[0];
    ((Vec3 *)muzzle)->y += model->pos[1];
    ((Vec3 *)muzzle)->z += model->pos[2];
    flmatInit(&m);
    flmatRotY33(&m, D_00239E94);
    flmatRotX33(&m, D_00239CDC);
    flmatMul33_2(&m, model->mtx);
    flmatInit(&turned);
    flmatCopy(&turned, &m);
    start[0] = muzzle[0];
    start[1] = muzzle[1];
    start[2] = muzzle[2];
    if (o->act[0] == 5) {
        if ((u16)o->weaponKind != 0 && (gWeapons[(u16)o->weaponKind].flags & 0x800)) {
            request_actor_sound_or_class1_remap(o, 0);
            if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
                construct_positioned_dual_pool_transient((Thing *)o, model->pos);
                Effect_SpawnContactStyle((Obj250L *)o, &m, muzzle, gWeapons[(u16)o->weaponKind].flash);
                Effect_StartLocalFlight(o, (f32 *)model->mtx, (u16)o->weaponKind - 1);
            }
            Weapon_SelectMotionSet(o, 0);
        }
    } else {
        spread[2] = D_006E6D30[gWeapons[(u16)o->weaponKind].kind][o->character];
        flvecApplyMat33_2(spread, &turned);
        ((Vec3 *)start)->x += ((Vec3 *)spread)->x;
        ((Vec3 *)start)->y += ((Vec3 *)spread)->y;
        ((Vec3 *)start)->z += ((Vec3 *)spread)->z;
        Shot_Fire(o, &turned, start, item);
        request_actor_sound_or_class1_remap(o, 0);
        if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
            construct_positioned_dual_pool_transient((Thing *)o, model->pos);
            if ((u16)o->weaponKind != WEAPON_KIND_SHOTGUN) {
                Effect_StartLocalFlight(o, (f32 *)model->mtx, (u16)o->weaponKind - 1);
            }
            if (o->act[0] == 2 && (o->act[1] == 2 || o->act[1] == 12) && o->act[3] == 0) {
                Effect_SpawnContactStyle((Obj250L *)o, &m, muzzle, gWeapons[(u16)o->weaponKind].flash);
            }
        }
        Weapon_SelectMotionSet(o, 0);
    }
}
