/* BOTH GAMES | game > player > player_npc_pool.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records gNpcRecords. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ACTOR_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "thing.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "engine_sound_decls.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_items_inventory_decls.h"
#include "other_characters_command_steps_decls.h"
#include "other_characters_scripted_jobs_decls.h"
#include "game_player_decls.h"
#include "player_npc_pool_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "player_npc_pool_f2_names.h"
#endif

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    u16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

#ifdef VERSION_F2
typedef struct {
    u8 unk0[0x1180];
} Actor1170;
#else
typedef struct {
    u8 unk0[0x1170];
} Actor1170;
#endif

/* Placement fields, each through its own symbol (stride 0x78 like gNpcRecords). */

extern NpcRecord gNpcRecords[0x40];
extern Actor1170 gNpcPool[10];

void Player_SetHealthClass(void *o);
Npc *Npc_NewFromModel(u16 model);
s32 Npc_PlaceFromScenario(void);
void Zone_CheckFloorSwitches(Npc *n);
void Char_UpdateHeldItem(Npc *n);
void Char_SwapWadingWalkF2(Npc *n);
void Char_UpdateFace(Npc *n);
void Char_LinkFace(Person *n);
void Zone_Trigger(f32 r, f32 *pos, void *o, s32 a);
void Char_UpdateMatrix(void *o);
void Char_RotatedDisplacement(void *o);
void Char_StepCollSphere(void *o);
void Actor_QueueTagged(Actor *o);
s32 Grid_FindUnder(s8 *area, f32 *pos);
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags);
s32 Npc_SetUnplacedPosition(s32 model, s8 scenario, f32 *pos, u16 heading);

/* A free NPC (keeping its kind), put first in the list (last with back).
   Both games. */
Npc *Npc_Alloc(s32 back) {
    Npc *n;
    u8 kind;

    if (D_0023BDFC == 0) {
        return NULL;
    }
    D_0023BDFC--;
    n = D_00386BA0[D_0023BDFC];
    kind = n->kind;
    memset(n, 0, sizeof(Actor1170));
    n->kind = kind;
    n->index = (u32)((u8 *)n - (u8 *)gNpcPool) / sizeof(Actor1170);
    if (gNpcList == NULL) {
        D_0023BE00 = n;
        gNpcList = n;
        n->prev = NULL;
        n->next = NULL;
    } else if (back == 0) {
        n->next = gNpcList;
        n->prev = NULL;
        gNpcList->prev = n;
        gNpcList = n;
    } else {
        n->next = NULL;
        n->prev = D_0023BE00;
        D_0023BE00->next = n;
        D_0023BE00 = n;
    }
    return n;
}

/* A new NPC of model, at the origin with its model type's size, health and motions.
   File 2 also sets bytes 0x551 (11) and lookBone (21).
   match: the shared flag is tested as 0 for the class pair, and read as u8.
   Both games. */
Npc *Npc_NewFromModel(u16 model) {
    Npc *n;
    NpcModelInfo *info;
    u8 i;

    if ((n = Npc_Alloc(1)) == NULL) {
        return NULL;
    }
    info = &gNpcModelTable[model];
    n->active = 1;
    n->character = info->shared == 0 ? 3 : 5;
    n->npcModel = model;
    n->unk4[0] = info->shared == 0 ? 3 : 5;
    n->type = ACTOR_TYPE_NPC;
    n->update = Player_Step;
    /* the in-game draw routine; File 2 names it by its File 1 address */
    n->draw = (void *)VER(D_00341EB0, Actor_DrawByKind);
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->form = 0;
    n->held = 0xFF;
    Npc_LoadModelSlot(n->kind, n->npcModel, n->form, n->held);
    n->motionGroup = info->shared;
#ifndef VERSION_F2 /* File 2 has no unkB9A */
    n->unkB9A = info->unk3;
#endif
    n->hp = info->hp;
    n->maxHp = n->hp;
    Player_SetHealthClass(n);
    n->prevCondition = n->condition;
    n->gravity = info->unkC;
    n->damageScale = 1.0f;
    n->walkScale = 1.0f;
    n->weight = Actor_GetPushWeight(n);
    n->pos[2] = 0.0f;
    n->pos[1] = 0.0f;
    n->pos[0] = 0.0f;
    n->rot[2] = 0;
    n->rot[1] = 0;
    n->rot[0] = 0;
    n->scale[0] = n->scale[1] = n->scale[2] = info->scale;
    n->pushLocal[2] = 0;
    n->pushLocal[1] = 0;
    n->pushLocal[0] = 0;
    n->pushWorld[2] = 0;
    n->pushWorld[1] = 0;
    n->pushWorld[0] = 0;
    n->moveScale = 1.0f;
    n->unk1A8 = D_006E7C30[0];
    *(Vec4f *)n->unk1AC = *(Vec4f *)*D_006E7C50[0];
    *(Vec4f *)n->unk1BC = *(Vec4f *)n->unk1AC;
    n->unkCB8 = (s32)*D_006E7C50[0];
    n->unkAB0 = D_0023AE88[0];
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->flags |= 2;
    n->motions[0] = D_004BBA40;
    n->motions[1] = (u8)n->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions[2] = gMotionStores;
    n->motions2[0] = gMotionStores;
    n->motions2[1] = (u8)n->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions2[2] = n->motions2[1];
    n->layerCount = 5;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->unkF4[i] = 1;
    }
    if (n->form != 1) {
        n->partShown[1] = 0;
    }
    n->room = gOptions.room;
#ifdef VERSION_F2
    ((u8 *)n)[0xFF5] = 0;   /* File 2 clears the byte at 0xFF5, not unkFD7 (0xFF3): its layout here is not mapped yet */
    n->unk551 = 11;
    n->lookBone = 21;
#else
    n->unkFD7 = 0;
#endif
    n->critChance = 0;
    n->virus = 0;
    n->virusHold1 = 0;
    n->virusHold2 = 0;
    n->fadeColor = -1;
    return n;
}

/* Puts item slot `slot` in the character's hand: checks the slot has flag 1, records the owner (the player number,
   or the NPC model plus 5), shows the item and refreshes the held weapon kind.
   Both games. */
void put_item_in_hand(DrawObjFull *o, s32 slot) {
    s32 owner;

    if (slot == 0) {
        return;
    }
    if (ItemSlot_TestFlags(D_003967D2[(u8)slot][0], 1) == 0) {
        return;
    }
    o->handItem = slot;
    if (o->type == ACTOR_TYPE_PLAYER) {
        owner = o->kind + 1;
    } else {
        owner = o->npcModel + 5;
    }
    *(s16 *)D_003967F8[o->handItem] = owner;
    ItemSlot_ShowInHand(o->handItem);
    o->weaponKind = Char_GetHeldWeaponKind(o);
}

/* Zeroes the NPC's table of four pairs of three-number records.
   Both games. */
void func_005E91A0(Npc *n) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            n->unkE58[i][j][0] = 0;
            n->unkE58[i][j][1] = 0;
            n->unkE58[i][j][2] = 0;
        }
    }
}

/* Whether NPC record i's model is one the scenario loads (1) or not (-1).
   Both games. */
s32 Npc_IsRecordModelLoaded(s32 i, s32 scenario) {
    NpcRecord *r = &gNpcRecords[i];
    s32 k;

    for (k = 0; k < 4; k++) {
        if (r->model == D_0048A010[scenario][k].model) {
            return 1;
        }
    }
    return -1;
}

/* Places the scenario's NPCs from their records: each enabled one is built, registered when marked, set up and
   given the step routine of its model.
   match: the default step routine is the last case, and the registry takes the record index unextended.
   Both games. */
s32 Npc_PlaceFromScenario(void) {
    Npc *n;
    NpcRecord *r;
    s32 i;
    s32 k;

    for (r = gNpcRecords, i = 0, k = 0; i < 64; i++, r++) {
        if (r->active == 0 || !(r->flags & 1) || Npc_IsRecordModelLoaded(i, gOptions.room) < 0) {
            continue;
        }
        n = Npc_NewFromModel(r->model);
        if (r->model == 0x64) {
            if (gOptions.scenario != SCENARIO_OUTBREAK && r->mark != 0) {
                Room_RegisterActor(1, i);
            }
        } else if (r->mark != 0) {
            Room_RegisterActor(1, i);
        }
        n->slot = i;
        *(Vec3 *)n->pos = *(Vec3 *)r->pos;
        n->rot[1] = r->heading;
        n->hp = r->hp;
        *(s8 *)&n->variant = r->variant;
        Player_SetHealthClass(n);
        n->prevCondition = n->condition;
        n->way = 0x10;
        flMemcpy(n->items, r->unk4C, 4);
        put_item_in_hand((DrawObjFull *)n, r->item);
        VER(n->unk1162, n->unk_115D[4]) = 0;
        if (r->flags2 & 0x10) {
            r->flags |= 0x10;
        }
        if (r->flags & 8) {
            n->status |= VER(0x1000000, 0x4000);
        }
        if (r->unk30 < 0) {
            n->state = 0;
        } else {
            n->state = r->unk30;
        }
        n->phase = r->unk28;
        n->room = r->scenario;
        n->unk102C = 0;
        VER(n->unkFD6, n->f2_unkFF4Byte) = 0xFF;
        n->unk1040[0] = r->unk38[0];
        n->unk1040[1] = r->unk38[1];
        n->unk1040[2] = r->unk38[2];
        n->unk1134[0] = r->unk48[0];
        n->unk1134[1] = r->unk48[1];
        n->unk1134[2] = r->unk48[2];
        n->unk1134[3] = r->unk48[3];
        VER(n->unk1020, n->unk1022) = r->unk24;
        VER(n->unk1154, n->f2_doorTarget) = r->unk21;
        if (n->room == gOptions.room) {
            n->visible = 1;
        } else {
            n->visible = 0;
        }
#ifdef VERSION_F2
        n->update = NULL;
        switch (n->npcModel) {
        case 0x11:
            if (r->unk2[1] == 1) {
                n->update = func_00703560;
            }
            break;
        case 0x2F:
            n->update = func_00712D10;
            break;
        case 0x37:
            if (r->unk2[1] == 0 || r->unk2[1] == 4) {
                n->update = func_006F80B0;
            }
            break;
        case 0x12:
        case 0x66:
            if (r->unk2[1] == 0) {
                n->update = func_006A07D0;
            }
            break;
        case 0x6A:
            n->update = func_006A07D0;
            break;
        case 0x67:
            n->update = Npc67_Update;
            break;
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = func_006A54C0;
            break;
        case 0x81:
            n->update = func_00713AC0;
            break;
        case 0xCC:
            n->update = func_006A44C0;
            break;
        case 0xCD:
            if (r->unk2[1] == 1) {
                n->update = func_006A4A10;
            }
            break;
        case 0x49:
            n->unk5 = 0;
            n->update = Npc65_Update;
            break;
        case 0x50:
            n->unk5 = 3;
            n->update = Npc65_Update;
            break;
        case 0x51:
            n->unk5 = 2;
            n->update = Npc65_Update;
            break;
        case 0x53:
            n->unk5 = 3;
            n->update = Npc65_Update;
            break;
        case 0x56:
            n->unk5 = 2;
            n->update = Npc65_Update;
            break;
        case 0x64:
        case 0x65:
            n->unk5 = 1;
            n->update = Npc65_Update;
            break;
        default:
            n->update = NULL;
            break;
        }
#else
        switch (n->npcModel) {
        case 0xC:
            n->update = VER(Npc0C_Update, func_00703560);
            break;
        case 0x1D:
            n->update = VER(ScriptedNpc_Update, func_00712D10);
            break;
        case 0x64:
            n->update = VER(Npc64_Update, func_006A07D0);
            switch (r->unk38[0]) {
            default:
            case 3:
                n->phase = 0;
                break;
            case 6:
                n->phase = 0x14;
                break;
            case 9:
                n->phase = 0x28;
                break;
            }
            break;
        case 0x6A:
            n->update = VER(Npc64_Update, func_006A07D0);
            break;
        case 0x65:
            n->update = Npc65_Update;
            break;
        case 0x67:
            n->update = Npc67_Update;
            break;
        case 0x26:
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = VER(Npc26_Update, func_006A54C0);
            break;
        case 0xCB:
            n->update = VER(NpcCB_Update, func_00713AC0);
            break;
        case 0xCE:
            n->update = VER(NpcCE_Update, func_006A44C0);
            break;
        default:
            n->update = NULL;
            break;
        }
#endif
        n->scriptStep[0] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[3] = 0;
        if (n->hp > 0) {
            if (r->state == 2) {
                VER(n->unk1154, n->f2_doorTarget) = r->unk21;
                n->visible = 0;
                n->state = 5;
            } else if (r->state == 1) {
                n->visible = 0;
                n->scriptStep[0] = 0xA;
            }
        } else if (r->flags2 & 0x20) {
            r->unk30 = 4;
            n->state = 4;
        } else {
            n->state = 2;
        }
        n->wayStep[0] = 0;
        n->wayStep[1] = 0;
        n->wayStep[2] = 0;
        n->wayStep[3] = 0;
        func_005E91A0(n);
        queue_actor_message_with_zero_payload(n->slot);
        Character_LoadDataBlock(n, 0, k);
        k++;
    }
    VER(load_s01_npc00_sound_bank_slot13, load_scenario_sound_bank)(0);
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Once a frame, for each NPC in our player's room: its floor switches, held item, step and face.
   File 1 only. */
void Actors_UpdateInOurRoom(void) {
    Npc *n = gNpcList;

    while (n != NULL) {
        /* @bug: the list does not advance here, so an inactive NPC in it would hang the game. */
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->flags &= ~0x80;
        if (n->status & 0x80000000) {
            Char_UpdateHeldItem(n);
        }
        Char_SwapWadingWalkF2(n);
        Char_UpdateFace(n);
        n = n->next;
    }
}

typedef struct {
    s16 v[4];
} Angles;

#ifdef VERSION_F2
#define Grid_FindUnder Grid_FindOccupantUnder
#define Grid_GetLift func_0068B270
#define NPC_MOVE_FLOOR(n, now, prev) func_0068AF40(now, prev, (n)->kind)
#else
#define NPC_MOVE_FLOOR(n, now, prev) Grid_MoveChar(now, prev)
#endif

/* Runs every NPC in our scenario for a frame: flags from its record, its step routine, floor triggers, movement,
   collision and the floor it stands on. The others are only hidden.
   @bug: an entry that is not active is skipped without moving to the next one, so the loop would never end.
   match: the floor byte is compared and passed on straight from the member.
   Both games. */
void Npcs_RunFrame(void) {
    NpcRecord *r;
    Npc *n = gNpcList;
    s8 area;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n->visible = 0;
            n = n->next;
            continue;
        }
        Char_LinkFace(&n->person);
#ifdef VERSION_F2
        D_0023BF0C = 0;
#endif
        n->collMask = 0x1FFFF;
        *(s32 *)n->unk194 = 0;
        n->usedSlot = 0;
        n->itemEvents = 0;
#ifdef VERSION_F2
        n->unkBB5[1] = 0;
#else
        n->unkB9D[1] = 0;
#endif
        n->moveFlags = 0;
        n->headAngleSet[0] = 0;
        n->headAngleSet[1] = 0;
#ifdef VERSION_F2
        n->actionFlags &= ~2;
#endif
        n->status &= VER(0xDDBDFFFF, 0xEBFF77FF);
        n->flags &= ~0x40;
        n->castsShadow = 1;
#ifdef VERSION_F2
        n->loadShown = 0;
#endif
        if (n->noHitTimer == 0xFF) {
            n->noHitTimer = 0;
        }
        r = &gNpcRecords[n->slot];
        if (!(r->flags2 & 1)) {
            n->moveFlags |= 1;
        }
        if (!(r->flags2 & 2)) {
            n->moveFlags |= 4;
        }
        if (r->flags2 & 8) {
            n->status |= VER(0x400000, 0x10000000);
        }
        if (r->flags2 & 0x10) {
            n->noHitTimer = 0xFF;
        }
        *(Vec3 *)n->prevPos = *(Vec3 *)n->pos;
        *(Angles *)n->prevRot = *(Angles *)&n->rot[0];
        Character_TurnSphereCentre(n);
        if (n->update != NULL) {
            ((void (*)(Npc *))n->update)(n);
        } else {
            Npc_DispatchCommandStep(n);
        }
        Zone_Trigger(50.0f, n->pos, n, 1);
#ifdef VERSION_F2
        Zone_Trigger(50.0f, n->pos, n, 8);
#endif
        if (Npc_StepBeingPushed(n) != 0) {
            Char_UpdateMatrix(n);
            n->moveFlags |= 4;
        } else {
            Char_RotatedDisplacement(n);
            Char_UpdateMatrix(n);
        }
        Char_StepCollSphere(n);
        Actor_QueueTagged(&n->actor);
        if (n->flags & 0x08000000) {
            n->flags &= ~0x08000000;
            Character_TurnSphereCentre(n);
        }
        if (Grid_FindUnder(&area, n->pos) != 0) {
            n->status |= VER(0x4000, 0x1000000);
            if (n->unkCB0 != area) {
                NPC_MOVE_FLOOR(n, area, n->unkCB0);
                n->unkCB0 = area;
            }
            n->floorY += Grid_GetLift(n->unkCB0);
            n->moveFlags |= 1;
        } else {
            if ((n->status & VER(0x4000, 0x1000000)) && !(n->moveFlags & 2)) {
                NPC_MOVE_FLOOR(n, -1, n->unkCB0);
                n->unkCB0 = 0;
            }
            n->status &= VER(~0x4000, ~0x1000000);
        }
        n->unk1028[2] = 0;
        *(u8 *)&n->unk104C[0xC6] = 0;
        n->unk104C[0xC7] = 0;
        n->hasTarget = 0;
        n = n->next;
    }
}

#pragma push

#pragma optimization_level 4

/* The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000
   clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 follows flags 0x10 and 0x40.
   Both games. */
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags) {
    u8 i;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &gNpcRecords[i];
        if (model == r->model && !(r->flags & 1)) {
            if (hp >= 0) {
                gNpcRecords[i].hp = hp;
            }
            if (flags & 0x80000000) {
                gNpcRecords[i].flags &= ~(flags & 0xFFFFFFF);
            } else if (flags & 0x40000000) {
                gNpcRecords[i].flags |= flags & 0xFFFFFFF;
            } else if (flags & 0x20000000) {
                gNpcRecords[i].flags = flags;
            }
            if (gNpcRecords[i].flags & 0x10) {
                gNpcRecords[i].flags2 |= 0x10;
            } else {
                gNpcRecords[i].flags2 &= ~0x10;
            }
            gNpcRecords[i].state = 0;
            gNpcRecords[i].unk28 = 0;
            if (gNpcRecords[i].flags & 0x40) {
                gNpcRecords[i].flags2 |= 0x20;
            } else {
                gNpcRecords[i].flags2 &= ~0x20;
            }
            break;
        }
    }
    return 0;
}

#pragma pop

/* An empty function: it does nothing in either game.
   Both games. */
void func_00652360(void) {
}

#pragma push

#pragma optimization_level 4

/* The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown.
   Both games. */
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &gNpcRecords[i];
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (random_number(2) & 3)) {
            ok = 0;
        }
        if (model == r->model && ok) {
            gNpcRecords[i].flags |= 1;
            gNpcRecords[i].unk38[0] = x;
            gNpcRecords[i].unk38[1] = y;
            gNpcRecords[i].unk38[2] = z;
            gNpcRecords[i].state = 0;
            gNpcRecords[i].unk28 = 0;
            if (gNpcRecords[i].model == 100) {
                if (gOptions.scenario != SCENARIO_OUTBREAK && gNpcRecords[i].mark != 0) {
                    Room_RegisterActor(1, i);
                }
            } else if (gNpcRecords[i].mark != 0) {
                Room_RegisterActor(1, i);
            }
            break;
        }
    }
    return 0;
}

#ifdef VERSION_F2
/* Places the NPC whose record has this model and variant, with nothing asked of it; one that only comes at times is
   left out by chance. Returns 0.
   File 2 only. */
s32 Npc_PlaceModelVariant(s32 model, s32 variant) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &gNpcRecords[i];
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (random_number(2) & 3)) {
            ok = 0;
        }
        if (variant == r->unk2[1] && model == r->model && ok) {
            gNpcRecords[i].flags |= 1;
            gNpcRecords[i].unk38[0] = 0;
            gNpcRecords[i].unk38[1] = 0;
            gNpcRecords[i].unk38[2] = 0;
            gNpcRecords[i].state = 0;
            gNpcRecords[i].unk28 = 0;
            if (gNpcRecords[i].model == 100) {
                if (gOptions.scenario != SCENARIO_OUTBREAK && gNpcRecords[i].mark != 0) {
                    Room_RegisterActor(1, i);
                }
            } else if (gNpcRecords[i].mark != 0) {
                Room_RegisterActor(1, i);
            }
            break;
        }
    }
    return 0;
}
#endif

#pragma pop

#pragma push

#pragma optimization_level 4

/* Where an unplaced NPC of a model will be: its scenario, position and heading.
   Both games. */
s32 Npc_SetUnplacedPosition(s32 model, s8 scenario, f32 *pos, u16 heading) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == gNpcRecords[i].model && !(gNpcRecords[i].flags & 1)) {
            D_003614F1[i].v = scenario;
            *(Vec3 *)D_003614F8[i].v = *(Vec3 *)pos;
            D_00361504[i].v = heading;
            D_0036150E[i].v = 0;
            D_00361518[i].v = 0;
            break;
        }
    }
    return 0;
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* The NPC of a model is no longer placed.
   File 1 only. */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == gNpcRecords[i].model) {
            gNpcRecords[i].flags &= ~1;
            break;
        }
    }
    return 0;
}

/* The NPC with model id (0xBB4), or NULL.
   Both games. */
Npc *Npc_FindByModel(s32 id) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        if (n->active && n->npcModel == id) {
            return n;
        }
    }
    return NULL;
}

/* Dispatches the default NPC command step (0..7) and runs pose and transition post-updates. */
/* @bug: case 0 lacks a break and falls into case 1, and case 2's hurt/dead branch falls into case 3.
   Both games. */
void Npc_DispatchCommandStep(Npc *n) {
    s32 life;

    switch (n->state) {
    case 0:
        n->scriptStep[3] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[0] = 0;
        n->act[0] = 0;
        n->act[1] = 0;
        n->act[2] = 0;
        n->act[3] = 0;
        n->wayStep[0] = 0;
        n->way = 0;
        n->state = 1;
        if (!(n->status & VER(0x80000, 0x8000000))) {
            if (n->way != 0) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 0;
            n->visible = 1;
        }
    case 1:
        n->scriptStep[3] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->state = 2;
        n->visible = 1;
        Npc_StepConversationTurn(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 2:
        life = Npc_GetLifeStatus(n);
        if (life == 0) {
            Npc_UpdateTalkAndLife(n);
            Npc_StepConversationTurn(n, (NpcCycle *)&n->unk_104C[0x58]);
            break;
        }
        if (life == 1) {
            n->state = 3;
        } else {
            n->state = 4;
            n->hp = 0;
            queue_actor_message_with_zero_payload(n->slot);
        }
        Npc_SendActionToOthers(n, 0);
    case 3:
        Npc_WaitForLifeToSettle(n);
        break;
    case 5:
        Npc_StepRestoreSavedPose(n);
        break;
    case 6:
        break;
    case 7:
        Npc_StepConversationTurn(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 4:
        break;
    }
    if (n->unkFF7[0] == 0) {
        Player_StepReduced((DrawObjFull *)n);
    }
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}
