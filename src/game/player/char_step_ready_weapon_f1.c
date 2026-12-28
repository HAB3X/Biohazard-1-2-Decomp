// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > char_step_ready_weapon_f1.c */
/* What File 1's player can do from a weapon held ready. */

#include "common.h"
#include "enums/actor_type.h"
#include "enums/character.h"
#include "enums/condition.h"
#include "ctrl_bits.h"
#include "char_step_ready_weapon_f1_decls.h"

/* Starts a step of an action.
   File 1 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* A player's ready-weapon check, every frame while they hold a weapon ready. In order: it answers 1 when the player
   steps into a zone or stops; when the aim button is let go it starts step 7 of action 2 (lower the weapon); a used-up
   item in the hand is dropped from it; the confirm button may start an item use; the run button may start the
   character's own special step; the use-item button with a target in reach starts step 0xA (the aim at it). For
   Alyssa, Mark and Kevin it counts down the delay before a held repeat shot (by character, halved at 30 frames a
   second). Then forward starts step 5 and back step 6; otherwise it tilts the gun with the aim. Answers 1 when it
   started another action. The aim check and the break-off steps call it (Char_StepAimCheck, Npc_BreakOffAction4).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_StepReadyWeapon(DrawObjFull *o) {
    s32 item;

    if (o->act[1] == 1 && o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 7);
        return 1;
    }
    item = o->handItem;
    if (item != 0 && gRoomItems[(u8)item][0] == 0) {
        Char_TakeOutItem(o, item);
        o->handItem = 0;
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
    if ((o->ctrl.pressed & CTRL_CONFIRM) && Item_SelectUseAction(o) != 0) {
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && Char_StartOwnSpecialStep(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        o->target = (void *)Char_PickAimTarget(o);
        if (o->aimedAt != 0xFF) {
            start_step(o, 2, 0xA);
            return 1;
        }
    }
    if (o->act[1] == 1) {
        switch (o->character) {
        case CHARACTER_KEVIN:
        case CHARACTER_MARK:
        case CHARACTER_ALYSSA:
            switch (o->act[2]) {
            case 0:
                o->timer2 = gOptionsHalfRate[0] ? D_006D5700[o->character] / 2.0f : D_006D5700[o->character];
                break;
            case 0xB:
                if (o->character == CHARACTER_MARK) {
                    if (o->aimHeight != 1) {
                        break;
                    }
                    if (!(gWeapons[(u16)o->weaponKind].flags & 0x10000)) {
                        break;
                    }
                } else {
                    if (o->aimHeight != 1) {
                        break;
                    }
                    if (o->condition >= CONDITION_DANGER) {
                        break;
                    }
                    if (!(gWeapons[(u16)o->weaponKind].flags & 0x800)) {
                        break;
                    }
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        break;
                    }
                }
                if (o->timer2 <= 0) {
                    if (!(o->flags & 0x800)) {
                        o->act[2] = 0xC;
                    }
                } else {
                    o->timer2--;
                }
                break;
            }
            break;
        }
    }
    switch (o->ctrl.cur & CTRL_TURN) {
    case CTRL_RIGHT:
        start_step(o, 2, 5);
        return 1;
    case CTRL_LEFT:
        start_step(o, 2, 6);
        return 1;
    }
    if (D_006E5945[(u16)o->weaponKind].kind == 0xC) {
        return 0;
    }
    if (gWeapons[(u16)o->weaponKind].flags & 2) {
        Player_UpdateGunElevation(o, 1);
    } else {
        Player_UpdateGunElevation(o, 0);
    }
    return 0;
}
