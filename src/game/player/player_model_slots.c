/* BOTH GAMES | game > player > player_model_slots.c */
/* Setting up a player character when its model is loaded into a room: its model slot, health, size, speeds and
   animations; resetting its progress at a new game; and working out its condition (FINE, CAUTION or DANGER, as the
   status screen shows it) from its health. D_0070E4D0's slots say which character (and detail) each model slot has.

   Games: Both games.
   Versions: Japanese. */

#define D_0023AE88_IS_ARRAY
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"
#include "hit_shapes.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_partner_ai_decls.h"
#include "game_player_decls.h"
#include "player_model_slots_decls.h"
#include "enums/condition.h"
#include "enums/actor_type.h"

typedef struct {
    f32 v[3];
} Vec3w;

#ifdef VERSION_F2
/* File 2's twin of this one keeps its address name */
#define initialize_custom_actor Npc_SetUpFromTable
#endif

void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void Player_Step(DrawObjFull *obj);
void initialize_custom_actor(DrawObjFull *obj);
s32 Player_SetHealthClass(DrawObjFull *obj);

/* Resets one player character for a new game: its chance of a critical hit from its character's table
   (D_00712280), its virus gauge and two of its three virus holds (things that stop the gauge for a while) to 0, its
   two frame counters at 0xD28 and 0xD2C to -1 (stopped; what they time is not known yet), and, offline, its computer
   partner's thinking (Partner_ResetBrain). Players_ResetAllProgress (player_15.c) calls it for every player slot.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_ResetProgress(DrawObjFull *obj) {
    if (obj->active != 0) {
        obj->unkD2C = -1;
        obj->unkD28 = -1;
        obj->critChance = D_00712280[obj->character];
        obj->virus = 0;
        obj->virusHold1 = 0;
        obj->virusHold2 = 0;
        if (is_session_offline() == 1) {
            Partner_ResetBrain(obj);
        }
    }
}

/* Sets up a player character as character `kind` when its model is loaded (model_loading.c): what the player sees is
   the character standing in the room with its own model, health and animations. When the characters are set up
   already (the game-wide byte gGame.unk2B is set) and no cut-scene message plays, it only puts the character back at
   its saved start spot (unless the options' byte unk18 is set; what those two bytes stand for is not known yet).
   Step map: 1 the slot, the update and draw jobs and the model; 2 which model parts show (an NPC model hides some);
   3 health, size and weight from the character's tables (or an NPC model's own set-up); 4 health, condition and held
   item carried over from the saved player records (D_002FC4D0) when the carry-over byte D_002F88D0[0] is set (where it
   comes from is not shown here); 5 the condition, animations and pushes; 6 the leg placing
   and weight.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.
   Code note: match: (kept this way to rebuild the original exactly) the part loop counts with an unsigned number, and
   groups of three and four numbers are copied whole.

   How the games differ: File 2 scales the health by the difficulty in one mode (get_session_mode_byte() 1), has no
   unkB9A, and sets two bone numbers (0xB and the look bone 0x15) and its push slide.

   Games: Both games.
   Versions: Japanese. */
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind) {
    u8 slot = obj->kind;
    f32 *p;
    u32 i;
    u32 k;

    if (gGame.unk2B == 0 || gGame.msgPlaying != 0) {
        obj->active = 1;
        obj->kind = slot;
        obj->index = slot;
        obj->character = kind;
        obj->type = ACTOR_TYPE_PLAYER;
        obj->update = Player_Step;
        obj->draw = (void (*)(DrawObjFull *))Actor_DrawByKind;
        obj->model = (ObjModel *)&gCharacterModelSlots[obj->kind];
        obj->unk30 = obj->character;
        /* 2: every part shows; an NPC model hides the parts its table names */
        for (i = 0; i < ((Slot1468 *)obj->model)->nparts; i++) {
            obj->unkF4[i] = 1;
        }
        if (obj->form != 1) {
            obj->partShown[1] = 0;
            if (obj->npcModel != 0) {
                for (k = 0; k < 32; k++) {
                    if ((1 << k) & gNpcModelTable[obj->npcModel - 1].hidden) {
                        obj->unkF4[k] = 0;
                    }
                }
            }
        }
        /* 3: an NPC model sets itself up; else the character's own tables */
        if (obj->npcModel != 0) {
            initialize_custom_actor(obj);
        } else {
            obj->motionGroup = D_0023AE78[obj->character];
#ifdef VERSION_F2 /* File 2 has no unkB9A, and its difficulty scales the health */
            obj->maxHp = D_006E6ED0[obj->character];
            if (get_session_mode_byte() == 1) {
                obj->maxHp = obj->maxHp * D_00728450[D_002F88D0[1] & 3];
            }
            obj->hp = obj->maxHp;
#else
            obj->unkB9A = D_0023AE80[obj->character];
            obj->hp = D_006E6ED0[obj->character];
            obj->maxHp = D_006E6ED0[obj->character];
#endif
            *(Vec3w *)obj->scale = *(Vec3w *)gCharacterScales[obj->character];
            obj->gravity = D_006E6D10[obj->character];
            obj->damageScale = 1.0f;
            obj->walkScale = 1.0f;
        }
        /* 4: carry over health, condition and the item in hand (from D_002FC4D0) */
        if (D_002F88D0[0] != 0) {
            obj->hp = D_002FC4D0[obj->kind].unkA;
            obj->condition = D_002FC4D0[obj->kind].unkD;
            obj->handItem = D_002FC4D0[obj->kind].unk2E;
            obj->weaponKind = Char_GetHeldWeaponKind(obj);
        }
#ifdef VERSION_F2
        obj->unk550[1] = 0xB;
        obj->lookBone = 0x15;
#endif
        Player_SetHealthClass(obj); /* work out fine / caution / danger from its health */
        obj->prevCondition = obj->condition;
        /* 5: the animation sets (the shared one, one of two by motion group, the character's own) and no push */
        obj->forward[0] = 0;
        obj->forward[1] = 0;
        obj->forward[2] = 0;
        obj->motions[0] = D_004BBA40;
        obj->motions[1] = (u8)obj->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions[2] = gCharacterMotionSets[obj->character];
        obj->motions2[0] = D_004BBA40;
        obj->motions2[1] = (u8)obj->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions2[2] = gCharacterMotionSets[obj->character];
        obj->layerCount = 5;
        obj->pushLocal[2] = 0;
        obj->pushLocal[1] = 0;
        obj->pushLocal[0] = 0;
        obj->pushWorld[2] = 0;
        obj->pushWorld[1] = 0;
        obj->pushWorld[0] = 0;
        obj->moveScale = 1.0f;
        /* its drawing set-up by character: its shadow (D_006E7C30), its look (D_006E7C50), its lighting (D_0023AE88)
           and its animation table (D_006E7C70) */
        obj->unk1A8 = (s32)D_006E7C30[obj->character];
        p = *D_006E7C50[obj->character];
        *(Vec4f *)obj->unk1AC = *(Vec4f *)p;
        *(Vec4f *)obj->unk1BC = *(Vec4f *)obj->unk1AC;
        obj->unkCB8 = (s32)*D_006E7C50[obj->character];
        obj->unkAB0 = D_0023AE88[0];
        obj->unk1D8 = *D_006E7C70[obj->character];
        obj->unk1DC = obj->unkAEC;
        obj->pushTime = 0;
#ifdef VERSION_F2
        obj->pushStep[0] = 0.0f;
        obj->pushStep[1] = 0.0f;
        obj->pushStep[2] = 0.0f;
        obj->pushTurn = 0;
#endif
        /* 6: feet placed on the floor, and how hard it is to push */
        Char_SetupLegIk(obj);
        obj->weight = Actor_GetPushWeight(obj);
    } else if (gOptions.unk18 == 0) { /* set up already: back to its saved start spot, if it has one */
        Char_SetupLegIk(obj);
        if (obj->startPos[0] != 0.0f || obj->startPos[1] != 0.0f || obj->startPos[2] != 0.0f
                || obj->startHeading != 0) {
            *(Vec3w *)obj->pos = *(Vec3w *)obj->startPos;
            obj->rot[1] = obj->startHeading;
        }
#ifdef VERSION_F2
        obj->pushTime = 0;
        obj->pushStep[0] = 0.0f;
        obj->pushStep[1] = 0.0f;
        obj->pushStep[2] = 0.0f;
        obj->pushTurn = 0;
#endif
    }
    /* either way: flag 2 on, flags 0x4000 and 0x8000 off, and no colour fade */
    obj->flags |= 2;
    obj->flags &= ~0xC000;
    obj->fadeStep = 0;
    obj->fadeTime = 0;
    obj->fadeColor = -1;
}

/* Works out a person's condition, the word the status screen shows: status bit 8 (dying) gives 3, the dying condition
   (it has no name in the code yet); status bit 2 (poisoned) gives DANGER; else the health in percent gives FINE at 50%
   or more, CAUTION at 25% or more, and DANGER below (the two thresholds are D_006E6EE0's first two numbers, 50 and 25
   in File 1). Monsters (types above NPC) are left alone. Runs whenever health changes (hurt.c, a healing item,
   set-up).
   Always returns 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_SetHealthClass(DrawObjFull *obj) {
    u8 i;
    f32 r;

    if (obj->type > ACTOR_TYPE_NPC) {
        return 0;
    }
    if (obj->status & 8) {
        obj->condition = 3;
        return 0;
    }
    if (obj->status & 2) {
        obj->condition = CONDITION_DANGER;
        return 0;
    }
    r = 100.0f * obj->hp / obj->maxHp;
    for (i = 0; i < 2; i++) {
        if (!(r < D_006E6EE0[i])) {
            obj->condition = i;
            return 0;
        }
    }
    obj->condition = CONDITION_DANGER;
    return 0;
}
