/* FILE 2 ONLY | game > scripts > scripts_11_f2.c */
/* File 2's copies of room script ops (loop back, item places, NPC items, the flag bank, map levels, room
   variant, music streams, player bytes and start points) and the helpers they use. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "zonerec.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "ver.h"
#include "ctrl.h"
#include "model.h"
#include "motionm.h"
#include "door_slot_tasks.h"
#include "room_change_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "game_scripts_types.h"
#include "actor_step.h"
#include "room_model_turn.h"
#include "game_items_room_items_decls.h"
#include "game_scripts_f1_decls.h"
#include "avatar_scene_f1_decls.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

extern s32 gScript[];
extern s32 D_0048BEB8[];

/* The vector at 0xD2C of the actors Actor_IsAtSavedPoint looks at. */
#define VEC_D2C(a) ((f32 *)&(a)->unkD2C)
extern u8 D_475080[];
extern u8 D_47C279[][0x1100];       /* (in gPlayers) byte 0x549 of each player */
extern u8 D_4900F0[][3];
extern u8 D_490190[];
void Effects_EndFlaggedEffects(s32 unused);
s32 resolve_resource_byte_id_table16(u8 id);
void Char_SaveStart(ActorF2 *a);
void Char_SendUpdate(ActorF2 *a, s32 kind);

typedef struct {
    u16 id; /* 0x00 */
    u8 pad2[2];
    u32 flag; /* 0x04 */
} ItemFlagOp;

typedef struct {
    s8 kind; /* 0x00 */
    u8 pad1[3];
    s16 key; /* 0x04 */
    u8 pad6[2];
    s8 who; /* 0x08 */
} NpcOpArgs;
extern NpcRecord gNpcRecords[];
s32 Char_FindItemSlot(ActorF2 *a, u16 id, u8 who);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
void Player_LeaveRoomTemporarily(DrawObjFull *p);
void func_006634C0(s32 id, s32 a);

typedef struct {
    u8 kind; /* 0x00 */
    u8 pad1[3];
    u8 id; /* 0x04 */
    u8 pad5[3];
    s32 flag; /* 0x08 */
} ScriptOpArgs;

extern u32 gCharacterCount;
u8 *Char_Get(s32 kind, s32 id);
extern u16 D_47C806[];      /* gPlayers[0].unkAD6 */

extern Thing gEnemyPool[50];

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC48];
    u8 owner; /* 0xC48 */
    u8 padC49[0xC5C - 0xC49];
    f32 speed; /* 0xC5C */
    u8 route[12]; /* 0xC60: the route point, three floats */
    u8 padC6C[0xDB0 - 0xC6C];
} EnemyF2Route;

extern u8 gFrameStep;

void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

/* An actor that returns to a home position: the position at 0xD2C, the heading at 0xD64 and an index at 0xD88. */
typedef struct {
    u8 pad00[0xD2C];
    Vec3 home; /* 0xD2C */
    u8 padD38[0xD64 - 0xD38];
    s16 homeYaw; /* 0xD64 */
    u8 padD66[0xD88 - 0xD66];
    u8 index; /* 0xD88 */
} HomeActor;

extern s8 D_24A2F6[4];
extern s8 D_24A318[4];
extern Thing *gThanatosTarget;
extern void (*D_24A290[2])(Thing *);
void Thanatos_ChooseNext(Thing *t);
extern void (*D_0074C890[])(Thing *);

extern void (*jtbl_0074C8B8[])(Thing *t);
extern void (*jtbl_24A298[2])(Thing *t);

extern s16 D_0074DD6A[];
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original leaves
   D_0074DD6A[0] in a1 when it calls flmatInit33, so this file declares it with a second argument and keeps its own
   declarations of the maths functions instead of including vu0.h. */
void flmatInit33();

extern s16 D_24B2A4;

s8 notice_if_run_by_this_machine(Thing *t, void *p, s32 a, s32 b, f32 c);

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Script op 2 (SCR_OP_LOOP_BACK), File 2's copy of Scr_LoopBack: sets the current thread's pc (gScript) to its loop
   point (D_0048BEB8, which Scr_LoopStart sets); returns 1, the pc is set.
   File 2 only. */
s32 Scr_LoopBackF2(void) {
    u8 n = D_00491291[0];

    gScript[n] = D_0048BEB8[n];
    return 1;
}

/* Script op 10 (SCR_OP_LOOP_BACK_AND_YIELD), File 2's copy of Scr_LoopBackAndYield: the same body as
   Scr_LoopBackF2 (checked against the assembly). The yield is not here: the interpreter stops for this frame after
   opcode 10.
   File 2 only. */
s32 Scr_LoopBackAndYieldF2(void) {
    u8 n = D_00491291[0];

    gScript[n] = D_0048BEB8[n];
    return 1;
}

/* Script op 0x33 in File 2 (Scr_PlaceItemAgain): the item at place args[0] is placed again and, lying in this room,
   gets its pick-up area (ItemSlot_PlaceAgain).
   File 2 only. */
s32 Scr_PlaceItemAgainF2(s16 *arg) {
    ItemSlot_PlaceAgain(*arg);
    return 0;
}

/* Script op: for each NPC record of the given model and variant, puts the carried item whose id is the one at +4 in its
   hand; always returns 0.
   File 2 only. */
s32 Scr_NpcHoldItem(NpcOpArgs *op) {
    s32 i;
    s32 j;
    s16 key;
    s8 kind;
    s8 who;
    NpcRecord *r;
    u8 item;

    kind = op->kind;
    key = op->key;
    who = op->who;
    if (kind < 0 || key < 0) {
        return 0;
    }
    r = gNpcRecords;
    for (i = 0; i < 64; i++, r++) {
        if (r->used != 0 && r->unk4 == kind && r->unk3 == who) {
            for (j = 0; j < 4; j++) {
                item = r->unk4C[j];
                if (item != 0 && key == gRoomItems[item].itemId) {
                    r->unk50 = item;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Script command: sets a flag in the bounded byte bank.
   File 2 only. */
s32 Script_SetFlag(s32 *arg) {
    FlagBank_Set(*arg);
    return 0;
}

/* Script command: shows a map level.
   File 2 only. */
s32 Scr_ShowMapLevel(s32 *arg) {
    Map_ShowLevel(*arg);
    return 0;
}

/* Scr_SetRoomVariant: room script command set room variant.
   Script command: sets the variant of a room.
   File 2 only. */
s32 Scr_SetRoomVariant(s32 *arg) {
    gWorldState.roomVariant[arg[0]] = arg[1];
    return 0;
}

/* Script command: unless our character is out of the game, sets D_0048BF89 and D_00389696 and sends its final state to
   the others; returns 0.
   File 2 only. */
s32 Script_SendOutLocalPlayer(u32 *args) {
    if (Char_IsOutOfGame(&gPlayers[gGamePlayerNo[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    Player_LeaveRoomTemporarily(&gPlayers[gGamePlayerNo[0]]);
    return 0;
}

/* Script command: sets byte unk54D of every player to args[0]; returns 0.
   File 2 only. */
s32 Script_SetAllPlayersForm(u8 *p) {
    s32 i;
    u8 v = *p;
    s32 n = gCharacterCount;

    for (i = 0; i < n; i++) {
        gPlayers[i].form = v;
    }
    return 0;
}

/* Script command: sets the first byte of a row of the three-byte table at 0x4900F0 to 0xFF, unless it is 0.
   File 2 only. */
s32 func_0066E730(u8 *arg) {
    u8 *row = D_4900F0[arg[0]];

    if (row[0] != 0) {
        row[0] = 0xFF;
    }
    return 0;
}

/* Script command: marks the start record of each of the four players that has one as used (0xFF); returns 0.
   File 2 only. */
s32 func_0066E940(void) {
    u32 i;
    u8 *e;

    for (i = 0; i < 4; i++) {
        e = &gWorldState.players[i].placed;
        if (e[0] != 0) {
            e[0] = 0xFF;
        }
    }
    return 0;
}

/* Scr_FadeOutStream: room script command fade out stream.
   Script command: ramps the level of stream channel 0 down to 0 over the given frames.
   File 2 only. */
s32 Scr_FadeOutStream(s32 *arg) {
    configure_stream_channel_level_ramp(0, 0, *arg);
    return 0;
}

/* Scr_FadeInStream: room script command fade in stream.
   Script command: ramps the level of stream channel 0 to 0x7F over the given frames.
   File 2 only. */
s32 Scr_FadeInStream(s32 *arg) {
    configure_stream_channel_level_ramp(0, 0x7F, *arg);
    return 0;
}

/* Script command: runs func_006634C0 for NPC args[0] with args[1]; ids from 200 are the room's own (gRoomNpcIds).
   Returns 0.
   File 2 only. */
s32 func_0066EF40(u32 *p) {
    u32 id = p[0];

    if (id >= 0xC8) {
        id = gRoomNpcIds[id] + 0xC8;
    }
    func_006634C0(id, p[1]);
    return 0;
}

/* Script command: sets a byte of the table that follows the room variants.
   File 2 only. */
s32 func_0066F2A0(s32 *arg) {
    D_490190[arg[0]] = arg[1];
    return 0;
}

/* Scr_StartEffect: room script command start effect.
   Script command: starts one of the two scene effects Room_StartEffectSet knows.
   File 2 only. */
s32 Scr_StartEffect(s32 *arg) {
    Room_StartEffectSet(*arg);
    return 0;
}

/* Scr_EndEffects: room script command end effects.
   Script command: ends the effects that have flag 0x20000.
   File 2 only. */
s32 Scr_EndEffects(s32 *arg) {
    Effects_EndFlaggedEffects(*arg);
    return 0;
}

/* Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id.
   File 2 only. */
s32 func_0066FC50(u8 *arg) {
    D_475080[(u8)resolve_resource_byte_id_table32(*arg)] &= 0x7F;
    return 0;
}

/* Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id.
   File 2 only. */
s32 func_0066FC90(u8 *arg) {
    D_475080[(u8)resolve_resource_byte_id_table32(*arg)] |= 0x80;
    return 0;
}

/* Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id.
   File 2 only. */
s32 func_0066FCD0(u8 *arg) {
    D_475080[(u8)resolve_resource_byte_id_table16(*arg)] &= 0x7F;
    return 0;
}

/* Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id.
   File 2 only. */
s32 func_0066FD10(u8 *arg) {
    D_475080[(u8)resolve_resource_byte_id_table16(*arg)] |= 0x80;
    return 0;
}

/* Scr_EnableGridPart: room script command enable grid part.
   Script command: enables a room grid object and rebuilds the room's collision.
   File 2 only. */
s32 Scr_EnableGridPart(s8 *arg) {
    Grid_EnableById(*arg);
    return 0;
}

/* Scr_DisableGridPart: room script command disable grid part.
   Script command: disables a room grid object.
   File 2 only. */
s32 Scr_DisableGridPart(s8 *arg) {
    Grid_Disable(*arg);
    return 0;
}

/* Script op: raises the event flag at +8 when some player's character record matches the kind at +0 and the id at +4;
   always returns 0.
   File 2 only. */
s32 Scr_FlagIfCharacterIn(ScriptOpArgs *op) {
    s32 flag;
    u8 kind;
    u8 id;
    u32 i;
    u8 *rec;

    flag = op->flag;
    kind = op->kind;
    id = op->id;
    for (i = 0; i < gCharacterCount; i++) {
        rec = Char_Get(2, Char_GetHitterIndex(&gPlayers[i]));
        if (rec != NULL && rec[3] == kind && rec[4] == id) {
            EvFlag_PutAsOurs(flag, 1);
            break;
        }
    }
    return 0;
}

/* Script command: clears one bit of the upper scene render mask.
   File 2 only. */
s32 func_00671410(s32 *arg) {
    Render_ClearUpperMaskBit(*arg);
    return 0;
}

/* Script command: stores the halfword at 0x475078.
   File 2 only. */
s32 func_00671690(s32 *arg) {
    *(s16 *)0x475078 = *arg;
    return 0;
}

/* Scr_SetDoorZone: room script command set door zone.
   Script command: sets two values on the door zone with the given id.
   File 2 only. */
s32 Scr_SetDoorZone(u32 *args) {
    ZoneRec *z;
    u16 v = args[1];
    u8 b = args[2];

    z = Zone_FindDoor(args[0]);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
        z->unk72 = b;
    }
    return 0;
}

/* Script command: has our character react with reaction args[0] (unkAD4, unkAD5); returns 0.
   File 2 only. */
s32 Scr_MakeCharacterReact(s32 *args) {
    s32 v = args[0];
    u8 me = gGame.playerNo;

    gPlayers[me].reactionPending = 1;
    gPlayers[me].reaction = v;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: unkAD6 under its own
       symbol; through gPlayers the base address is another one. */
    *(u16 *)((u8 *)D_47C806 + me * 0x1100) = 0xFFFF;
    return 0;
}

/* Script command: sets byte 0x549 of a player.
   File 2 only. */
s32 func_00671810(s32 *arg) {
    D_47C279[arg[0]][0] = arg[1];
    return 0;
}

/* Scr_CloseMenus: room script command close menus.
   Script command: gives our character flag 0x400, keeps the map from being opened and closes the game's menus; returns
   0.
   File 2 only. */
s32 Scr_CloseMenus(void) {
    gPlayers[gGame.playerNo].flags |= 0x400;
    gGame.unkB9 |= 3;
    ItemMenu_CloseStatus();
    return 0;
}

/* Script command: gives player args[0] (4: ours) flag 0x80000; returns 0.
   File 2 only. */
s32 Script_SetPlayerFlag80000(u32 *args) {
    u32 n = args[0];

    if (n == 4) {
        n = gGamePlayerNo[0];
    }
    if (n < 4) {
        gPlayers[n].flags |= 0x80000;
    }
    return 0;
}

/* Script command: clears the four fact words at 0x491188.
   File 2 only. */
s32 Scr_ClearFacts(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        gWorldState.countedItemUses[i] = 0;
    }
    return 0;
}

/* Scr_SetLastPickedItem: room script command set last picked item.
   Script command: sets the id of the item picked last.
   File 2 only. */
s32 Scr_SetLastPickedItem(s32 *arg) {
    gWorldState.countedItem = *arg;
    return 0;
}

/* Script command: adds 1 to the current script's counter; returns 0.
   File 2 only. */
s32 Script_EnterAlwaysTrueIf(void) {
    gScriptIfDepth[D_00491291[0]] += 1;
    return 0;
}

/* script_op_arm_type35_records: room script command, arm type 35 records.
   Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two
   values; returns 0.
   File 2 only. */
s32 script_op_arm_type35_records(s32 *args) {
    u8 id;
    s16 hp;
    s32 b;
    s32 a;
    s32 i;
    EnemySet *s;
    Thing *t;

    id = args[0];
    b = args[1];
    hp = args[2];
    a = args[3];
    if (id <= 0 || hp <= 0) {
        return 0;
    } else {
        for (i = 0, s = gEnemySets; i < 256; i++, s++) {
            if (s->owner == id && s->type == 0x35 && s->params[0] == 0) {
                s->hp = hp;
                s->params[0] = 1;
                s->params[1] = a;
                s->params[2] = b;
            }
        }
        for (i = 0, t = gEnemyPool; i < 50; i++, t = (Thing *)((EnemyF2Route *)t + 1)) {
            if (t->active != 0 && ((EnemyF2Route *)t)->owner == id && t->kind == 0x35 && t->params[0] == 0) {
                t->hp = hp;
                t->params[0] = 1;
                t->params[1] = a;
                t->params[2] = b;
            }
        }
    }
    return 0;
}

/* Script op: raises or clears the flag at +4 (in gWorldState) by whether the local player holds the item at +0; always
   returns 0, and does nothing for a computer-controlled partner.
   File 2 only. */
s32 Scr_FlagIfHoldingItem(ItemFlagOp *op) {
    u8 who;
    u16 id;
    u32 flag;
    ActorF2 *player;

    who = gGamePlayerNo[0];
    id = op->id;
    flag = op->flag;
    player = (ActorF2 *)&gPlayers[who];
    if (player == NULL || player->active == 0 || player->unkBB4 != 0) {
        return 0;
    }
    if (Char_FindItemSlot(player, id, who) & 0xFF) {
        gWorldState.flags[flag >> 5] |= 1 << (flag & 0x1F);
    } else {
        gWorldState.flags[flag >> 5] &= ~(1 << (flag & 0x1F));
    }
    return 0;
}

/* Plays motion 7, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts
   it in action 5.
   File 2 only. */
void Thanatos_StepTurnAround(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Starts action 7 and picks its step from a per-slot table for the room variants 4, 0x50 and 0x56, then puts the actor
   back at its home position and heading.
   File 2 only. */
void Thanatos_StartGoHome(ActorF2 *a) {
    HomeActor *h = (HomeActor *)a;

    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0xFF;
    a->act[3] = 0;
    switch (a->room) {
    case 0x4:
    case 0x50:
        if (D_24A2F6[h->index] == 1) {
            a->act[1] = 0;
        } else {
            a->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_24A318[h->index] == 1) {
            a->act[1] = 0;
        } else {
            a->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)a->pos = h->home;
    a->rot[1] = h->homeYaw;
}

/* Whether the actor's points at 0xD2C and 0xC60 are the same.
   File 2 only. */
u8 Actor_IsAtSavedPoint(ActorF2 *a) {
    if (VEC_D2C(a)[0] != a->unkC60[0]) {
        return 0;
    }
    if (VEC_D2C(a)[1] != a->unkC60[1]) {
        return 0;
    }
    return VEC_D2C(a)[2] == a->unkC60[2];
}

/* Whether the actor's points at 0xABC and 0xC60 are the same.
   File 2 only. */
u8 func_006D0950(ActorF2 *a) {
    if (a->standPos[0] != a->unkC60[0]) {
        return 0;
    }
    if (a->standPos[1] != a->unkC60[1]) {
        return 0;
    }
    return a->standPos[2] == a->unkC60[2];
}

/* Runs the handler for the enemy's current substate, then sets player flag 0x50 outside scenes 0x15 to 0x17.
   File 2 only. */
void Thanatos_RunAction(Thing *t) {
    D_0074C890[t->act[1]](t);
    if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Works out the turn step and the number of frames the actor needs to face a target point.
   File 2 only. */
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)Geom_HeadingTo(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * gFrameStep;
        t->turnStep = -speed;
        t->timer0 = (diff - 0x8000) / speed;
    } else {
        speed = frames * gFrameStep;
        t->turnStep = speed;
        t->timer0 = diff / speed;
    }
}

/* Whether the Thanatos should let go of its target (gThanatosTarget): a player or NPC that is out of the game, has bit
   0x400 or 8 of 0xBB8, or is in motion kind 0xA; with any other target, whether the actor's flag 0xC4A is 0.
   Caterpillar_ShouldDropTarget for the Thanatos's target.
   File 2 only. */
s32 func_006D2460(ActorF2 *a) {
    ActorF2 *t;

    t = (ActorF2 *)gThanatosTarget;
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame((DrawObjFull *)t, 0) == 0) {
            t = (ActorF2 *)gThanatosTarget;
            if (!(t->unkBB8 & 0x400)) {
                if (t->motionKind != 0xA && !(t->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 1 while the Thanatos's target (gThanatosTarget) is a player or NPC who is in the game, without bit 0x400 or 8 of
   0xBB8 and not in motion kind 0xA; with any other target, the actor's flag 0xC4A. Caterpillar_CanKeepTarget for the
   Thanatos's target.
   File 2 only. */
u8 Thanatos_CanKeepTarget(ActorF2 *a) {
    ActorF2 *t;

    t = (ActorF2 *)gThanatosTarget;
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame((DrawObjFull *)t, 0) == 0) {
            t = (ActorF2 *)gThanatosTarget;
            if (!(t->unkBB8 & 0x400)) {
                if (t->motionKind != 0xA && !(t->unkBB8 & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

/* The frames of motion 0xC8 that start something: returns 0x2A, 0x18, 0x1A or 0x28 on them and 0 on the others; 1
   during another motion, 0 while the target is within 300 units. Frames count in pairs (0x1A or 0x1B). @bug: the mask
   0x7E drops bit 7, so frame 0x8C is never seen and frames 0x9A, 0xB0, 0xBE and 0xEC count as 0x1A, 0x30, 0x3E and
   0x6C.
   File 2 only. */
s32 func_006C21E0(ActorF2 *a) {
    if (a->targetDist <= 300.0f) {
        return 0;
    }
    if (a->unk1F2 == 0xC8) {
        switch ((u8)((u8)(u32)a->motionTracks & 0x7E)) { /* Written this way so it rebuilds the original exactly; the
        game plays the same. match: without the casts the function is 2 instructions
                                                            shorter */
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Returns the requested kind while the target is within that kind's range, else 0; while its score (0xC00) is below 250
   the range does not matter.
   File 2 only. */
s32 filter_kind_by_distance(ActorF2 *a, s32 kind) {
    if (a->unkC00[a->targetIndex] < 0xFA) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (a->targetDist <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (a->targetDist <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (a->targetDist <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Runs the handler for the enemy's current substate with its target in gThanatosTarget (Thanatos_ChooseNext without
   one), then sets player flag 0x50 outside scenes 0x15 to 0x17.
   File 2 only. */
void Thanatos_RunSpottedAction(Thing *t) {
    Thing *tg = (Thing *)t->target;

    gThanatosTarget = tg;
    if (tg == NULL) {
        Thanatos_ChooseNext(t);
        return;
    }
    D_24A290[t->act[1]](t);
    if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its
   current substate.
   File 2 only. */
void Thanatos_RunUntouchableAction(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_0074C8B8[t->act[1]](t);
}

/* Sets flag 1 on the actor and runs the handler for its current substate.
   File 2 only. */
void func_006D4680(Thing *t) {
    t->enemyFlags |= 1;
    jtbl_24A298[t->act[1]](t);
}

/* While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of
   model bone 1.
   File 2 only. */
void func_006D47F0(Thing *t) {
    f32 f;

    if (D_0074DD6A[0] == (u16)t->layers[0].motion) {
        f = t->layers[0].frame;
        if (!(f < 240.0f) && f <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->blockTable)[1]->local[0], D_0074DD6A[0]);
            return;
        }
    }
}

/* Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the
   player's number or -1.
   File 2 only. */
s8 func_006D4F90(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= -0x8000;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
        if (notice_if_run_by_this_machine(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return gSharedLoopCounter;
        }
        p++;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Tells whether the line from the actor to the one in gThanatosTarget is blocked on grid 0.
   File 2 only. */
s32 Enemy_IsTargetBlocked(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, gThanatosTarget->pos, 0x20FFFF, 0, &hit) != 0;
}

/* Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same.
   File 2 only. */
s32 Enemy_IsInBusyAction(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}

/* Thanatos's animation events (type 43): the sounds and attacks tied to frames of each animation. A Thanatos of
   another variant (unkBD2 not 0) uses MotionActor_PlayFrameSounds instead. The table D_00718320 lists it for its type.
   In: t, Thanatos; speed, how fast its animation plays. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_PlayMotionEvents(MotionActor *t, f32 speed) {
    if (t->def != 0) {
        MotionActor_PlayFrameSounds(t, speed);
        return;
    }
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        switch (t->unk8) {
        case 9:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
            Enemy_SetAttackAtFrame(0x16, t, 2, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x58, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->unk8) {
        case 9:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        case 8:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
            /* falls through: the default arm runs as well */
        default:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x6E, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0xCD:
        break;
    case 0x12C:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x20, t, 0, 0x6C, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x9A, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        Enemy_SetAttackAtFrame(0, t, 2, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0, t, 0, 1, speed);
        break;
    case 0x138:
        Enemy_SetAttackAtFrame(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x18, t, 0, 0x82, speed);
        Enemy_PlayVariedSoundAtFrame(0x1E, t, 7, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xC2, t, 4, 0, speed);
        break;
    }
}

/* Script command: sets two values on the door zone with the given id.
   File 2 only. */
s32 func_006D8C10(u32 *args) {
    ZoneRec *z;
    u16 v = args[1];
    u8 b = args[2];

    z = Zone_FindDoor(args[0]);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
        z->unk72 = b;
    }
    return 0;
}

/* Script op: for each computer-controlled partner sets the byte at 0x10D0 to 2, 1 or 0 for args[0] of 2, 1 or anything
   else.
   File 2 only. */
s32 func_006D97F0(s32 *args) {
    ActorF2 *row;
    s32 i;
    s32 mode = args[0];

    for (i = 0; i < 8; i++) {
        row = (ActorF2 *)&gPlayers[i];
        if (row->active != 0 && row->unkBB4 != 0) {
            if (mode != 2) {
                if (mode != 1) {
                    row->unk10D0 = 0;
                } else {
                    row->unk10D0 = 1;
                }
            } else {
                row->unk10D0 = 2;
            }
        }
    }
    return 0;
}

/* Script command: sets byte 0x32 and status 0x10000000 of one of the first three players, when it is in use.
   File 2 only. */
s32 Script_SetPlayerStatusFlag(u32 *arg) {
    u32 n = *arg;
    DrawObjFull *p;

    if (n >= 3) {
        return 0;
    }
    p = &gPlayers[n];
    if (p->active == 0) {
        return 0;
    }
    p->unk31[1] = 1;
    p->status |= 0x10000000;
    return 0;
}

/* Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and
   puts it in action 5.
   File 2 only. */
void Enemy_StepTurnAround(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 0xA, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 0xA, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* The step the enemy's attack motion 0xC8 gives this frame: 0 within 300 of its target; else 1 unless motion 0xC8
   plays, else 0x2A, 0x18, 0x1A, 0x28 or 0x18 on frames 0x1A, 0x30, 0x3E, 0x6C and 0x8C (0 on other frames). Like
   func_006C21E0, but on the exact frame, so all five are reached.
   File 2 only. */
s32 func_006D2B30(ActorF2 *a) {
    if (a->targetDist <= 300.0f) {
        return 0;
    }
    if (a->unk1F2 == 0xC8) {
        switch ((u8)(u32)a->motionTracks) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of
   model bone 1.
   File 2 only. */
void func_006DDD20(Thing *t) {
    f32 f;

    if (D_0074DD6A[0] == (u16)t->layers[0].motion) {
        f = t->layers[0].frame;
        if (!(f < 240.0f) && f <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->blockTable)[1]->local[0], D_0074DD6A[0]);
            return;
        }
    }
}

/* Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the
   player's number or -1.
   File 2 only. */
s8 func_006DE4B0(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= -0x8000;
    for (D_24B2A4 = 0; D_24B2A4 < 4; D_24B2A4++) {
        if (notice_if_run_by_this_machine(t, p, 0x5550, 0xD, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return D_24B2A4;
        }
        p++;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Puts the actor in action 1, step 0xE1, saves its start position and sends its state to the other players.
   File 2 only. */
void Char_ResetToStart(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xE1;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) tell the other players' machines (update kind 3) */
}
