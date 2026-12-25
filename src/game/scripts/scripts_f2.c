/* FILE 2 ONLY | game > scripts > scripts_f2.c */
/* File 2's room script machine reset and its ops: flag words, room lights, item places and routines. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "script.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "effect.h"
#include "job.h"
#include "thing.h"
#include "actorm.h"
#include "game.h"
#include "talkcond.h"
#include "zone.h"
#include "sce.h"
#include "cri.h"
#include "alpha_hunter_actions.h"
#include "engine_not_sorted_yet_decls.h"
#include "game_items_inventory_decls.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "enums/character.h"
#include "game_items_room_items_decls.h"
#include "game_enemies_thanatos_decls.h"

extern u8 D_0023AD18[];

typedef struct {
    u8 key; /* 0x00 */
    u8 pad1[3];
    u8 unk4; /* 0x04 */
    u8 pad5[3];
    u8 unk8; /* 0x08 */
} PlayerRowOp;

/* A room script, as far as its counters by difficulty. */
typedef struct {
    u8 unk0[0x30];
    s32 (*counts)[16];
} ScriptCounts;
extern s8 gCharacterCount;
extern u8 gPlayers[];
extern NpcRecord gNpcRecords[];
extern u8 D_00491290[];
#define D_00491291 (*(u8 *)0x491291)
extern u16 D_004776E0[][32];    /* counters of the rooms */
extern u16 D_007253B0[][16];    /* counters by difficulty that all rooms use */
#define gGameDifficulty (*(u8 *)0x49135A)
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);

/* The operands of the script ops func_0066C950 and func_0066CA50. */
typedef struct {
    u8 b; /* 0x00 */
    u8 pad1[3];
    s16 a; /* 0x04 */
    u8 pad6[2];
    s16 c; /* 0x08 */
    u8 pad0A[2];
    u32 hundredths; /* 0x0C */
} FxOp;
void func_00595390(f32 scale, s32 a, s32 b, s32 c, s32 mode);
ItemSlot *ItemPlace_Take(s16 place);

ItemSlot *ItemPlace_SetGlint();
ItemSlot *ItemPlace_SetNoGlint();
#define gRuleBits (*(u8 *)0x491366)

/* A thing (File 2's is 0xDB0 bytes) with the two bytes Scr_MoveEnemy looks for. */
typedef struct {
    s8 active; /* 0x000 */
    u8 pad001[0x38 - 0x1];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 rotY; /* 0x092 */
    u8 pad094[0xBC1 - 0x94];
    u8 unkBC1; /* 0xBC1 */
    u8 unkBC2; /* 0xBC2 */
    u8 padBC3[0xDB0 - 0xBC3];
} ActorRowF2;

/* The operands of Script_SetItemCount: an item id and a count. */
typedef struct {
    u16 id; /* 0x00 */
    u8 pad2[2];
    s16 count; /* 0x04 */
} ItemCountOp;
extern ActorRowF2 gEnemyPool[0x32];
extern u8 D_003632F0[];
void Zone_ResetKind5(Zone *z);
void create_periodic_effect_task(Zone *z);
ItemInfo *ItemSlot_GetInfo(u8 item);

extern u8 D_0048AFB2[];

/* Sets a bit in a 16-bit word of flags.
   File 2 only. */
static inline void SetAreaFlag(u16 *flags, u32 bit) {
    *flags |= 1 << bit;
}
typedef struct {
    f32 v[4];
} Vec4F;
extern f32 **D_007350EC[];
extern s32 D_0074CAF0[];

typedef struct {
    s32 c[2];
} Pair;
extern Pair gSessionCounters[];
extern u8 D_0049135E[];

/* The type-5 zone fields File 2 keeps at other offsets than zone.h's. */
typedef struct {
    u8 pad0[0x68];
    s16 half; /* 0x68 */
    s16 unk6A; /* 0x6A */
    u8 value; /* 0x6C */
} ZoneF2Contact;

void bind_model_slot_to_pose(s32 slot, void *pose);
void SceneCurve_StepSlotMatrix(void *task);

void Effect_SpawnFromRequest(void);
s32 func_0066FC30(s32 unused);
s32 func_00674190(s32 unused);
s32 func_00674360(s32 unused);
s32 func_00674380(s32 unused);

typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} ExtraSlot;

extern ExtraSlot gRoomObjects[16];
void set_first_matching_record2e(s32 a, s32 b, s32 c);
void EnemySet_SetReleased(s32 a, s32 b, s32 c);
extern void (*jtbl_24A2A0)(Thing *t);
extern void (*jtbl_24A2A8)(Thing *t);
extern void (*jtbl_24A32C)(Thing *t);
extern void (*jtbl_24A338)(Thing *t);
extern void (*jtbl_0074C860[])(Thing *t);

/* Resets the script VM: threads 0 and 4 start at the script D_0023AD18 without a wait, the three pairs at 0x90 and the
   eight sound slots are cleared.
   File 2 only. */
void Script_ResetThreads(void) {
    s32 i;
    s32 j;

    gScript.wait[0] = 0;
    gScript.wait[4] = 0;
    gScript.pc[0] = (u32 *)D_0023AD18;
    gScript.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gOptions.unk28 = 1;
    for (j = 0; j < 8; j++) {
        (&gScript.unkC8)[j] = 0;
        gScript.unkA8[j] = -1;
        *(u8 *)((u8 *)&gScript + j + 0xE8) = j;
    }
}

/* Copies the lists of a room script into gWorldState: the area each room is in, then for three groups of enemies the
   type, the kind and the areas, and the models by area. All enemies of the areas are marked as not made yet.
   File 2 only. */
#pragma push
#pragma optimization_level 4 /* match: at the file's level the counters take other registers */
void Script_LoadSceneTables(u32 *script) {
    s32 k;
    u16 *p;
    u16 *q;
    s32 j;

    p = (u16 *)script[8];
    for (j = 0; *p != 0xFF; j++) {
        gWorldState.area[0][j] = *p;
        p++;
    }
    for (k = 0; k < 3; k++) {
        p = (u16 *)script[k + 9];
        gWorldState.type[k] = p[0];
        j = 0;
        gWorldState.sub[k] = p[1];
        p += 2;
        for (; *p != 0xFF; j++) {
            gWorldState.area[k + 1][j] = *p;
            p++;
        }
    }
    for (k = 0; k < 3; k++) {
        q = (u16 *)script[k + 13];
        for (j = 0; *q != 0xFFFF; j++) {
            gWorldState.model[k][j] = *q;
            q++;
        }
    }
    memset(&D_0048A010, 0xFF, 0x800);
}
#pragma pop

/* Starts a room's script: threads 0 and 4 begin at its routines 0 and 4, the sound slots are cleared, the offsets in its
   head become addresses, and its tables are loaded.
   File 2 only. */
void Script_StartRoomScript(void) {
    s32 i;
    s32 j;
    s32 *script;

    gScript.wait[0] = 0;
    gScript.entry[0] = 0;
    gOptions.unk28 = 1;
    gScript.entry[4] = 4;
    gScript.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    for (j = 0; j < 8; j++) {
        (&gScript.unkC8)[j] = 0;
        gScript.unkA8[j] = -1;
        *(u8 *)((u8 *)&gScript + j + 0xE8) = j;
    }
    script = (s32 *)gOptions.script;
    for (i = 0; i < 32; i++) {
        if (script[i] != 0) {
            script[i] += (s32)script;
        }
    }
    gScript.pc[0] = (u32 *)script[gScript.entry[0]];
    gScript.pc[4] = (u32 *)script[gScript.entry[4]];
    gScript.base[0] = (u32 **)script;
    gScript.base[4] = (u32 **)script;
    Room_FillCellsByDifficulty();
    Script_LoadSceneTables((u32 *)script);
}

/* Script op 0 (SCR_OP_NOP) and every unused row of the opcode tables, File 2's copy of Scr_Nop: does nothing.
   File 2 only. */
s32 Scr_NopF2(void) {
    return 0;
}

/* Script op: runs func_00595390 with the op's three values and its strength, given in hundredths, in mode 0.
   File 2 only. */
s32 func_0066C950(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 0);
    return 0;
}

/* Script op: the same as func_0066C950 in mode 1.
   File 2 only. */
s32 func_0066CA50(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 1);
    return 0;
}

/* Script command: selects a room light set.
   File 2 only. */
s32 Scr_SelectLightSetF2(u8 *arg) {
    RoomLightSet_Select(*arg);
    return 0;
}

/* Script command: turns the light of a room light set on.
   File 2 only. */
s32 Scr_LightOnF2(u8 *arg) {
    RoomLightSet_LightOn(*arg);
    return 0;
}

/* Script command: turns the light of a room light set off.
   File 2 only. */
s32 Scr_LightOffF2(u8 *arg) {
    RoomLightSet_LightOff(*arg);
    return 0;
}

/* Script command: restores an item place.
   File 2 only. */
s32 Scr_RestoreItemF2(s16 *arg) {
    ItemPlace_Restore(*arg);
    return 0;
}

/* Script command: takes the item from its place.
   File 2 only. */
s32 Scr_TakeItemF2(s16 *arg) {
    ItemPlace_Take(*arg);
    return 0;
}

/* Script command: shows the item in its place.
   File 2 only. */
s32 Scr_ShowItemF2(s16 *arg) {
    ItemPlace_Show(*arg);
    return 0;
}

/* Script command: runs a routine with a halfword and a byte from the command.
   File 2 only. */
s32 Script_SetItemGlint(u8 *p) {
    ItemPlace_SetGlint(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

/* Scr_GiveItemToPlayer: room script command give item to player.
   Script op 56 (SCR_OP_GIVE_ITEM_TO_PLAYER): makes an item (+4, count +8) owned by +0 and, when +0 is a player,
   puts its slot into the first free byte of their extra items (0xC98 for items 0x190 to 0x1A1, otherwise 0xC94).
   Always returns 0.
   File 2 only. */
s32 Scr_GiveItemToPlayer(s16 *op) {
    ItemSlot *slot;
    ActorAltF2 *player;
    s32 j;
    s16 who;
    s16 count;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(who, item, count);
    if (slot == NULL) {
        return 0;
    }
    if (who < gCharacterCount) {
        player = (ActorAltF2 *)(gPlayers + who * 0x1100);
        if (*(s8 *)player == 0) {
            return 0;
        }
        if (item >= 0x190 && item < 0x1A2) {
            for (j = 0; j < 32; j++) {
                if (player->unkC98[j] == 0) {
                    player->unkC98[j] = slot->index;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (player->unkC94[j] == 0) {
                    player->unkC94[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Script op 57 (SCR_OP_GIVE_ITEM_TO_CHARACTER): the same as Scr_GiveItemToPlayer for every active player whose
   character (set) is the one at +0.
   File 2 only. */
s32 Scr_GiveItemToCharacter(s16 *op) {
    s32 i;
    s16 count;
    ItemSlot *slot;
    s32 j;
    s8 who;
    ActorF2 *player;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    player = (ActorF2 *)gPlayers;
    for (i = 0; i < gCharacterCount; i++, player = (ActorF2 *)((u8 *)player + 0x1100)) {
        if (player->active != 0 && player->set == who) {
            slot = ItemSlot_NewOwned(i, item, count);
            if (slot == NULL) {
                return 0;
            }
            if (item >= 0x190 && item < 0x1A2) {
                for (j = 0; j < 32; j++) {
                    if (((ActorAltF2 *)player)->unkC98[j] == 0) {
                        ((ActorAltF2 *)player)->unkC98[j] = slot->index;
                        break;
                    }
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (((ActorAltF2 *)player)->unkC94[j] == 0) {
                        ((ActorAltF2 *)player)->unkC94[j] = slot->index;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* Scr_GiveItemToNpc: room script command give item to NPC.
   Script op: makes an item (+4, count +8) for NPC +0 and puts its slot into the first free item byte of the NPC record
   with that id and the kind at +0xC. Always returns 0.
   File 2 only. */
s32 Scr_GiveItemToNpc(s16 *op) {
    s16 id;
    ItemSlot *slot;
    s32 i;
    s32 j;
    NpcRecord *rec;
    s16 kind;
    s16 count;
    s16 item;

    id = op[0];
    item = op[2];
    count = op[4];
    kind = op[6];
    if (id < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(id + 4, item, count);
    if (slot == NULL) {
        return 0;
    }
    rec = gNpcRecords;
    for (i = 0; i < 64; i++, rec++) {
        if (rec->used != 0 && rec->unk4 == id && rec->unk3 == kind) {
            for (j = 0; j < 4; j++) {
                if (rec->unk4C[j] == 0) {
                    rec->unk4C[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Script op: sets bit args[0] in the 12-byte row of D_0048AFB2 for the current area.
   File 2 only. */
s32 Script_SetRoomBit(s32 *args) {
    SetAreaFlag((u16 *)(D_0048AFB2 + *(u16 *)0x3137BC * 12), args[0]);
    return 0;
}

/* script_op_restart_kind5_zone: room script command, restart kind 5 zone.
   Room script command, restart type five byte parameter.
   Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters.
   File 2 only. */
s32 script_op_restart_kind5_zone(u32 *args) {
    Zone *z;
    s32 id;
    u8 b;
    u16 w;
    u16 v;

    id = args[0];
    v = args[1];
    b = args[2];
    w = args[3];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = v;
                ((ZoneF2Contact *)z)->value = b;
                FIELD(z, u16, 0x56) = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Script command: kills the given player.
   File 2 only. */
s32 Script_KillPlayer(u32 *args) {
    kill_player_actor(args[0]);
    return 0;
}
/* Script op: for each player whose byte at 0xBB0 equals the op's byte at +0, records the op's bytes at +4 and +8 in
   that player's row and, when the player's kind equals the local player, sets a flag.
   File 2 only. */
s32 Script_SetPlayerRow(PlayerRowOp *op) {
    s32 i;
    u8 first;
    u8 key;
    u8 zone;
    u8 second;

    key = op->key;
    first = op->unk4;
    second = op->unk8;
    zone = gGamePlayerNo[0];
    for (i = 0; i < 4; i++) {
        if (key == ((ActorF2 *)(gPlayers + i * 0x1100))->set) {
            gWorldState.players[i].placed = 0;
            gWorldState.players[i].room = first;
            gWorldState.players[i].point = second;
            if (zone == ((ActorF2 *)(gPlayers + i * 0x1100))->kind) {
                D_00491290[0] = 1;
            }
        }
    }
    return 0;
}

/* Scr_PlaySound: room script command play sound.
   Script op: plays sound +0 without a position (mode 0), at a player (mode 1; 4 means our own) or at the position from
   +8 on (mode 2).
   File 2 only. */
s32 Scr_PlaySound(s32 *op) {
    f32 pos[3];
    s32 who;
    s32 sound;

    sound = op[0];
    switch (op[1]) {
    case 0:
        request_bank2_sound_remapped(NULL, sound);
        break;
    case 1:
        who = op[2];
        if (who == 4) {
            who = gGamePlayerNo[0];
        }
        request_bank2_sound_remapped(((ActorF2 *)(gPlayers + who * 0x1100))->pos, sound);
        break;
    case 2:
        pos[0] = op[2];
        pos[1] = op[3];
        pos[2] = op[4];
        request_bank2_sound_remapped(pos, sound);
        break;
    }
    return 0;
}
#ifdef NON_MATCHING

/* Script op: finds the room entity table entry whose id equals the op's first word (remapped through gRoomNpcIds from
   200 up) and unregisters it.
   Draft, 27 words off: the original keeps the second argument pointer in v0 across the call (REG-ONLY, 4 attempts);
   next: a view struct for the op words.
   File 2 only. */
s32 Script_RemoveNpc(u32 *op) {
    u32 id;
    s32 i;

    id = op[0];
    if (id >= 0xC8) {
        id = gRoomNpcIds[id] + 0xC8;
    }
    if (func_00663960(id, op[1]) != 0) {
        for (i = 0; i < 64; i++) {
            if (gNpcRecords[i].unk4 == id) {
                unregister_first_room_actor_matching(1, i);
                break;
            }
        }
    }
    return 0;
}
#endif

/* Scr_NewModelCallbackTask: room script command new model callback task.
   Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments.
   File 2 only. */
s32 Scr_NewModelCallbackTask(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0,
        SceneCurve_StepSlotMatrix)) != NULL) {
        w = gOptions.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}

/* Script command: runs a scene routine.
   File 2 only. */
s32 func_0066FC30(s32 unused) {
    Effect_SpawnFromRequest();
    return 0;
}

/* Script command: clears flag 0x10 on the active room object with the given id; returns 0.
   File 2 only. */
s32 Script_ClearGridFlag10(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}

/* Script command: clears flag 0x40 on the active room object with the given id; returns 0.
   File 2 only. */
s32 Script_ClearGridFlag40(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x40;
            break;
        }
    }
    return 0;
}

/* script_op_condition_use_counter: room script command, condition use counter.
   Room script command, condition consume session counter.
   Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and
   skips the false branch when the test on it fails.
   File 2 only. */
s32 script_op_condition_use_counter(u32 *args) {
    s32 idx;
    s32 flag;
    s32 p;
    s32 *c;

    idx = args[0];
    flag = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (is_session_offline() == 1) {
        p = gGamePlayerNo[0];
    } else {
        p = 0;
    }
    if (flag != 0) {
        c = &gSessionCounters[p].c[idx];
        if (*c == 0) {
            Script_SkipFalseIf();
            return 2;
        }
        (*c)--;
    } else {
        c = &gSessionCounters[p].c[idx];
        if (*c != 0) {
            (*c)--;
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_IfFlagPair: room script command if flag pair.
   Script condition on a pair of flag banks (gWorldState and gWorldState.flagBanks[3]): with the second word set both
   bits must be
   set and clear respectively to continue, otherwise the first bit decides; skips the false branch otherwise.
   File 2 only. */
s32 Scr_IfFlagPair(u32 *args) {
    u32 n;
    s32 v;
    u32 w;

    n = args[0];
    v = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (v != 0) {
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            w = gWorldState.flagBanks[3][n >> 5];
            if (w & (1 << (n & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            w = gWorldState.flagBanks[3][n >> 5];
            if ((w & (1 << (n & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}

/* Script command: sets the given bit of the upper scene render mask.
   File 2 only. */
s32 f2_func_00671430(u32 *args) {
    Render_SetUpperMaskBit(args[0]);
    return 0;
}

/* Script op: gives a counter of a room its value for this difficulty: from the game's own rows for sources below 100,
   else from the rows of the room's script. Always returns 0.
   File 2 only. */
s32 Scr_SetCounterByDifficulty(s32 *op) {
    s32 table = op[0];
    s32 index = op[1];
    s32 source = op[2];

    if (source < 100) {
        D_004776E0[table][index] = D_007253B0[gGame.difficulty][source & 0xF];
    } else {
        D_004776E0[table][index] = ((ScriptCounts *)gOptions.script)->counts[gGame.difficulty][(source - 100) & 0xF];
    }
    return 0;
}

/* Script op: sets where a player stands to go through a door (0xABC) and the heading for it (0xAC8); player 4 means our
   own.
   File 2 only. */
s32 Scr_SetDoorStandPoint(u32 *op) {
    s32 who;
    ActorF2 *player;

    who = op[0];
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    player = (ActorF2 *)(gPlayers + who * 0x1100);
    player->standPos[0] = (f32)op[1];
    player->standPos[1] = (f32)op[2];
    player->standPos[2] = (f32)op[3];
    player->standHeading = (s16)op[4];
    return 0;
}

/* Script condition: passes when the running bit of timer +0 (gTimerRunningBits) is as the word at +4 says; otherwise,
   and for a number from 0x200 on, skips the false branch and returns 2. Counts the test in the script's counter.
   File 2 only. */
s32 Scr_IfTimerRunning(u32 *op) {
    u32 id;
    s32 expected;
    u32 *p;

    id = op[0];
    expected = op[1];
    gScriptIfDepth[D_00491291]++;
    if (id >= 0x200) {
        Script_SkipFalseIf();
        return 2;
    }
    if (expected != 0) {
        p = &gTimerRunningBits[id >> 5];
        if (!(*p & (1 << (id & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        p = &gTimerRunningBits[id >> 5];
        if (*p & (1 << (id & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script op: switches on the kind 5 zones with id args[0], starting their periodic effect when they were off, and sets
   their three halfwords from args[1] to args[3]; the second gets a random part limited by the top byte of args[2].
   File 2 only. */
s32 Script_StartRandomContactZone(u32 *args) {
    Zone *z;
    s32 id;
    u16 a;
    u16 c;
    s32 packed;
    s32 b;

    id = args[0];
    a = args[1];
    packed = args[2];
    c = args[3];
    b = (packed & 0xFFFF) + ((((u32)packed & 0xFF000000) >> 24) & random_number(0));
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                if (z->on == 0) {
                    create_periodic_effect_task(z);
                }
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_RestartKind5ZoneFull: room script command restart kind 5 zone full.
   Script op: like script_op_restart_kind5_zone with the full parameter set.
   File 2 only. */
s32 Scr_RestartKind5ZoneFull(u32 *args) {
    Zone *z;
    s32 id;
    s32 x;
    u16 w;
    s16 h;
    s32 c;
    u16 t;

    id = args[0];
    x = args[1];
    t = args[2];
    w = args[3];
    h = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    c = t;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = w;
                ((ZoneF2Contact *)z)->half = h;
                ((ZoneF2Contact *)z)->unk6A = 0;
                z->unk74 = x;
                FIELD(z, s32, 0x70) = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_IfPlayerCount: room script command if player count.
   Script op: counts the players whose id at 0x1E2 equals the op's first word, as present or absent, compares the count
   with the wanted number and skips the false branch of the script when the answer differs from the third word.
   File 2 only. */
s32 Scr_IfPlayerCount(s32 *op) {
    s32 id;
    s32 mode;
    u32 want;
    s32 count;
    u32 i;
    s32 miss;
    s32 hit;
    ActorF2 *player;
    s32 res;

    count = 0;
    hit = 1;
    miss = 0;
    id = op[0];
    want = op[1];
    mode = op[2];
    gScriptIfDepth[D_00491291]++;
    if (id == -1) {
        if (want == *(u32 *)&gCharacterCount) {
            count = 1;
        }
    } else {
        if (want > 6) {
            want -= 6;
            hit = 0;
            miss = 1;
        }
        if (want == 6) {
            want = *(u32 *)&gCharacterCount;
        }
        for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
            player = (ActorF2 *)(gPlayers + i * 0x1100);
            if (id == ((ActorFlagsF2 *)player)->unk1E2) {
                if (!(Char_IsOutOfGame(player, 0) & 0xFF)) {
                    count += hit;
                } else {
                    count += miss;
                }
            }
        }
        if (want != 5) {
            if (want != count) {
                count = 0;
            } else {
                count = 1;
            }
        }
    }
    res = 0;
    if ((mode == 1 && count == 0) || (mode == 0 && count != 0)) {
        Script_SkipFalseIf();
        res = 2;
    }
    return res;
}

/* Scr_IfNpcAnswer: room script command if NPC answer.
   Script condition: finds the NPC record with the id at +0 and the kind at +4 and compares the answer with the word at
   +0x10; test 4 asks whether the NPC is enabled in the room at +0xC. Passes when there is no such record. When it fails
   it skips the false branch and returns 2.
   File 2 only. */
s32 Scr_IfNpcAnswer(s32 *op) {
    s32 want;
    s32 id;
    s32 found;
    s32 kind;
    s32 type;
    s32 room;
    u32 i;
    NpcRecord *rec;

    id = op[0];
    kind = op[1];
    type = op[2];
    room = op[3];
    want = op[4];
    gScriptIfDepth[D_00491291]++;
    rec = gNpcRecords;
    for (i = 0; i < 64; rec++, i++) {
        if (rec->unk4 == id && rec->unk3 == kind) {
            break;
        }
    }
    found = 0;
    if ((u32)rec < (u32)D_003632F0) {
        switch (type) {
        case 4:
            if ((rec->unk7 & 1) && rec->unk1 == room) {
                found = 1;
            }
            break;
        }
    } else {
        found = want ^ 1;
    }
    if (found == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Script op: moves the first active enemy whose set bytes at 0xBC1 and 0xBC2 are those at +0 and +4 to the position
   from +8 on, and turns it to the heading at +0x14.
   File 2 only. */
s32 Scr_MoveEnemy(u32 *op) {
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
    u8 first;
    u8 second;
    s32 i;
    ActorRowF2 *t;

    x = (f32)op[2];
    y = (f32)op[3];
    z = (f32)op[4];
    heading = ((s16 *)op)[10];
    first = ((u8 *)op)[0];
    second = ((u8 *)op)[4];
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkBC1 == first && t->unkBC2 == second) {
            t->pos[0] = x;
            t->pos[1] = y;
            t->pos[2] = z;
            t->rotY = heading;
            break;
        }
    }
    return 0;
}

/* Script command: sets one bit of a flag array.
   File 2 only. */
s32 Script_SetBit(u32 *args) {
    u32 n = args[0];

    gWorldState.setFlags[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

/* Script command: sets the first matching record with the three given values.
   File 2 only. */
s32 func_00673B40(u32 *args) {
    set_first_matching_record2e((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}

/* Script command: runs a routine with three byte arguments.
   File 2 only. */
s32 func_00673B70(u32 *args) {
    EnemySet_SetReleased((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}

/* script_op_update_record_transform: room script command, update record transform.
   Room script command, update matching scene record transform.
   Script op: rewrites the position and one word of the first scene record that matches the given two bytes.
   File 2 only. */
s32 script_op_update_record_transform(u32 *args) {
    u16 w;
    s16 i;
    EnemySet *r;
    s32 x;
    u8 m;
    s32 y;
    u8 k;
    s32 z;

    x = args[2];
    y = args[3];
    z = args[4];
    w = args[5];
    k = args[0];
    m = args[1];
    r = gEnemySets;
    for (i = 0; i < D_0049135E[0]; i++, r++) {
        if (r->flag == k) {
            if (r->groupNumber == m) {
                r->pos[0] = x;
                r->pos[1] = y;
                r->pos[2] = z;
                r->rot[1] = w;
                break;
            }
        }
    }
    return 0;
}

/* Script op: sets how many of item +0 are left to the count at +4, at most a full stack; with a count of 0 an item with
   flag 0x40000 is taken from its holder instead. Item 0x1F is skipped when bit 0 of gRuleBits is set. Always returns
   0.
   File 2 only. */
s32 Script_SetItemCount(ItemCountOp *op) {
    ItemSlot *slot;
    s16 id;
    s16 count;
    s16 holder;
    u16 raw;

    raw = op->id;
    count = op->count;
    if (gRuleBits & 1) {
        if (raw == 0x1F) {
            return 0;
        }
    }
    id = raw;
    slot = ItemSlot_FindOwned(id, &holder);
    if (slot != NULL && slot->active != 0) {
        if (ItemSlot_GetInfo(slot->index)->max < count) {
            count = ItemSlot_GetInfo(slot->index)->max;
        }
        if (ItemSlot_TestFlags(slot->index, 0x40000) != 0 && count == 0) {
            Item_TakeFromHolder(id);
        } else {
            slot->count = count;
        }
    }
    return 0;
}

/* Script command: runs a second routine with a halfword and a byte from the command.
   File 2 only. */
s32 Script_SetItemNoGlint(u8 *p) {
    ItemPlace_SetNoGlint(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

/* Script command: runs a routine.
   File 2 only. */
s32 func_00674190(s32 unused) {
    func_00566D90();
    return 0;
}

/* Script command: runs a routine (calls func_001B3800).
   File 2 only. */
s32 func_00674360(s32 unused) {
    func_001B3800();
    return 0;
}

/* Script command: runs a routine (calls func_001B3810).
   File 2 only. */
s32 func_00674380(s32 unused) {
    func_001B3810();
    return 0;
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006CECE0(Thing *t) {
    (&jtbl_24A2A0)[t->act[1]](t);
}

/* Hides the actor and sets its flags at 0x546 and 0x32.
   File 2 only. */
void Thanatos_Hidden(ActorF2 *a) {
    a->visible = 0;
    a->moveFlags = 0xF;
    a->noHitTimer = 0xFF;
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006CF640(Thing *t) {
    jtbl_0074C860[t->act[1]](t);
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006D2F00(Thing *t) {
    (&jtbl_24A2A8)[t->act[1]](t);
}

/* Resets the actor's counters, light vectors and a few flags to their start values.
   File 2 only. */
void Thanatos_ChooseNext(ActorF2 *a) {
    a->unkD81 = 0;
    a->unkD84 = 0;
    a->unkC4C = 0;
    Thanatos_PickCalmAction((Thing *)a);
    a->shadowDef = D_0074CAF0[0];
    a->hitShape = *(s32 *)0x24A320;
    *(Vec4F *)a->unkC8C = *(Vec4F *)D_007350EC[0][0];
    *(Vec4F *)a->sphere = *(Vec4F *)a->unkC8C;
    *(Vec4F *)a->prevSphere = *(Vec4F *)a->sphere;
    if ((u8)func_006D4B20(a) != 0) { /* match: the empty test leaves the original's `andi v1,v0,0xff` */
        return;
    }
}

/* Whether this player owns the actor's room, where the session asks for an owner.
   File 2 only. */
s32 Enemy_IsRunHere(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* Returns whether bit 0x40 of the actor's byte at 0x143 is set.
   File 2 only. */
s32 func_006C4DA0(ActorF2 *a) {
    return (a->hitFlags & 0x40) != 0;
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006D6AD0(Thing *t) {
    (&jtbl_24A32C)[t->act[1]](t);
}

/* Empty function.
   File 2 only. */
void func_006D6CB0(void) {
}

/* Empty function.
   File 2 only. */
void func_006D6CC0(void) {
}

/* Reads the actor's third action byte when it has a target.
   File 2 only. */
static void Enemy60_UnusedStepRead(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: a switch on the step whose one case returns: only the step's load is left */
        switch (a->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the wait time of the state being entered from the actor's delay, then polls the target.
   File 2 only. */
void Enemy60_SetStepTimers(ActorF2 *a) {
    s32 delay;
    u8 action;

    a->timer1 = 0;
    a->timer0 = 0;
    action = a->act[0];
    switch (action) {
    case 1:
        switch (a->act[1]) {
        case 0:
            delay = a->unkBC4;
            if (delay != 0) {
                a->timer1 = (u8)delay * 10;
            } else {
                a->timer1 = 240 / gFrameStep;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy60_UnusedStepRead(a);
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006DA2B0(Thing *t) {
    (&jtbl_24A338)[t->act[1]](t);
}

/* Whether this player owns the actor's room, where the session asks for an owner.
   File 2 only. */
s32 func_006DE5A0(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* Returns 0.
   File 2 only. */
s32 func_006DEF60(void) {
    return 0;
}

/* Script op: gives the character who plays Cindy (character 7) as many of item args[0] (300 to 302) as args[1], up to
   three in all, if she carries item 0x19D. Always returns 0.
   File 2 only. */
s32 Scr_GiveCindyExtraItems(u32 *args) {
    u8 has = 0;
    u16 id = args[0];
    s32 i;
    s32 k;
    s32 m;
    s32 count = args[1];
    s32 n = 0;
    DrawObjFull *p = (DrawObjFull *)gPlayers;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (!(id >= 0x12C && id <= 0x12E)) {
        return 0;
    }
    for (i = 0; i < *(s32 *)&gCharacterCount; i++, p++) {
        if (p->active != 0 && p->character == CHARACTER_CINDY) {
            for (k = 0; k < 32; k++) {
                if ((slot = p->extraItems[k]) != 0) {
                    it = gRoomItems[slot].itemId;
                    if (it == 0x19D) {
                        has = 1;
                    } else if (id == it) {
                        n++;
                    }
                }
            }
            if (has != 0 && n < 3) {
                count = count + n > 3 ? 3 - n : count;
                for (m = 0; m < count; m++) {
                    e = ItemSlot_NewOwned(p->kind, id, 1);
                    if (e == NULL) {
                        return 0;
                    }
                    Char_AddExtraItem(p, e->index);
                }
            }
        }
    }
    return 0;
}
