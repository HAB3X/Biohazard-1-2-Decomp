// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > weapon_load_and_gun_elevation.c */
/* Whether a character can load the weapon in a slot (room in it and ammunition at hand), and (File 1) our player's
   gun angle from the stick.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "effect_pool.h"
#include "g_mutant_actions.h"
#include "engine_maths_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_weapons_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "item_and_owner_effects_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

/* (weapon flags, gWeapons: 0x1E0 its class) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} EffWeapon;
typedef struct {
    u8 v;
    u8 pad[0xD90 - 1];
} ActorByte;
extern EffWeapon gWeapons[];
extern ActorByte D_004001F1[];          /* a thing's bone others aim at (0x551) */
extern Thing gEnemyPool[50];
s16 Item_GetWeaponKind(s32 slot);
ItemInfo *ItemSlot_GetInfo(s32 i);

/* Answers 1 when a character can reload the weapon in its item place slot now, else 0. No when it is dying (status 8),
   when slot is 0, or when the weapon is full already. Otherwise it goes by the weapon's class (its flags 0x20, 0x40,
   0x80 or 0x100 in gWeapons; which weapons are in each class is not sorted out yet): classes 0x20 and 0x40 can be
   topped up from loose rounds (Char_FindItemPlaceForUse, use 0xC) or else loaded, classes 0x80 and 0x100 only loaded
   (use 1); yes when the character carries something that fits. Any other class: no. Char_CheckReload,
   Item_SelectUseAction and (File 1) Char_DrawItemForUse ask it, so the reload choice only shows when it can work.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Char_CanLoadWeapon(DrawObjFull *o, s32 slot) {
    u16 w = Item_GetWeaponKind(slot);
    s16 n;

    if (o->status & 8) {
        return 0;
    }
    if (slot == 0) {
        return 0;
    }
    n = gRoomItems[slot & 0xFF].count;
    if (!(n < ItemSlot_GetInfo(slot)->max)) {
        return 0;
    }
    switch (gWeapons[w].flags & 0x1E0) {
    case 0x20:
    case 0x40:
        if (Char_FindItemPlaceForUse(o, slot, 0xC) != 0xFF) {
            break;
        }
        /* fall through */
    case 0x80:
    case 0x100:
        if (Char_FindItemPlaceForUse(o, slot, 1) != 0xFF) {
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

#ifndef VERSION_F2
/* File 1: tilts our player's gun up or down while it is raised, so the player can aim at things above or below. The
   stick's up and down (the forward and back controls) tilt it: with smooth set, it eases toward 0x1FFF up or down (just
   under an eighth of a turn, 45 degrees; 0x10000 is a full turn) by 0x492 a frame (about 6 degrees), and back to level
   by 0xAAA a frame (15 degrees); without smooth it jumps straight to 0x2000 or level. A computer partner (offline)
   instead aims at the enemy it is after (the enemy's place in the room's enemy list, byte 0xCDC), within 0x2000 up or
   down, and keeps its gun level when it has a special reason to (single_actor_special_reason_or_slot_flag). NPCs and
   other players' characters are left alone. File 2's own version, which also aims with the use-item control, is in
   player/player_38_f2.c. Char_ItemStepReady and Char_EndItemUse call it every frame while a gun is raised.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Player_UpdateGunElevation(DrawObjFull *o, s32 smooth) {
    s16 angle[4];

    Thing *t;

    u8 k;

    if (o->type == ACTOR_TYPE_NPC) {
        return;
    }

    if (o->kind != gGame.playerNo) {
        return;
    }

    if (is_session_offline() == 1 && o->isNpc) {
        if (single_actor_special_reason_or_slot_flag(o)) {
            o->aimPitch = 0;

            return;
        }

        if (o->unkCDC != 0xFF && (k = D_0071A031[o->unkCDC].v, t = &gEnemyPool[k], t->active != 0)) {
            get_angles_between_bones(o, 0xB, t, D_004001F1[k].v, angle);

            o->aimPitch = angle[0];

            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }

            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        } else {
            o->aimPitch = 0;
        }

        return;
    }

    if (smooth) {
        switch (o->ctrl.cur & (CTRL_FORWARD | CTRL_BACK)) {
        case 1:
            Angle_TurnToward(&o->aimPitch, 0x1FFF, 0x492);

            break;

        case 2:
            Angle_TurnToward(&o->aimPitch, -0x1FFF, 0x492);

            break;

        default:
            Angle_TurnToward(&o->aimPitch, 0, 0xAAA);

            break;
        }
    } else {
        switch (o->ctrl.cur & (CTRL_FORWARD | CTRL_BACK)) {
        case 1:
            o->aimPitch = 0x2000;

            break;

        case 2:
            o->aimPitch = -0x2000;

            break;

        default:
            o->aimPitch = 0;

            break;
        }
    }
}
#endif
