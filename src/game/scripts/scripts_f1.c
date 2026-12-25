/* FILE 1 ONLY | game > scripts > scripts_f1.c */
/* File 1's room script ops (instructions of the small program each room carries to run its events): flags, map
   floors, room variants, sounds, scene effects, room objects, item places, the render mask, special enemies and
   partners, plus three enemy steps placed here. Each op gets the numbers after its code (args[0], args[1] ...) and
   answers 0 to go on, or 2 when an if failed and it jumped.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "script.h"
#include "job.h"
#include "crow_actions.h"
#include "enemy_update.h"
#include "script_range_step.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "game_scripts_types.h"
#include "game_flow_flags_and_messages_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "tentacle_tip.h"


typedef struct {
    u8 pad0[3];
    s8 live;
    u16 key;
    u16 id;
    u8 pad8[0x34];
} ResRecord;
extern ResNode *gZoneList;
extern ResRecord gRoomItems[];


void Effects_EndFlaggedEffects(s32 n);
void invalidate_local_registry_ownership(void);


/* A 12-byte record that starts with 16 flags. */
typedef struct {
    u16 bits;
    u8 pad2[10];
} BitRec;

extern BitRec D_0048AFB4[];

/* One of the room's extra object slots (gRoomObjects[32], 0x3C bytes each). */
typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x21];
    s32 flags;
    u8 unk28[0x14];
} ExtraSlot;

extern ExtraSlot gRoomObjects[32];
extern u8 D_0048C019[];

extern u16 D_00470928[];

extern EnemySet gEnemySets[0x100];
extern Thing gEnemyPool[0x32];

void *ItemPlace_SetNoGlint(s32 place, s32 on);
void Char_StartReaction(DrawObjFull *o);
void Partner_SetGoal(DrawObjFull *o, u16 a);

void Partner_EnterOrLeaveRoom(DrawObjFull *p, s32 a);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *o, s32 a);
extern void (*D_0023B3A0[2])(Thing *t);
extern Thing *D_0023C028;
extern void (*D_00709240[])(Thing *t);
void Enemy_RecoverFromHit(void);
void Thanatos_PickActionFromTable();
extern u8 D_007092B0[][4];
s8 Actor_FindPlayerBehind(Thing *t);

/* Room script op 0x3E: finds the zone (kind 0x80) of the item lying in the room with key args[0] and sets its mode to 1
   with args[1], args[2] and args[3]. Nothing happens in a room with no zones. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_matching_resource_triplet(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 1;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* Room script op 0x3F: as op 0x3E, with mode 2. Nothing happens in a room with no zones. Returns 0 (the script goes
   on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_matching_resource_two(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 2;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* Room script op 0x44: sets flag args[0] of the flag bank (FlagBank_Set). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_flag_value_adapter(u32 *args) {
    FlagBank_Set(args[0]);
    return 0;
}

/* Room script op 0x49, an if: passes when flag args[0] of the flag bank (D_0048AE10) is set and args[1] is not 0, or is
   clear and args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on
   from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_condition_byte_flag_bank(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((D_0048AE10[n >> 3] & (1 << (n & 7))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_0048AE10[n >> 3] & (1 << (n & 7))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x4C: shows floor args[0] of the map (Map_ShowLevel). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_ShowMapLevel(u32 *args) {
    Map_ShowLevel(args[0]);
    return 0;
}

/* Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1]. Returns 0 (the script
   goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_SetRoomVariant(u32 *args) {
    gWorldState.roomVariant[args[0]] = args[1];
    return 0;
}

/* Room script op 0x61: makes player args[0] dead (Player_ForceDead). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_ForcePlayerDead(u32 *args) {
    Player_ForceDead(args[0]);
    return 0;
}

/* Room script op 0x73: plays sound args[0]. args[1] says where from: 0 nowhere in particular, 1 at player args[2] (4 is
   ours), 2 at the point args[2], args[3], args[4] (game units). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_sound_with_optional_position(s32 *args) {
    Vec3 p;
    s32 who;
    s32 sound = args[0];

    switch (args[1]) {
    case 0:
        request_bank2_sound_remapped(NULL, sound);
        break;
    case 1:
        who = args[2];
        if (who == 4) {
            who = *(u8 *)0x48BF7D;
        }
        request_bank2_sound_remapped(gPlayers[who].pos, sound);
        break;
    case 2:
        p.x = args[2];
        p.y = args[3];
        p.z = args[4];
        request_bank2_sound_remapped(&p.x, sound);
        break;
    }
    return 0;
}

/* Room script op 0xA6: starts scene effect set args[0] (Room_StartEffectSet). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_call_scene_parameter_577ab0(u32 *args) {
    Room_StartEffectSet(args[0]);
    return 0;
}

/* Room script op 0xA7: ends the effects that carry the flag (Effects_EndFlaggedEffects). Returns 0 (the script goes
   on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_call_scene_parameter_577b00(u32 *args) {
    Effects_EndFlaggedEffects(args[0]);
    return 0;
}

/* Room script op 0xB7, an if: passes when bit args[1] of row args[0]'s flag word (D_0048AFB4) is set and args[2] is not
   0, or is clear and args[2] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script
   reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_condition_strided_plus4(u32 *args) {
    s32 n = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    s32 bits;

    gScript.ifDepth[(u8)gScript.cur]++;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the flags are read into
       a local first, for the and's operand order. */
    if (v != 0) {
        bits = D_0048AFB4[n].bits;
        if ((bits & (1 << bit)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        bits = D_0048AFB4[n].bits;
        if (bits & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xC0: switches on room object args[0] (a thing you can push or stand on) and rebuilds the room's
   collision. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_EnableGrid(s8 *args) {
    Grid_EnableById(args[0]);
    return 0;
}

/* Room script op 0xC1: switches off room object args[0]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_DisableGrid(s8 *args) {
    Grid_Disable(args[0]);
    return 0;
}

/* Room script op 0xC6: clears flag 0x10 of the room object with id args[0] (0 to 31). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_clear_resource_flag10(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}

/* Room script op 0xC7: sets flag 0x20 of the room object with id args[0] (0 to 31). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_resource_flag20(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

/* Room script op 0xF0: clears bit args[0] of the upper render mask, which picks the room parts drawn. Returns 0 (the
   script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_word_adapter_5dcb60(u32 *args) {
    Render_ClearUpperMaskBit(args[0]);
    return 0;
}

/* Room script op 0xF1: sets bit args[0] of the upper render mask. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_word_adapter_5dcb90(u32 *args) {
    Render_SetUpperMaskBit(args[0]);
    return 0;
}

/* Room script op 0xF7: stores args[0] in the halfword at 0x470928. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* Room script op 0x103: sets player args[0]'s form byte (0x54D) to args[1]. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_store_actor_byte54d(u32 *args) {
    u8 v = args[1];

    gPlayers[args[0]].form = v;
    return 0;
}

/* Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2],
   args[3] (game units), and the way they face, args[4] (0x1000 is a full turn). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_actor_target_transform(u32 *args) {
    s32 id;
    DrawObjFull *o;

    id = args[0];
    if (id == 4) {
        id = gGamePlayerNo[0];
    }
    o = &gPlayers[id];
    o->standPos[0] = (f32)args[1];
    o->standPos[1] = (f32)args[2];
    o->standPos[2] = (f32)args[3];
    o->standHeading = (s16)args[4];
    return 0;
}

/* Room script op 0x108: gives our character flag 0x400, stops the map and the status screen opening (bits 1 and 2 of
   D_0048C019) and closes the status screen. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_selected_actor_flag400(u32 *args) {
    gPlayers[gGamePlayerNo[0]].flags |= 0x400;
    D_0048C019[0] |= 3;
    ItemMenu_CloseStatus();
    return 0;
}

/* Room script op 0x10B: gives player args[0] (4 is ours) flag 0x80000. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_bounded_actor_flag80000(u32 *args) {
    u32 n = args[0];

    if (n == 4) {
        n = gGamePlayerNo[0];
    }
    if (n < 4) {
        gPlayers[n].flags |= 0x80000;
    }
    return 0;
}

/* Room script op 0x159, an if: with args[0] 0 it fails when our character has status bit 0x80 (in no state to act); any
   other args[0] always passes. When the test fails it skips to the matching else or endif and returns 2 (the script
   reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_condition_selected_actor(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v == 0) {
        if (gPlayers[gGamePlayerNo[0]].status & 0x80) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x160: sets up the enemies of type 0x33 that belong to owner args[0] and are not set up yet: health
   args[2], radius args[3] (game units), mode args[4], value args[1]. Both the enemy set records and the enemies already
   out get it; those out also get the radius on their first hit sphere and start action 1. Nothing happens for an owner
   or health of 0 or less. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ArmType33Enemies(u32 *args) {
    u16 id;
    u32 value;
    u16 hp;
    f32 radius;
    u32 mode;
    Thing *t;
    u16 i;
    EnemySet *r;

    value = args[1];
    hp = args[2];
    radius = args[3];
    id = args[0];
    mode = args[4];
    if (id <= 0 || hp <= 0) {
        return 0;
    }

    r = gEnemySets;
    for (i = 0; i < 256; i++, r++) {
        if (r->hiddenStep == id && r->type == 0x33 && r->params[0] == 0) {
            r->hp = hp;
            r->params[0] = radius;
            r->params[1] = mode;
            r->params[2] = value;
        }
    }
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] == 0) {
            t->hp = (s16)hp;
            t->params[0] = radius;
            t->params[1] = mode;
            t->params[2] = value;
            ((f32 *)t->hitShape)[3] = radius; /* first hit sphere */
            t->act[0] = 1;
        }
    }
    return 0;
}

/* Room script op 0x162: switches the set-up type 0x33 enemies of owner args[0] on (args[1] bit 0 set) or off, in the
   enemy set records and on those already out. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_armed_type33_toggle(u8 *args) {
    u8 id;
    Thing *t;
    s32 i;
    u8 on;
    EnemySet *r;

    id = args[0];
    on = args[4] & 1;
    r = gEnemySets;
    for (i = 0; i < 256; i++, r++) {
        if (r->hiddenStep == id && r->type == 0x33 && r->params[0] != 0) {
            if (on != 0) {
                r->params[3] = 1;
            } else {
                r->params[3] = 0;
            }
        }
    }
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] != 0) {
            if (on != 0) {
                t->params[3] = 1;
            } else {
                t->params[3] = 0;
            }
        }
    }
    return 0;
}

/* Room script op 0x171: the other glint switch of item place args[0] (ItemPlace_SetNoGlint, with args[1]). Returns 0
   (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_resource_signed_byte_adapter(s16 *args) {
    ItemPlace_SetNoGlint(args[0], FIELD(args, s8, 4));
    return 0;
}

/* Room script op 0x192: does nothing. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_secondary_noop_192(void) {
    return 0;
}

/* Room script op 0x193: drops what our game owns in the registry (invalidate_local_registry_ownership). Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_InvalidateRegistryOwnership(u32 *args) {
    invalidate_local_registry_ownership();
    return 0;
}

/* Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it
   afresh standing still, and sets it walking the way from there when one is known; then it enters or leaves the room. A
   partner moved to a room other than ours is hidden. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_warp_partner_to_room(s32 *args) {
    DrawObjFull *o;
    s32 room;
    s32 place;
    s32 move;

    room = args[1];
    place = args[2];
    o = &gPlayers[args[0]];
    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->room = room;
    o->waitPlace = place;
    copy_single_room_node_xyz(o->pos, room, place);
    Partner_SetGoal(o, 0);
    Partner_SetAction(o, 0);
    /* Not in our room: hide it, with no fade. */
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0; /* not drawn */
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    /* Find the way on from this entry point and start along it. */
    move = func_00829690(room, place);
    if (move != -1) {
        o->moveWay = move;
        o->goalPlace = place;
        o->goalRoom = room;
        if (func_00829830(o, 1) == -1) {
            return 0;
        }
    }
    Partner_EnterOrLeaveRoom(o, 1);
    return 0;
}

/* Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] and heading args[2] (0x1000 is a
   full turn), starting it afresh. A partner in another room is hidden, and, when it is not player 0, reaction 0x25
   starts at once. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_partner_action(s32 *args) {
    DrawObjFull *o;
    s32 who = args[0];
    s32 reaction = args[1];
    s16 heading = *(s16 *)&args[2];

    o = &gPlayers[who];

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->reactionPending = 1;
    o->reaction = reaction;
    o->rot[1] = heading;
    /* Not in our room: hide it, with no fade. */
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0; /* not drawn */
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    if (who != 0) {
        if (gOptionsRoom[0] != o->room) {
            switch (reaction) {
            case 0x25:
                Char_StartReaction(o);
                break;
            }
        }
    }
    Partner_SetGoal(o, 0);
    Partner_SetAction(o, 0);
    return 0;
}

/* Picks the actor's target and, when found, runs Thanatos_PickActionFromTable on it; otherwise sets the stop bit and
   runs the handler for the actor's substate. Runs every frame while the enemy is in that action; it looks 0xFA (250)
   game units out.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D1150(Thing *t) {
    if (Enemy_PickTarget(t, 0xFA) != 0) {
        Thanatos_PickActionFromTable(t);
        return;
    }
    t->parts[33] |= 1;
    D_00709240[t->act[1]](t);
}

/* Copies the target's position into the actor's route and runs the handler for its substate; without a target runs
   Enemy_RecoverFromHit instead. Runs every frame while the enemy chases.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D20F0(Thing *t) {
    if ((D_0023C028 = t->target) == NULL) {
        Enemy_RecoverFromHit();
        return;
    }
    t->goalPosVec = *(Vec3 *)D_0023C028->pos;
    D_0023B3A0[t->act[1]](t);
}

/* Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and arms
   its wait. The wait is one of four from D_0023B3D0, divided by the frame step.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D3A80(Thing *t) {
    s32 i;

    if (func_006D4380(t) == 0) {
        Actor_FindPlayerBehind(t);
        D_0023C02C = random_number(1) & 0xF;
        for (D_0023C034 = 0; (i = D_0023C034) < 4; D_0023C034++) {
            t->act[i] = D_007092B0[D_0023C02C][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}
