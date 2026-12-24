/* BOTH GAMES | game > player > player_model_slots.c */
/* The characters' models: D_0070E4D0's slots say which kind (and detail) each slot has. */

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
#define initialize_custom_actor func_0063D860
#endif

/* A character's setup: model, parts, motions and the per-character tables; when the characters
   are set up already only the start position (unless Options.unk18). */

void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void Player_Step(DrawObjFull *obj);
void initialize_custom_actor(DrawObjFull *obj);
s32 Player_SetHealthClass(DrawObjFull *obj);

/* Resets an active actor's progress and temporary modifiers from its category table and, offline, its AI state.
   File 1 only. */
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

/* Sets up actor obj as a character of the given type: its slot's model and parts, health, size, speeds and motions.
   Once the room's actors are set up, only its saved start position is restored.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the head's part mask loop
   counts unsigned, and three-float and four-float groups are copied as blocks. Both games.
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
        Char_SetupLegIk(obj);
        obj->weight = Actor_GetPushWeight(obj);
    } else if (gOptions.unk18 == 0) {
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
    obj->flags |= 2;
    obj->flags &= ~0xC000;
    obj->fadeStep = 0;
    obj->fadeTime = 0;
    obj->fadeColor = -1;
}

/* Sets the actor's health class (0 to 3) from its flags and its health percentage; returns 0.
   Both games. */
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
