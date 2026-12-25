/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_f1.c */
/* GAME.BIN: File 1 pieces not yet sorted into their own files: the door walk start, the ready-weapon step, hit
   damage, a shot kind, door zones, enemy set room changes sent online, room-part turn and lift tasks, the code
   locks' digit entry, the dial lock and the second light puzzle. Several are first drafts under NON_MATCHING (the
   original's code builds in their place).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
#include "room_model_keys.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_types.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "game_enemies_type_58_decls.h"
#include "alpha_hunter_actions.h"
#include "not_sorted_yet_f1_decls.h"
#include "contact_damage_f1.h"
#include "enums/condition.h"
#include "enums/character.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "ctrl.h"

/* An enemy as the hit-reaction code sees it. */
s32 Geom_HeadingTo(const f32 *a, const f32 *b);

/* A door's trigger zone as the door-approach code reads it (an entry of the zone list, kind 0). */
typedef struct DoorTrigger {
    u8 pad0[0x28];
    struct DoorTrigger *next;   /* 0x28 */
    u8 pad2C[4];
    u8 kind;                    /* 0x30: 0 for a door */
    u8 pad31[0x40 - 0x31];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix (D_00470090) */
    s32 shape;                  /* 0x50: its entry in D_0023A8F0, gDoorStandOffsets */
    s32 type;                   /* 0x54 */
    s32 yaw;                    /* 0x58 */
    u8 pad5C[4];
    s32 state;                  /* 0x60: 0-3 */
} DoorTrigger;

/* A character or enemy as the door-approach code sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x02: 0 walking through, 1 waiting, 2 other kinds that open doors */
    u8 character;               /* 0x03 */
    u8 pad4[0x38 - 4];
    f32 pos[3];                 /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                    /* 0x092 */
    u8 pad94[0xAB8 - 0x94];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 padABA;
    s8 doorModel;               /* 0xABB */
    f32 startPos[3];            /* 0xABC: where it was when it reached the door */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
} DoorActor;

extern DoorTrigger *gZoneList;
extern u8 D_00470090[];
extern u8 gDoorOpen[];
extern f32 gDoorStandOffsets[][3];
extern f32 gDoorWalkOffsets[][3];
void RoomCamera_SetOverride(s8 s);

#define DOOR_MATRIX(d) ((f32 *)(D_00470090 + ((d)->model << 6) + 0xB20))
#define DOOR_REACH 168.0f

/* Answers the bits of flag word `set` that are in `mask` (not 0: at least one is on). func_00550220 and
   RoomCounter_Decrease use it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) a small helper in place of a plain "&", so the
   two values are used in the original's order; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}

/* Starts character `a` walking through door `doorId` (a door switch zone): places it at the door, then picks its door
   move (a row of the door-animation table) and the offset it starts from by its type, the door's state (0 shut,
   1 open, 2 nothing, 3 locked) and its shape, and notes where it began. Char_StartDoorOrPose (kinds 1 and 5) and
   Switch_PlaceById call it; the player sees the character go through the door.
   - A player (type 0): it marks the door as used in the room's world state when it is this console's player. Door
     shut: the push-open move (the shape's row + 1), or the shape's row + 0x1F when the door was opened before or
     `opener` is 5 (a player opening it); open: walk through (0x1A); locked: the locked move (0x29). Moves 0x2F and
     0x30 are the open and locked moves when `opener` is 5. When gGame's byte 0x64 (seen here as D_0048BFC4; what sets
     it is not known yet) is on, it only takes the stand offset.
   - A non-player character (type 1): always the push-open move.
   - An enemy (type 2): only zombies (1), type 0x29, alpha hunters (0x16) and Thanatos (0x2B) use doors; a shut door
     gives move 7 when it is open in the world state, `opener` is 5 or it was opened before, else the push-open move.
   Games: File 1 only.
   Versions: Japanese. */
void func_00550220(u8 opener, s32 doorId, DoorActor *a) {
    DoorTrigger *z;
    DoorTrigger *door;
    f32 offset[3]; /* left unset for an actor type above 2, as in the original */

    if (gFreeZoneCount == 0x80) {
        return;
    }
    door = NULL;
    /* find the door's zone (zone kind 0 with this id); match: (kept this way to rebuild the original exactly) the
       loop moves on in each branch, as the original does */
    z = gZoneList;
    while (z != NULL) {
        if (z->kind != 0) {
            z = z->next;
            continue;
        }
        if (z->id != (doorId & 0xFF)) {
            z = z->next;
            continue;
        }
        door = z;
        z = z->next;
    }
    if (door == NULL) {
        return;
    }
    /* Found the door: start the character at the door's place, then pick its motion by its type. */
    flmatGetTrans(a->pos, DOOR_MATRIX(door));

    switch (a->type) {
    /* Type 0, a player: the door's state picks the move (0 shut, 1 open: walk through, 3 locked). */
    case 0:
        if (D_0048BFC4[0] != 0) {
            flvecApplyMat33(offset, gDoorStandOffsets[door->type], DOOR_MATRIX(door));
            break;
        }
        a->doorModel = door->model;
        if (a->character == gGame.playerNo) {
            gWorldState.rooms[gOptionsScenario[1]][1] |= (u16)(1 << door->id);
        }
        switch (door->state) {
        case 0:
            FlagWord_ClearTold(gOptionsScenario[1], door->id, 3);
            FlagWord_ClearTold(door->room2, door->id2, 3);
            if (IsFlagged(gWorldState.rooms[gOptionsScenario[1]][2], 1 << door->id)) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
                RoomCamera_SetOverride(2);
            }
            break;
        /* the door is open: walk through */
        case 1:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = 0x2F;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x1A;
                RoomCamera_SetOverride(2);
            }
            break;
        /* door state 2: no move */
        case 2:
            break;
        /* the door is locked */
        case 3:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = 0x30;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x29;
                RoomCamera_SetOverride(2);
            }
            break;
        }
        if (a->motion == 0x1A || a->motion == 0x29) {
            flvecApplyMat33(offset, gDoorWalkOffsets[door->shape], DOOR_MATRIX(door));
        } else {
            flvecApplyMat33(offset, gDoorStandOffsets[door->shape], DOOR_MATRIX(door));
        }
        break;
    /* Type 1, a non-player character: always the push-open move. */
    case 1:
        a->doorModel = door->model;
        a->motion = D_0023A8F0[door->shape] + 1;
        flvecApplyMat33(offset, gDoorStandOffsets[door->shape], DOOR_MATRIX(door));
        break;
    /* Type 2, an enemy: only the four door-using types go on. */
    case 2:
        if (a->character != 1 && a->character != 0x29 && a->character != 0x16 && a->character != 0x2B) {
            return;
        }
        a->doorModel = door->model;
        switch (door->state) {
        case 0:
            if (gDoorOpen[door->id * 0x60] != 0 || opener == 5
                || IsFlagged(gWorldState.rooms[gOptionsScenario[1]][2], 1 << door->id)) {
                a->motion = 7;
                a->reach = DOOR_REACH;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
            }
            break;
        case 1:
            a->reach = DOOR_REACH;
            a->motion = 0x1A;
            break;
        case 2:
            break;
        case 3:
            a->reach = DOOR_REACH;
            a->motion = 0x29;
            break;
        }
        /* the start offset (Thanatos walking through uses the walk offsets); match: (kept this way to rebuild the
           original exactly) the call for D_006D76C0 is written twice, as the original has it */
        if (a->character == 0x2B) {
            if (a->motion == 0x1A || a->motion == 0x29) {
                flvecApplyMat33(offset, gDoorWalkOffsets[door->shape], DOOR_MATRIX(door));
            } else {
                flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
            }
        } else {
            flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
        }
        break;
    }
    /* Move it by the start offset, face the door and remember where it began. */
    Vec3_Add(a->pos, a->pos, offset);
    a->yaw = a->doorYaw = door->yaw;
    *(Vec3 *)a->startPos = *(Vec3 *)a->pos;
    a->atDoor = 1;
}

/* A player character as the ready-weapon action sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 pad3[5];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x10 - 0xC];
    s16 repeat;             /* 0x010: frames until the next repeat */
    u8 pad12[0x24 - 0x12];
    s32 target;             /* 0x024: the aim's target */
    u8 pad28[0xB98 - 0x28];
    u8 character;           /* 0xB98 */
    u8 padB99[2];
    u8 condition;           /* 0xB9B */
    u8 padB9C[0xBA4 - 0xB9C];
    s32 flags;              /* 0xBA4 */
    u8 padBA8[0xBCD - 0xBA8];
    u8 unkBCD;              /* 0xBCD */
    u8 padBCE[0xC7C - 0xBCE];
    u8 item;                /* 0xC7C: the item in hand (0: none) */
    u8 padC7D[0xCA8 - 0xC7D];
    u16 weapon;             /* 0xCA8: the held weapon's kind */
    u8 padCAA[0xCDC - 0xCAA];
    u8 aimSlot;             /* 0xCDC: 0xFF none */
    u8 padCDD[0xF78 - 0xCDD];
    Ctrl ctrl;              /* 0xF78 */
} ReadyActor;

/* A weapon kind's record (0x44 bytes). */
typedef struct {
    u32 flags;              /* 0x00 */
    u8 unk4;
    u8 kind;                /* 0x05: 0xC for the kind with no aim pose */
    u8 pad6[0x44 - 6];
} WeaponInfo;

extern WeaponInfo gWeapons[];
void Char_SaveStart(DrawObjFull *o);
s32 Char_StartOwnSpecialStep(DrawObjFull *o);
s32 Item_SelectUseAction(DrawObjFull *o);

#define START_ACTION(o, step) \
    do { \
        (o)->act[0] = 2; \
        (o)->act[1] = (step); \
        (o)->act[2] = 0; \
        (o)->act[3] = 0; \
        Char_SaveStart(o); \
    } while (0)
/* A player's ready-weapon check, every frame while they hold a weapon ready. In order: it answers 1 when the player
   steps into a zone or stops; when the aim button is let go it starts step 7 of action 2 (lower the weapon); a used-up
   item in the hand is dropped from it; the confirm button may start an item use; the run button may start the
   character's own special step; the use-item button with a target in reach starts step 0xA (the aim at it). For
   Alyssa, Mark and Kevin it counts down the delay before a held repeat shot (by character, halved at 30 frames a
   second). Then forward starts step 5 and back step 6; otherwise it tilts the gun with the aim. Answers 1 when it
   started another action. The aim check and the break-off steps call it (Char_StepAimCheck, Npc_BreakOffAction4).
   A draft: it does not rebuild the original yet (the first 0x16C bytes match; the original has 16 more machine steps
   after that), so the game uses the original's code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
s32 Char_StepReadyWeapon(ReadyActor *o) {
    s32 character;
    s32 item;
    WeaponInfo *weapon;

    if (o->act[1] == 1 && o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle((Character *)o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        START_ACTION((Character *)o, 7);
        return 1;
    }
    item = o->item;
    if (item != 0 && gRoomItems[(u8)item].active == 0) {
        Char_TakeOutItem((Character *)o, item);
        o->item = 0;
    }
    o->weapon = Char_GetHeldWeaponKind((Character *)o);
    if ((o->ctrl.pressed & CTRL_CONFIRM)
            && Item_SelectUseAction((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && Char_StartOwnSpecialStep((Character *)o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        o->target = Char_PickAimTarget((Character *)o);
        if (o->aimSlot != 0xFF) {
            START_ACTION((Character *)o, 0xA);
            return 1;
        }
    }

    character = o->character;
    if (o->act[1] == 1 &&
        (character == CHARACTER_ALYSSA || character == CHARACTER_MARK || character == CHARACTER_KEVIN)) {
        switch (o->act[2]) {
        case 0:
            o->repeat = gOptionsHalfRate[0] != 0 ? D_006D5700[character] / 2.0f : D_006D5700[character];
            break;
        case 0xB:
            if (character == CHARACTER_MARK) {
                if (o->unkBCD != 1 || !(gWeapons[o->weapon].flags & 0x10000)) {
                    break;
                }
            } else if (o->unkBCD != 1 || o->condition >= CONDITION_DANGER || !(gWeapons[o->weapon].flags & 0x800)
                    || gRoomItems[o->item].count == 0) {
                break;
            }
            if (o->repeat > 0) {
                o->repeat--;
            } else if (!(o->flags & 0x800)) {
                o->act[2] = 0xC;
            }
            break;
        }
    }

    switch (o->ctrl.cur & 0xC) {
    case 8:
        START_ACTION((Character *)o, 5);
        return 1;
    case 4:
        START_ACTION((Character *)o, 6);
        return 1;
    default:
        weapon = &gWeapons[o->weapon];
        if (weapon->kind != 0xC) {
            Player_UpdateGunElevation((Character *)o, (weapon->flags & 2) ? 1 : 0);
        }
        return 0;
    }
}
#endif


/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The two tasks a spawning task waits on. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *tasks[2];     /* 0x74 of the owner */
} SlotChildren;
typedef struct {
    u8 pad0[0x60];
    SlotChildren children;  /* 0x60 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern u8 D_00470090[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);

/* Adds two numbers; the light puzzle and the door slide add through it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) a small helper in place of a plain sum, so the
   two values are used in the original's order; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

extern s16 D_00700090[];        /* per hit code: its base percentage */

/* Works out the damage of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it asks
   for (0 to 2, written to `reactionOut`). Called by the hit sweeps (combat/hit_sweeps_f1.c) when a hit lands; the
   player sees the victim flinch or fall by the reaction.
   Steps:
   - hit codes 200 and up use the record's own power and reaction (times the victim's damage scale);
   - codes 0x80 to 0xC7 do no damage;
   - otherwise the distance picks a band: under 200 game units, under 600, or further;
   - the attacker's own table (by its kind) gives a percentage and the reaction for that code and band (no table:
     100 percent, reaction 0); the damage is the code's base (D_00700090) times that percentage;
   - Mark (character 1) takes 1.5 times the damage from nine hit codes (0x22, 0x23, 0x26, 0x27, 0x29, 0x2A, 0x35 to
     0x37; which attacks those are is not known yet);
   - times the victim's damage scale and `scale`, kept within -32767 to 32767;
   - a hit scaled up (scale above 1) asks for a stronger reaction (one class up, at most 2).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Hit_ComputeDamage(ContactActor *attacker, ContactActor *victim,
                                                                ContactRecord *rec, u8 *reactionOut, f32 scale) {
    f32 dist;
    f32 value;
    s16 band;
    s16 percent;
    s16 damage;
    s32 result;
    s16 *entry;
    s16 *table;
    u8 code = rec->code;

    /* codes 200 and up carry their own power and reaction */
    if (code >= 200) {
        *reactionOut = rec->reaction;
        return (s32)((f32)rec->power * victim->damageScale);
    }
    /* codes 0x80 to 0xC7 do no damage */
    if (code > 0x7F) {
        *reactionOut = 0;
        return 0;
    }
    /* the distance band: under 200 game units, under 600, further */
    dist = flvecCalcDistance(attacker->pos, victim->pos);
    if (dist < 200.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    /* the attacker's percentage and reaction for this code and band */
    table = D_00707390[attacker->kind];
    if (table != NULL) {
        entry = &table[(band + rec->code * 3) * 2];
        percent = entry[0];
        *reactionOut = entry[1];
    } else {
        *reactionOut = 0;
        percent = 100;
    }
    {
        s16 basePercent = D_00700090[rec->code];

        damage = basePercent * percent / 100;
    }
    /* Mark takes 1.5 times the damage from these codes */
    if (victim->type == 0 && victim->character == 1) {
        u8 c = rec->code;
        switch (c) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            damage = 1.5f * damage;
            break;
        }
    }
    /* the victim's damage scale and the hit's own scale, kept within the range of the health number */
    value = (f32)damage * victim->damageScale;
    value *= scale;
    value = value < (f32)-0x7FFF ? (f32)-0x7FFF : (value > (f32)0x7FFF ? (f32)0x7FFF : value);
    result = (s16)value;
    /* a hit scaled up asks for a stronger reaction */
    if (!(scale <= 1.0f) && *reactionOut < 2) {
        (*reactionOut)++;
    }
    return result;
}

/* As Hit_ComputeDamage, for the attackers whose table is the shared one D_007074B0 (by hit code and distance band,
   no table per attacker). Codes 200 and up give their own power unscaled; 0x80 to 0xC7 do no damage; then the
   distance band (under 200 game units, under 600, further), the table's percentage, Mark's 1.5 times for nine codes,
   the scales and the range limit, and a stronger reaction for a hit scaled up, all as in Hit_ComputeDamage. Called by
   the hit sweeps (combat/hit_sweeps_f1.c) when a hit lands.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Hit_ComputeDamageFromFlatTable(ContactActor *attacker, ContactActor *victim,
                                                                ContactRecord *rec, u8 *reactionOut, f32 scale) {
    f32 dist;
    f32 value;
    s16 band;
    s16 percent;
    s16 damage;
    s32 result;
    s16 *entry;
    u8 code = rec->code;

    /* codes 200 and up carry their own power and reaction */
    if (code >= 200) {
        *reactionOut = rec->reaction;
        return rec->power;
    }
    if (code > 0x7F) {
        *reactionOut = 0;
        return 0;
    }
    /* the distance band, then the shared table's percentage and reaction */
    dist = flvecCalcDistance(attacker->pos, victim->pos);
    if (dist < 200.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    entry = &D_007074B0[(band + rec->code * 3) * 2];
    percent = entry[0];
    *reactionOut = entry[1];
    {
        s16 basePercent = D_00700090[rec->code];

        damage = basePercent * percent / 100;
    }
    /* Mark takes 1.5 times the damage from these codes */
    if (victim->type == 0 && victim->character == 1) {
        u8 c = rec->code;
        switch (c) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            damage = 1.5f * damage;
            break;
        }
    }
    /* the scales, the range limit, and a stronger reaction for a hit scaled up */
    value = (f32)damage * victim->damageScale;
    value *= scale;
    value = value < (f32)-0x7FFF ? (f32)-0x7FFF : (value > (f32)0x7FFF ? (f32)0x7FFF : value);
    result = (s16)value;
    if (!(scale <= 1.0f) && *reactionOut < 2) {
        (*reactionOut)++;
    }
    return result;
}

/* A thrown pose effect (a pose work record) as its flight task sees it. */
typedef struct {
    u8 pad0[5];
    u8 unk5;                /* 0x005: which entry of D_006D5610 it follows */
    u8 pad6[2];
    u8 step;                /* 0x008: 0 start, 1 fly, 2 wait, 3 and up release */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left to fly */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    f32 mtx[16];            /* 0x050 */
    u8 pad90[0xF0 - 0x90];
    f32 speed;              /* 0x0F0 */
    u8 padF4[0x114 - 0xF4];
    u8 unk114[2];
    u8 flags115;            /* 0x115: bit 0 hides it */
    u8 unk116;              /* 0x116: 1 and 2 may make a sound */
    u8 unk117[4];           /* 0x117: all 0xFF when free */
    u8 pad11B[0x188 - 0x11B];
    u8 unk188;              /* 0x188 */
} PoseShot;

/* What a thrown effect becomes when it hits: per entry, the hit kind it answers to, the descriptor that replaces it and
   a packed sound. */
typedef struct {
    u8 match;
    u8 next;
    u8 sound;
} ShotReplacement;

extern ShotReplacement D_006D5610[6];
void route_packed_sound_byte(DrawObjFull *o, u8 sound);
void Sound_StartFromBank(PoseShot *o, s32 descriptor, s32 mode);
void Shot_HideAndFree(u8 *o);
/* Shot kind 15, every frame while it flies (from Shot_Update): moves the shot forward 50 game units a frame along its
   facing for up to 60 frames (2 seconds at 30 a second). When that time runs out it is freed. When it hits something
   (its byte 0x116 is set), the replacement table (D_006D5610) may name what it becomes for its kind: a new shot
   (numbers from 0x64 on) that plays its sound, with a white flash of light for 0x6B; with no replacement it is freed.
   A sound from the table may also play on the hit.
   A draft: it does not rebuild the original yet (123 machine words differ: the loop's early exit and the clearing
   of the step are laid out differently), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Shot_FlyStraightThenReplace(PoseShot *o) {
    f32 step[3] = { 0.0f, 0.0f, 0.0f };
    u8 i;

    switch (o->step) {
    case 0:
        o->speed = 50.0f;
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        o->step++;
        o->life = 0x3C;
        Effect_NewFollowing1A((Character *)o);
        break;
    case 1:
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        step[2] = o->speed;
        flvecApplyMat33_2(step, o->mtx);
        o->pos[0] += step[0];
        o->pos[1] += step[1];
        o->pos[2] += step[2];
        o->life--;
        if (o->life <= 0) {
            o->step = 3;
            o->flags115 |= 1;
            break;
        }
        if (o->unk116 == 0) {
            break;
        }
        for (i = 0; i < 6; i++) {
            if (o->unk5 == D_006D5610[i].match) {
                if (o->unk117[0] == 0xFF && o->unk117[1] == 0xFF && o->unk117[2] == 0xFF && o->unk117[3] == 0xFF
                    && o->unk188 == 0 && (o->unk116 == 1 || o->unk116 == 2)) {
                    route_packed_sound_byte((Character *)o, D_006D5610[i].sound);
                }
                i = D_006D5610[i].next;
                break;
            }
        }
        if (i >= 0x64) {
            o->step = 2;
            o->flags115 &= ~1;
            Sound_StartFromBank(o, i, 0);
            if (i == 0x6B) {
                Light_SpawnWhiteAt(o->pos);
            }
        } else {
            o->step = 3;
            o->flags115 |= 1;
        }
        break;
    case 2:
        o->step = 3;
        o->flags115 |= 1;
        break;
    default:
        Shot_HideAndFree((u8 *)o);
        break;
    }
}
#endif

/* A character or enemy standing in a door's trigger zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 padAB8[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    u8 padABB;
    f32 startPos[3];            /* 0xABC */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xAEA - 0xAD2];
    s16 unkAEA;                 /* 0xAEA */
    u8 padAEC[0xB99 - 0xAEC];
    u8 unkB99;                  /* 0xB99 */
    u8 padB9A[0x102D - 0xB9A];
    s8 unk102D;                 /* 0x102D */
    u8 pad102E[0x115C - 0x102E];
    s8 unk115C;                 /* 0x115C */
} ZoneActor;

/* A door's trigger zone of kind 1 as the interaction code reads it. */
typedef struct {
    u8 pad0[0x34];
    ZoneActor *who;             /* 0x34 */
    u8 pad38[8];
    s32 id;                     /* 0x40 */
    s32 room2;                  /* 0x44 */
    s32 id2;                    /* 0x48 */
    u8 pad4C[0x5C - 0x4C];
    f32 pos[3];                 /* 0x5C */
    s32 yaw;                    /* 0x68 */
    u32 kind;                   /* 0x6C */
    u8 pad70[0x84 - 0x70];
    u16 flagRef;                /* 0x84: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
    s8 unk86;
    u8 pad87;
    s8 unk88;                   /* 0x88 */
} ProxyZone;

extern u8 D_006D6D70[];         /* per zone kind: its motion */
s32 is_locally_controlled_actor(void *o);
void set_missing_session_flag(s32 kind, s32 number);
/* Zone kind 1, run when a character stands in a door's zone (trigger_zones.c): hands it its door: the door's id, the
   move for the zone's kind (D_006D6D70), its facing and where to start. Our own character also notes the room it goes
   to (and the door it arrives at there), and raises the zone's flag once; a non-player character also gets the door
   and room on the other side. The zone's kind (0 to 8) picks the start spot: 0, 7 and 8 the zone's own place (8 with
   no reach), 1 an offset by the character's size class (D_006D7740), 2 to 5 another offset (D_006D7760).
   A draft: it does not rebuild the original yet (42 machine words differ: the original writes the repeated stores of
   each case in another order), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Zone_StartDoorWalkFromKind1(ProxyZone *z) {
    ZoneActor *a = z->who;
    f32 mat[16];
    f32 offset[3];

    switch (a->type) {
    case 0:
        a->doorId = z->id + 0x10;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        if (is_locally_controlled_actor(a) != 0) {
            gGame.unk35 = z->id2;
            gGame.unk37 = 2;
            gOptionsScenario[3] = gOptionsScenario[0];
            gOptionsScenario[4] = z->room2;
        }
        break;
    case 1:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        a->unk102D = z->id2;
        a->unk115C = z->room2;
        break;
    case 2:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        break;
    }

    switch (z->kind) {
    case 0:
        a->unkAEA = 0;
        /* fall through */
    case 7:
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 168.0f;
        break;
    case 8:
        a->unkAEA = 0;
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 0.0f;
        break;
    case 1:
        a->doorYaw = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, (Mat44 *)mat);
        flvecApplyMat33(offset, D_006D7740[a->unkB99], mat);
        Vec3_Add(a->startPos, z->pos, offset);
        break;
    case 2:
    case 4:
    case 3:
    case 5:
        a->doorYaw = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, (Mat44 *)mat);
        flvecApplyMat33(offset, D_006D7760[a->unkB99], mat);
        Vec3_Add(a->startPos, z->pos, offset);
        a->reach = 168.0f;
        break;
    }

    if (a->type == 0 && a->kind == gGame.playerNo && z->unk88 == 1) {
        z->unk88 = -1;
        set_missing_session_flag((s32)(z->flagRef & 0xF000) >> 12, z->flagRef & 0x1FF);
    }
}
#endif

/* A door's definition as the zone code reads it. */
typedef struct {
    u8 pad0[0x40];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix */
    u8 pad50[0x58 - 0x50];
    s32 yaw;                    /* 0x58 */
    u8 pad5C[0x73 - 0x5C];
    s8 call;                    /* 0x73: 1 until its session flag is raised */
    u16 flagRef;                /* 0x74: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
} DoorDef;

/* A character or enemy standing in a kind 0 door zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 pad4[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    s8 doorModel;               /* 0xABB */
    u8 padABC[0xAC8 - 0xABC];
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    u8 unkAD1;                  /* 0xAD1 */
} DoorZoneActor;

/* A door's trigger zone of kind 0 and the one standing in it. */
typedef struct {
    u8 pad0[0x34];
    DoorZoneActor *who;         /* 0x34 */
    u8 pad38[8];
    DoorDef *door;              /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 shape;                  /* 0x54: its entry in D_0023A8F0 */
} DoorProxyZone;

/* Runs when a character touches a door's trigger zone (zone type 0x84, from trigger_zones.c). This console's player
   gets the door's push-open move and facing; it marks the door as seen in the world state and notes the room it is
   going to and the door there (gGame's byte 0x37 is set to 5; the kind-1 door zone sets 2; what the number tells the
   room change is not known yet). An enemy (type 2) gets door move 7 and the door. Non-player characters and other
   players do nothing. The door's flag is raised once, for this console's player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void DoorZone_TouchPrompt(DoorProxyZone *z) {
    DoorDef *door = z->door;
    DoorZoneActor *a = z->who;

    switch (a->type) {
    case 0:
        if (a->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(a) != 0) {
            gOptionsScenario[3] = gOptionsScenario[0];
            gOptionsScenario[4] = door->room2;
            gGame.unk35 = door->id2;
            gGame.unk37 = 5; /* (the kind-1 door zone sets 2; what reads it is not known yet) */
            gWorldState.rooms[gOptionsScenario[1]][1] |= (u16)(1 << door->id);
        }
        a->reach = 168.0f;
        a->motion = D_0023A8F0[z->shape] + 0x1F;
        a->atDoor = 1;
        a->unkABA = 1;
        a->doorId = door->id;
        a->unkAD1 = 0xFF;
        break;
    case 1:
        return;
    case 2:
        a->motion = 7;
        a->atDoor = 1;
        a->reach = 168.0f;
        a->unkAD1 = 0xFF;
        break;
    }
    a->doorYaw = (u16)(door->yaw - 0x8000);
    a->doorModel = door->model;
    if (a->type == 0 && a->kind == gGame.playerNo && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((door->flagRef & 0xF000) >> 12, door->flagRef & 0x1FF);
    }
}

extern u8 gNetMsg[];
void encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);
void Enemy_PublishNetMessage(Thing *t);

/* Online only, for an enemy that is not scripted: records the enemy's new room in its set entry and sends the change
   to the other players as message `kind`; message 0x33 also carries the room and the place the set was last at.
   It clears the set's entry place (byte 0x24) and byte 0x39. Leechman_LeaveRoomStep calls it when a Leechman leaves
   the room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void EnemySet_RecordRoomChangeAndTell(Thing *t, s32 room, s8 kind) {
    EnemySet *rec;
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && t->scripted != 1) {
        gNetMsg[0] = kind;
        gNetMsg[1] = gEnemyMessageLengths[kind];
        gNetMsg[3] = t->set;
        rec = &gEnemySets[t->set];
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        switch (kind) {
        case 0x33:
            gNetMsg[4] = room;
            gNetMsg[5] = 0;
            spare = 0;
            encode_float_xyz(pos, &gNetMsg[6], 0, &spare);
            break;
        }
        rec->room = room;
        rec->unk23[1] = 0; /* its entry place (byte 0x24) */
        rec->unk39 = 0;    /* byte 0x39 (what it holds is not known yet) */
        Enemy_PublishNetMessage(t);
    }
}

/* What sampling a piece's scene track gives: where it is, how big it is and how it is turned. */
typedef struct {
    f32 translation[3];
    f32 scale[3];
    s16 angle[4];
} PieceChannels;

/* A joint effect's program record, as the piece builder reads it. */

/* A piece the effect draws: its colour, position, angles and scale. */
typedef struct {
    u8 pad0[0xC];
    f32 color[3];           /* 0x0C */
    u8 pad18[0x24 - 0x18];
    f32 pos[3];             /* 0x24 */
    s16 angle[4];           /* 0x30 */
    f32 scale[3];           /* 0x38 */
} EffectPiece;

void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out, u16 group, s32 index);
typedef struct Obj250L Obj250L;
typedef struct PieceScalePart PieceScalePart;
void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st);
void Effect_SampleTextureOffsets(JointProgram *p, EffectPiece *piece, u16 group, s32 index);
void Effect_PushPartTowardCamera(JointProgram *p, EffectPiece *piece, f32 distance);
/* Fills one piece of an effect from the effect's track (the list of values the piece follows over time) at `index`
   (counted from 1; 0 or no piece: nothing, answers 0): its place (with the effect's own offset, turned with the
   effect when it rides on something), colour, angles and size. Unless the effect has mark 0x80, the piece is pulled
   20 game units toward the camera (Effect_PushPartTowardCamera), so it draws in front of what it sits on; with the
   mark it turns by the effect's spin instead. Answers 1 when it filled the piece. The effect steps call it each frame
   for each piece (func_005426E0 and Effect_TurnParts in not_sorted_yet.c).
   A draft: it does not rebuild the original yet (109 machine words differ), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
s32 Effect_FillPieceFromTrack(JointProgram *p,
        EffectPiece *piece, s32 index) {
    PieceChannels ch;
    f32 offset[3];
    s32 i;

    if (piece == NULL || index == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        ch.translation[i] = 0.0f;
        ch.scale[i] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        ch.angle[i] = 0;
    }
    Effect_SampleTrackPose(p, &ch, p->trackGroup, index - 1);
    Eff_SamplePieceChannels((Obj250L *)p, (PieceScalePart *)piece);
    Effect_SampleTextureOffsets(p, piece, p->trackGroup, index - 1);
    if (!(p->matrix != NULL)) {
        offset[0] = ch.translation[0];
        offset[1] = ch.translation[1];
        offset[2] = ch.translation[2];
    } else {
        flvecApplyMat33(offset, ch.translation, p->matrix);
    }
    piece->pos[0] = p->pos[0] + offset[0];
    piece->pos[1] = p->pos[1] + offset[1];
    piece->pos[2] = p->pos[2] + offset[2];
    piece->color[0] = p->color[0];
    piece->color[1] = p->color[1];
    piece->color[2] = p->color[2];
    if (!(p->flags & 0x80)) {
        piece->pos[0] += p->camOffset[0];
        piece->pos[1] += p->camOffset[1];
        piece->pos[2] += p->camOffset[2];
        Effect_PushPartTowardCamera(p, piece, 20.0f);
        piece->pos[0] -= p->camOffset[0];
        piece->pos[1] -= p->camOffset[1];
        piece->pos[2] -= p->camOffset[2];
    } else {
        ch.angle[2] += p->spin;
    }
    piece->angle[0] = ch.angle[0];
    piece->angle[1] = ch.angle[1];
    piece->angle[2] = ch.angle[2];
    piece->angle[3] = ch.angle[3];
    piece->scale[0] = ch.scale[0];
    piece->scale[1] = ch.scale[1];
    piece->scale[2] = ch.scale[2];
    return 1;
}
#endif

/* A task running the delayed ten-channel curve (its start fields). */
typedef struct {
    u8 pad0[4];
    u8 channelSet;          /* 0x04 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7[9];
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    void *channels;         /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30: its matrix; the translation (pose[12]) is where the task sounds from */
} CurveSpawn;

/* One room pair that opens a scene: the two rooms, the model it uses and a spare byte. */
typedef struct {
    s8 room;
    s8 other;
    s8 model;
    s8 pad;
} RoomPair;

/* The scene work memory gScreenWorkMem points to: its resident data and the table of model slots by scene model. */

/* A 4x4 matrix copied as one block. */

/* Turns `deg` degrees into the game's angle units (0x10000 a full turn), rounded. The dial lock and the turn task use
   it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the full-turn number and the count are kept in
   locals of their own; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
static inline s16 Turn16(u32 deg) {
    f32 turn = 65536.0f;
    u32 count = deg;

    return 0.5f + turn * count / 360.0f;
}

#pragma push
#pragma opt_loop_invariants off
/* A task that spins a room part (a model slot) about its up axis while it lives: from -12 degrees it turns 10 degrees
   the other way (minus 10) each sixtieth of a second (2 steps each frame at 30 a second, 1 in the 60-a-second
   branch). Its owner sets step 2 to stop it; it then writes the turn back to the part and frees itself.
   Job_RunThreePieces starts it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the #pragma above stops the compiler from moving
   the repeat count out of the loop, as the original reads it again on every pass.
   Games: File 1 only.
   Versions: Japanese. */
void Task_TurnRoomModelAboutY(SlotTask *t) {
    f32 rot[16];
    s8 i;
    u8 *base = D_00470090;
    f32 *angle = &t->angle;

    switch (t->step) {
    case 0:
        t->step++;
        angle[0] = -12.0f;
        angle[1] = -10.0f;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            angle[0] += angle[1];
            Mtx_SetAngles(0, (u16)Turn16((u32)truncate_float(angle[0]) & 0xFFFF), 0, (Mat44 *)rot);
            flmatMul33(t->pose, (f32 *)(base + (t->slot << 6) + 0xB20), rot);
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4];
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

/* Adds `rise` to `height`; the lift task adds the curve's height to the part through it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) a small helper in place of a plain sum, so the
   part's height comes first, as in the original; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

#pragma push
#pragma opt_loop_invariants off
/* A task that lifts a room part (one of the room's movable models) up and down along a curve (a list of heights at
   set frames) picked by the task (D_0023B328, by its moveIndex). It steps 2 curve frames each game frame (the curve
   is in 60ths of a second; 1 in the 60-a-second branch). At the last key it gives the part back and ends.
   Job_RunThreePieces starts it; which room part it is is not known yet.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the #pragma above stops the compiler from moving
   the repeat count out of the loop, as the original reads it again on every pass.
   Games: File 1 only.
   Versions: Japanese. */
void Task_LiftRoomModelByCurve(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;
    MoveKey **curves;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0, curves = D_0023B328; i < gOptionsHalfRate[0] + 1; i++) {
            key = &curves[t->moveIndex][t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop


/* A four-digit entry task: which step it is in, the digit under the cursor and the four digits. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x12 - 5];
    s16 cursor;             /* 0x12 */
    s16 digit[4];           /* 0x14 */
} DigitEntry;

extern u32 gMenuPadRepeat[];        /* the buttons pressed this frame */
extern u32 D_0048C020[];        /* the confirm and cancel buttons */
extern u8 *D_0070E2A4[];
void Prompt_ShowMessage(s32 msg, u16 color);
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeEntry_RedrawLine(DigitEntry *j);
/* The three digit-entry functions below are drafts: this C makes 106 machine steps where the original has 104, and
   about 68 machine words differ (the down and left tests and the digit's place are worked out in another order). */
#ifdef NON_MATCHING
/* The code locks' digit entry, one frame: any arrow press plays the click (sound 0xB); up and down change the digit
   under the cursor (0 to `max`, wrapping round), left and right move the cursor, confirm goes to the check step
   (with sound 0xC) and cancel to `cancelStep`; then it redraws the digits with `redraw` and shows message `msg`. The
   game has it written out twice instead (CodeEntry_EditDigitsAndRedrawLine, CodeEntry_EditDigitsAndWriteGlyphs);
   nothing calls this shared form.
   A draft: it does not rebuild the original yet (see the note above), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void CodeEntry_EditDigitsWithRedraw(DigitEntry *j, s32 max, s32 cancelStep, s32 msg,
                                           void (*redraw)(DigitEntry *)) {
    s16 *digit;

    if (gMenuPadRepeat[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (gMenuPadRepeat[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (gMenuPadRepeat[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (gMenuPad.pressed & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad.pressed & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    redraw(j);
    Prompt_ShowMessage(msg, 1);
    Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* Each frame of the four-digit code lock's digit step (Task_RunCodeEntry): CodeEntry_EditDigitsWithRedraw written out,
   with CodeEntry_RedrawLine as the redraw: any arrow press plays the click (sound 0xB); up/down change the digit under
   the cursor (0 to `max`), left/right move the cursor, the confirm button (D_0048C020 bit 0x20) goes to the check
   step with sound 0xC, the cancel button (bit 0x10) to `cancelStep`, then the message shows. A draft in the same
   unfinished block as CodeEntry_EditDigitsWithRedraw, so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void CodeEntry_EditDigitsAndRedrawLine(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    if (gMenuPadRepeat[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (gMenuPadRepeat[0] & 1) {
        j->digit[j->cursor] = j->digit[j->cursor] >= (s16)max ? 0 : j->digit[j->cursor] + 1;
    } else if (gMenuPadRepeat[0] & 2) {
        j->digit[j->cursor] = j->digit[j->cursor] > 0 ? j->digit[j->cursor] - 1 : (s16)max;
    } else if (gMenuPad.pressed & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad.pressed & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    CodeEntry_RedrawLine(j);
    Prompt_ShowMessage(msg, 1);
    Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* The same as CodeEntry_EditDigitsAndRedrawLine (the click on arrow presses included), redrawing with
   CodeEntry_WriteGlyphs (the digit row of Below Freezing Point's code menus). Nothing in the C code calls it. A
   draft in the same unfinished block as CodeEntry_EditDigitsWithRedraw, so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void CodeEntry_EditDigitsAndWriteGlyphs(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    s16 *digit;

    if (gMenuPadRepeat[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (gMenuPadRepeat[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (gMenuPadRepeat[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (gMenuPad.pressed & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad.pressed & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    CodeEntry_WriteGlyphs((Enemy *)j);
    Prompt_ShowMessage(msg, 1);
    Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif
#undef MATS_SLOT
s32 Geom_HeadingTo(const f32 *a, const f32 *b);


#pragma push
#pragma opt_loop_invariants off
/* A task that turns a room part (one of the room's movable models) about its up axis along a curve of angles in
   radians at set frames (D_0023B334, turned into 0x10000 a turn). At the start it sets event flag 0x86 (134), plays
   sound 0xA7 (167) and sets its moveIndex to 3 (this task's curve is fixed, so the number is not used here). It steps
   2 curve frames each game frame (the curve is in 60ths of a second; 1 in the 60-a-second branch). At the end it
   writes the turn back to the part and frees itself. Job_RunDialPuzzle starts it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the #pragma above stops the compiler from moving
   the repeat count out of the loop, as the original reads it again on every pass.
   Games: File 1 only.
   Versions: Japanese. */
void Task_TurnRoomModelByCurve(SlotTask *t) {
    f32 rot[16];
    MoveKey *key;
    f32 yaw;
    s8 i;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->moveIndex = 3;
        EvFlag_PutAsOurs(0x86, 1);
        request_bank2_sound_remapped(NULL, 0xA7);
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B334[t->key];
            yaw = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            yaw += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            Mtx_SetAngles(0, (u16)flConvertRtoS(yaw), 0, (Mat44 *)rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, (f32 *)(base + (t->slot << 6) + 0xB20), rot);
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4];
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

extern u8 gEnemyPool[][0xD90];
s8 Enemy_PickRoutePoint(f32 *out, s8 node, s8 scen);
void EnemySet_ApplyToEnemy(Thing *entity, EnemySet *rec);

/* Online only, for an enemy that is not scripted: moves its set entry to `room`, picks a route point there, sends it
   to the other players (message 0x33: the set, the room, the entry place `kind` and the point) and refreshes the
   enemy the entry is linked to (EnemySet_ApplyToEnemy). The entry also gets `kind` as its entry place (byte 0x24) and
   byte 0x39 cleared. The enemy set route updates call it when an enemy follows you to another room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void EnemySet_MoveToRoomOnline(EnemySet *rec, s32 room, s32 kind) {
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->scripted != 1) {
        if (Enemy_PickRoutePoint(pos, room, rec->room) < 0) {
            pos[0] = rec->pos[0];
            pos[1] = rec->pos[1];
            pos[2] = rec->pos[2];
        }
        gNetMsg[0] = 0x33;
        gNetMsg[1] = 0xE;
        gNetMsg[3] = rec->index;
        spare = 0;
        gNetMsg[4] = room;
        gNetMsg[5] = kind;
        encode_float_xyz(pos, &gNetMsg[6], 0, &spare);
        Session_SendMessage(8, gNetMsg, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = kind; /* its entry place (byte 0x24) */
        rec->unk39 = 0;       /* byte 0x39 (what it holds is not known yet) */
        if (rec->obj != 0xFF) {
            EnemySet_ApplyToEnemy((Thing *)gEnemyPool[rec->obj], rec);
        }
    }
}

/* The three-digit rotary lock task: the dial turns with the pad, each confirmed digit is compared with the
   combination, and three right digits open the lock. */
typedef struct {
    u8 pad0[0xC];
    u8 model;               /* 0x0C */
    u8 padD[3];
    s16 combo[8][3];        /* 0x10: the combinations, three digits each */
    s16 code[3];            /* 0x40: the chosen combination */
    u16 count;              /* 0x46: digits confirmed */
    u8 dial;                /* 0x48: the digit shown */
    u8 hits;                /* 0x49: digits that were right */
    u16 time;               /* 0x4A: frames left in the step */
    s32 slot;               /* 0x4C: the dial's model slot */
} RotaryState;

typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x20 - 5];
    Mat44 mat;              /* 0x20: the dial's matrix */
    RotaryState st;         /* 0x60 */
    u8 padB0[0x100 - 0xB0];
    u8 player;              /* 0x100 */
} RotaryJob;

extern u32 D_00477970[][0x10E0 / 4];
extern u8 D_00470090[];
u8 resolve_resource_byte_id_table32(u8 id);
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);
void Prompt_StartChoice(void *j, s8 side);
s8 Prompt_StepChoice(void *j, s8 yes, s8 no);
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
s32 Player_IsBusy(void);
void Job_Clear(void *j);

#define HIDE_DIAL_MODEL(id) \
    j->slot = resolve_resource_byte_id_table32(id); \
    m[0x8A0 + j->slot] &= 0x7F;

/* The three-digit dial lock: once world flag 0x46 is set (bit 0x40 of gWorldState.flags[2]), you turn a dial on the
   room part left and right (36 degrees a digit, 10 digits a turn) and confirm each digit; three right digits open it
   within 5 minutes (9000 frames at 30 a second). It also opens at once when bit 0x4000 of D_0048ADCC is on (what
   sets that is not known yet). The code is one of 327, 980, 104 and 665, picked by world flags 0x20 to 0x23 (bits 1,
   2, 4 and 8 of gWorldState.flags[1]). Opening sets event flag 0x1EE and player flag 0x6E; a wrong code shows message
   0x21; cancel asks first. Our player hit or busy ends the try. A reset hides the ten dial lights. A room script
   starts it as a job of Outbreak or Hellfire (kind 21 of their job table D_006D5CD0); it then runs every frame until
   it ends; which room it is in is not known yet.
   Steps: 0 fill the code table; 1 wait for the world flag; 3 pick the code and take hold of the dial part;
   4 turn the dial (left/right), confirm a digit (into 8) or cancel (into 5); 5 the quit question;
   6 reset to step 0 (a fail or quit; player flags 0x46/0x47); 7 opened: 2 seconds, then the flags; 8 a digit's
   light blinks for 40 frames; 9 end.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunDialLock(RotaryJob *job) {
    RotaryState *j = &job->st;
    u8 *m = D_00470090;
    f32 rot[16];
    s16 mode;
    u16 left;
    u8 digit;
    s32 bits;
    s32 *src;
    s32 *dst;
    s32 n;

    if ((D_00477970[gGamePlayerNo[0]][0] & 0x20000)
            || Player_IsBusy()) {
        job->step = 6;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        j->combo[0][0] = 3;
        j->combo[0][1] = 2;
        j->combo[0][2] = 7;
        j->combo[1][0] = 3;
        j->combo[1][1] = 2;
        j->combo[1][2] = 7;
        j->combo[2][0] = 9;
        j->combo[2][1] = 8;
        j->combo[2][2] = 0;
        j->combo[3][0] = 9;
        j->combo[3][1] = 8;
        j->combo[3][2] = 0;
        j->combo[4][0] = 1;
        j->combo[4][1] = 0;
        j->combo[4][2] = 4;
        j->combo[5][0] = 1;
        j->combo[5][1] = 0;
        j->combo[5][2] = 4;
        j->combo[6][0] = 6;
        j->combo[6][1] = 6;
        j->combo[6][2] = 5;
        j->combo[7][0] = 6;
        j->combo[7][1] = 6;
        j->combo[7][2] = 5;
        j->dial = 0;
        return;
    case 1:
        if (gWorldState.flags[2] & 0x40) {
            job->step = 3;
        }
        break;
    case 3:
        job->step = 4;
        bits = gWorldState.flags[1];
        if (bits & 1) {
            mode = 0;
        }
        if (bits & 2) {
            mode = 2;
        }
        if (bits & 4) {
            mode = 4;
        }
        if (bits & 8) {
            mode = 6;
        }
        {
            s32 pick = (s16)(mode + (random_number(0) & 1));

            j->code[0] = j->combo[pick][0];
            j->code[1] = j->combo[pick][1];
            j->code[2] = j->combo[pick][2];
        }
        j->dial = 0;
        j->time = 9000;
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_pose((u8)j->slot, &job->mat);
        return;
    case 4:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 6;
            return;
        }
        if (D_0048ADCC[0] & 0x4000) {
            job->step = 7;
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9B);
            return;
        }
        if (j->count == 3) {
            if (j->hits == 3) {
                job->step = 7;
                j->time = 0x3C;
                request_bank2_sound_remapped(0, 0x9B);
                return;
            }
            job->step = 6;
            display_at_most_two_indexed_resource(0x21, 0x28, 4);
            return;
        }
        if (gMenuPad.pressed & 4) {
            digit = j->dial - 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 9;
            }
            request_bank2_sound_remapped(0, 0xBA);
        } else if (gMenuPad.pressed & 8) {
            digit = j->dial + 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 0;
            }
            request_bank2_sound_remapped(0, 0xBA);
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 8;
            j->time = 0x28;
            if (j->code[j->count] == j->dial) {
                j->hits++;
            }
            j->count++;
            request_bank2_sound_remapped(0, 0xBB);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 5;
            Prompt_StartChoice(job, 1);
        }
        Mtx_SetAngles(0, 0, (u16)Turn16((u16)(j->dial * 0x24)), (Mat44 *)rot);
        flmatMul33(job->mat.m[0], (f32 *)(m + 0xB20 + (j->slot << 6)), rot);
        job->mat.m[3][0] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB54 / 4];
        job->mat.m[3][2] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB58 / 4];
        job->mat.m[3][3] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB5C / 4];
        return;
    case 5:
        Prompt_StepChoice(job, 6, 4);
        Prompt_ShowMessageAndConfirm(0x1F, 1);
        return;
    case 6:
        job->step = 0;
        j->count = 0;
        j->hits = 0;
        HIDE_DIAL_MODEL(1);
        HIDE_DIAL_MODEL(2);
        HIDE_DIAL_MODEL(3);
        HIDE_DIAL_MODEL(4);
        HIDE_DIAL_MODEL(5);
        HIDE_DIAL_MODEL(6);
        HIDE_DIAL_MODEL(7);
        HIDE_DIAL_MODEL(8);
        HIDE_DIAL_MODEL(9);
        HIDE_DIAL_MODEL(10);
        if (gWorldState.flags[2] & 0x40) {
            PlayerFlag_Put(0x46, 0, job->player);
            PlayerFlag_Put(0x47, 1, job->player);
        }
        break;
    case 7:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 9;
            EvFlag_PutAsOurs(0x1EE, 1);
            PlayerFlag_Put(0x6E, 1, job->player);
        }
        break;
    case 8:
        j->time--;
        if (j->time == 0) {
            job->step = 4;
            m[0x8AD] &= 0x7F;
            return;
        }
        if (j->time < 0x28 && j->time > 0) {
            m[0x8AD] |= 0x80;
            if (j->time == 0x25) {
                m[0x8A2 + j->dial] |= 0x80;
            }
            if (j->time == 3) {
                m[0x8A2 + j->dial] &= 0x7F;
            }
        }
        break;
    case 9:
        Job_Clear(job);
        break;
    }
}

/* The sixteen-light grid task: the pad moves a cursor over a 4x4 grid of lights, the confirm button flips the lights
   under the cursor's pattern, and the lock opens when all the lights are on. */
typedef struct {
    s16 sol[8];             /* 0x00: the starting patterns, two per mode */
    u16 mask[16];           /* 0x10: the lights a cursor cell flips */
    u8 cell[4][4];          /* 0x30: the light number under each cursor cell */
    s16 unk40;              /* 0x40 */
    u16 lights;             /* 0x42: the lights that are on */
    u16 before;             /* 0x44: the lights before the last flip */
    u16 cursor;             /* 0x46: the lights the cursor cell flips */
    u16 unk48;              /* 0x48 */
    u8 pad4A[2];
    u8 model;               /* 0x4C */
    u8 pad4D[3];
    s32 slot;               /* 0x50: the grid's model slot */
    u16 time;               /* 0x54: frames left in the step */
} GridState;

typedef struct {
    u8 pad0[3];
    s8 kind;                /* 0x03 */
    s8 step;                /* 0x04 */
    u8 pad5[3];
    s8 tick;                /* 0x08 */
    s8 col;                 /* 0x09 */
    s8 row;                 /* 0x0A */
    u8 padB[0x20 - 0xB];
    Mat44 mat;              /* 0x20: the grid's matrix */
    GridState st;           /* 0x60 */
    u8 padB8[0x100 - 0xB8];
    u8 player;              /* 0x100 */
} GridJob;

void set_remapped_model_slot_style_word(u8 slot, s32 word);
void Room_ResetModelStyles(void);

void Job_RunLightPuzzleB(GridJob *job);
/* The second 4 by 4 light puzzle (as Job_RunLightPuzzle, with other start patterns, other masks and other event
   flags): once world flag 0x4E is set (bit 0x4000 of gWorldState.flags[2]), a start pattern (two per difficulty)
   flashes, then
   you move a cursor with the pad and each press flips the lights around it; all 16 lit within 30 seconds (900
   frames) solves it and sets event flags 0x1EF and 0x11C after 2 seconds. Time out shows message 0x20 and starts
   again; cancel asks first. When it was solved before (world flag 0xDEF: bit 0x8000 of gWorldState.flags[0x6F]) it
   shows the solved lights and ends. A room script starts it as a job of Outbreak or Hellfire (kind 17 of their job
   table D_006D5CD0); it then runs every frame until it ends; which room it is in is not known yet.
   Steps: 0 to 2 set up and wait for the world flag; 3 flash the start pattern (15 frames); 4 start the try;
   5 play (move, flip, time); 6 the quit question; 7 reset to step 0; 8 solved: 2 seconds, then the flags;
   9 the flip animation (8 frames); 10 end; 11 time out: 2 seconds, then reset; 12 solved before: show it; 13 into 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunLightPuzzleB(GridJob *job) {
    GridState *j = &job->st;
    u8 *m = D_00470090;
    u16 a;
    u16 b;
    u16 left;
    s8 n;
    f32 dy;
    f32 dz;
    u16 t;
    s16 i;

    if (D_00477970[gGamePlayerNo[0]][0] & 0x20000) {
        job->step = 7;
    }
    if (gWorldState.flags[0x6F] & 0x8000) {
        job->step = 0xC;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        job->kind = 0xD;
        j->sol[0] = 0;
        j->sol[1] = 0;
        j->sol[2] = -0x6FF7;
        j->sol[3] = 0x6996;
        j->sol[4] = -0x7DBF;
        j->sol[5] = -0xFF1;
        j->sol[6] = 0x6FF6;
        j->sol[7] = -0x661;
        j->mask[0] = 0x13;
        j->mask[1] = 0x27;
        j->mask[2] = 0x4E;
        j->mask[3] = 0x8C;
        j->mask[4] = 0x131;
        j->mask[5] = 0x272;
        j->mask[6] = 0x4E4;
        j->mask[7] = 0x8C8;
        j->mask[8] = 0x1310;
        j->mask[9] = 0x2720;
        j->mask[10] = 0x4E40;
        j->mask[11] = 0x8C80;
        j->mask[12] = 0x3100;
        j->mask[13] = 0x7200;
        j->mask[14] = 0xE400;
        j->mask[15] = 0xC800;
        j->cell[0][0] = 0;
        j->cell[0][1] = 1;
        j->cell[0][2] = 2;
        j->cell[0][3] = 3;
        j->cell[1][0] = 4;
        j->cell[1][1] = 5;
        j->cell[1][2] = 6;
        j->cell[1][3] = 7;
        j->cell[2][0] = 8;
        j->cell[2][1] = 9;
        j->cell[2][2] = 10;
        j->cell[2][3] = 11;
        j->cell[3][0] = 12;
        j->cell[3][1] = 13;
        j->cell[3][2] = 14;
        j->cell[3][3] = 15;
        Room_ResetModelStyles();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        return;
    case 1:
        job->step = 2;
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        return;
    case 2:
        if (gWorldState.flags[2] & 0x4000) {
            job->step = 3;
            job->tick = 0;
        }
        break;
    case 3:
        i = gGameDifficulty[0] * 2;
        j->lights = j->sol[(s16)(i + (random_number(0) & 1))];
        a = j->lights;
        if (++job->tick < 0xF) {
            for (i = 0; i < 16; i++) {
                t = a;
                if ((t & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL + 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = t >> 1;
            }
            return;
        }
        job->step = 4;
        break;
    case 4:
        job->step = 5;
        j->unk40 = 0;
        j->lights = 0;
        j->before = 0;
        j->cursor = j->mask[j->cell[job->row][job->col]];
        i = gGameDifficulty[0] * 2;
        j->lights = j->sol[(s16)(i +(random_number(0) & 1))];
        j->unk48 = j->cursor;
        j->time = 0x384;
        a = j->lights;
        for (i = 0; i < 16; i++) {
            t = a;
            if ((t & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
            a = t >> 1;
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_pose((u8)j->slot, &job->mat);
        return;
    case 5:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            Prompt_ShowMessage(0x20, 0x28);
            j->time = 0x3C;
            return;
        }
        if (D_0048ADCC[0] & 0x8000) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
        }
        if (j->lights == 0xFFFF) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            return;
        }
        if (gMenuPad.pressed & 1) {
            n = job->row - 1;
            job->row = n;
            if (n <= -1) {
                job->row = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad.pressed & 2) {
            n = job->row + 1;
            job->row = n;
            if (n >= 4) {
                job->row = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad.pressed & 4) {
            n = job->col - 1;
            job->col = n;
            if (n <= -1) {
                job->col = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad.pressed & 8) {
            n = job->col + 1;
            job->col = n;
            if (n >= 4) {
                job->col = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 9;
            job->tick = 0;
            j->before = j->lights;
            j->lights = j->lights ^ j->cursor;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 6;
            Prompt_StartChoice(job, 1);
        }
        dy = job->row * 8;
        dz = job->col * 12;
        job->mat.m[3][0] = ((f32 *)((j->slot << 6) + (u32)m))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)((j->slot << 6) + (u32)m))[0xB54 / 4] - dy;
        job->mat.m[3][2] = Offset(((f32 *)((j->slot << 6) + (u32)m))[0xB58 / 4], dz);
        job->mat.m[3][3] = ((f32 *)((j->slot << 6) + (u32)m))[0xB5C / 4];
        return;
    case 6:
        Prompt_StepChoice(job, 7, 5);
        Prompt_ShowMessageAndConfirm(9, 1);
        return;
    case 7:
        job->step = 0;
        job->tick = 0;
        job->col = 0;
        job->row = 0;
        if (gWorldState.flags[2] & 0x4000) {
            PlayerFlag_Put(0x4E, 0, job->player);
            PlayerFlag_Put(0x4F, 1, job->player);
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_pose((u8)j->slot, &job->mat);
        return;
    case 8:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xA;
            play_bank_sound_default(0x9E, 0);
            EvFlag_PutAsOurs(0x1EF, 1);
            EvFlag_PutAsOurs(0x11C, 1);
            return;
        }
        break;
    case 9:
        if (++job->tick < 8) {
            /* match: (kept this way to rebuild the original exactly) the lights are copied into full-size locals
               for this step, as the original does */
            s32 bits;
            s32 before;
            a = j->lights;
            b = j->before;
            for (i = 0; i < 16; i++) {
                bits = a;
                if ((bits & 1) == 1) {
                    before = b;
                    if ((before & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL
                                + 0x8888888888888888ULL);
                    }
                } else if (((before = b) & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, 0xFFFFFFFFFFFFFFFFULL - job->tick * 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = bits >> 1;
                b = before >> 1;
            }
            return;
        }
        job->step = 5;
        break;
    case 10:
        Job_Clear(job);
        break;
    case 11:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 7;
        }
        break;
    case 12:
        job->step = 0xA;
        Room_ResetModelStyles();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        job->step = 7;
        break;
    }
}

extern u16 gOptionsRoom[];
/* Loads an enemy set entry's state into its enemy when the entry moves room (EnemySet_MoveToRoomOnline,
   EnemySet_MoveToRoomAndTell). When the entry is in the current room: the enemy is hidden for now and gets the
   entry's health and posture, its action and counts cleared, then the action or reset code (unkC2B, the code a type
   uses to start again) its type starts with: a zombie (type 1) action 7, step 5 when its entry place (byte 0x24) is
   0x10 or more, else step 4; an alpha hunter (22) action 7, step 1 or 0 the same way; the Leechman (27) code 2; types
   32 and 33 (not named yet) codes 5 and 1; type 41 (caprado's notes: the Tyrant; not confirmed) code 1; Thanatos (43)
   code 2; type 45 (not named yet) code 3 or 2 by the entry place. When the entry is in another room, the enemy is
   hidden and given its type's reset code (Enemy_HideAndSetResetCode).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void EnemySet_ApplyToEnemy(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == gOptionsRoom[0]) {
            t->visible = 0; /* not drawn */
            t->hp = rec->hp;
            t->posture = rec->posture;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case 1:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case 22:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case 27:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = 5;
                break;
            case 33:
                t->unkC2B = 1;
                break;
            case 41:
                t->unkC2B = 1;
                break;
            case 43:
                t->unkC2B = 2;
                break;
            case 45:
                if (rec->unk23[1] >= 0x10) {
                    t->unkC2B = 3;
                } else {
                    t->unkC2B = 2;
                }
                break;
            }
        } else {
            Enemy_HideAndSetResetCode(t);
        }
    }
}
