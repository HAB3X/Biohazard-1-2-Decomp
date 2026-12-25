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

/* Room script op 0x3E: finds the pick-up spot (a zone of kind 0x80: the patch of floor where you can pick up an item)
   of the live item with key args[0], and sets the spot's mode to 1 with the three numbers args[1], args[2] and
   args[3]. The code that reads that mode and the numbers is not found yet, so what the player then sees is not known.
   Nothing happens in a room with no zones. Runs when a room's script reaches the op. Returns 0 (the script goes on).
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

/* Room script op 0x3F: the same as op 0x3E above, but it sets the item's pick-up spot to mode 2 (the code that reads
   the mode is not found yet, so how mode 2 differs on screen is not known). Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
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

/* Room script op 0x44: sets flag args[0] of the flag bank (FlagBank_Set). The flag bank is a list of 128 on/off
   marks the game keeps for the zones and story items that should happen only once; setting one stops that thing
   happening again. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_flag_value_adapter(u32 *args) {
    FlagBank_Set(args[0]);
    return 0;
}

/* Room script op 0x49, an if: passes when flag args[0] of the flag bank (the 128 once-only marks of op 0x44) is set
   and args[1] is not 0, or is clear and args[1] is 0. When the test fails it skips to the matching else or endif and
   returns 2 (the script reads on from there); when it passes it returns 0.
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

/* Room script op 0x4C: adds floor args[0] (0 to 15) to the map, as when you find a floor map (Map_ShowLevel). The map
   screen does not open; the floor shows the next time you look at the map. Returns 0 (the script goes on).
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

/* Room script op 0xA6: starts room effect set args[0] (Room_StartEffectSet): 0 makes the scrolling effects of
   scenario 1's room 23, 1 the following effects of room 20 (moving pictures the room draws, such as smoke; which
   picture each is has not been checked). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_call_scene_parameter_577ab0(u32 *args) {
    Room_StartEffectSet(args[0]);
    return 0;
}

/* Room script op 0xA7: makes every room effect marked to end (the value 0x20000 in its flags) go away
   (Effects_EndFlaggedEffects). args[0] is passed on but not used. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_call_scene_parameter_577b00(u32 *args) {
    Effects_EndFlaggedEffects(args[0]);
    return 0;
}

/* Room script op 0xB7, an if: each room keeps 16 marks for its switches (room args[0]'s entry in the room switch
   table, gRoomState's third column; Switch_GetStatus answers 1 for a switch marked here). It passes when mark
   args[1] is on and args[2] is not 0, or is off and args[2] is 0. When the test fails it skips to the matching else
   or endif and returns 2 (the script reads on from there); when it passes it returns 0.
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

/* Room script op 0xC0: puts room object args[0] (a box or other thing you can push or stand on) back in the room and
   rebuilds the room's walls, the shapes that stop you walking through things. Returns 0 (the script goes on).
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

/* Room script op 0xC6: unlocks the room object with id args[0] (0 to 31): it clears the value 0x10 in its flags,
   which stops any push (Grid_ClassifyPush), so you can push it again. Returns 0 (the script goes on).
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

/* Room script op 0xC7: adds the value 0x20 to the flags of the room object with id args[0] (0 to 31). With it set, a
   push on the object answers 3 and the player lets go (Grid_ClassifyPush), so it cannot be pushed. Returns 0 (the
   script goes on).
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

/* Room script op 0xF0: turns off room switch args[0] of the four kept in the room word D_003938E8 (switches 28 to 31
   of its 32; the jobs that slide pairs of doors use the same ones). The function name calls them the upper draw
   mask; what each one changes on screen has not been checked. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_word_adapter_5dcb60(u32 *args) {
    Render_ClearUpperMaskBit(args[0]);
    return 0;
}

/* Room script op 0xF1: turns on room switch args[0] of the same four as op 0xF0 above. Returns 0 (the script goes
   on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_word_adapter_5dcb90(u32 *args) {
    Render_SetUpperMaskBit(args[0]);
    return 0;
}

/* Room script op 0xF7: sets the lock states of the room's doors to args[0] (D_00470928: two bits per door, a state of
   0 to 3 each). Enemies read it when they reach a door, to see whether they can open it (Coll_DoorLockAhead). Returns
   0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* Room script op 0x103: sets which of its models player args[0] uses (its form) to args[1]. Returns 0 (the script
   goes on).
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

/* Room script op 0x108: closes the game's menus before a scene: adds the value 0x400 to our character's flags (what
   that does is not known yet), adds the values 1 and 2 to the menu lock byte (D_0048C019), so the map and the status
   screen cannot open, and closes the status screen. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_selected_actor_flag400(u32 *args) {
    gPlayers[gGamePlayerNo[0]].flags |= 0x400;
    D_0048C019[0] |= 3;
    ItemMenu_CloseStatus();
    return 0;
}

/* Room script op 0x10B: adds the value 0x80000 to the flags of player args[0] (4 is ours; a number above 3 after that
   is ignored). What the flag does to the player is not known yet. Returns 0 (the script goes on).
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

/* Room script op 0x159, an if: with args[0] 0 it fails when our character's status has the value 0x80 (in no state to
   act); any other args[0] always passes. When the test fails it skips to the matching else or endif and returns 2 (the
   script reads on from there); when it passes it returns 0.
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

/* Room script op 0x160: arms the enemies of type 0x33 (51; which enemy this is has not been identified yet, see
   docs/VALUES.md) that the room script gave id args[0] (the enemy's owner id) and that are not armed yet. Each gets
   health args[2], a reach of args[3] game units, and two settings stored for its own code: args[4] and args[1] (what
   they do is not known yet). Both the enemy set records (the room's list of enemies to place) and the enemies already
   out get them; those out also get the reach as the size of their first hit sphere (the ball shots are tested
   against) and start action 1. Nothing happens for an id or health of 0 or less. Returns 0 (the script goes on).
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

/* Room script op 0x162: switches the armed type 0x33 enemies (see op 0x160) with id args[0] on (args[1] odd) or off
   (even), in the enemy set records and on those already out. What on and off change on screen is not known yet.
   Returns 0 (the script goes on).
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

/* Room script op 0x171: stops (args[1] 1) or lets (args[1] 0) the item at place args[0] sparkle (ItemPlace_SetNoGlint;
   the sparkle shows an item you can pick up). Returns 0 (the script goes on).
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

/* Room script op 0x193: online, tells the other players' machines that we are leaving the game
   (invalidate_local_registry_ownership), as when a player ends their game. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Script_InvalidateRegistryOwnership(u32 *args) {
    invalidate_local_registry_ownership();
    return 0;
}

/* Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it
   afresh standing still, and sets it walking the way from there when one is known; then it enters or leaves the room.
   When the way on cannot be started it stops there and does not enter or leave. A partner moved to a room other than
   ours is hidden. Returns 0 (the script goes on).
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

/* Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] (a short scripted move it plays)
   and heading args[2] (0x1000 is a full turn), starting it afresh. A partner in another room is hidden, and, when it
   is not player 0, reaction 0x25 starts at once instead of waiting until you see it (which move 0x25 is has not been
   checked). Returns 0 (the script goes on).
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

/* Action 5 (waiting) of Thanatos while the room script runs it (entry 5 of its action table D_00709210): you see it
   stand and look about. Each frame it looks for a player within 250 game units (Enemy_PickTarget). When it finds one
   it goes after them (Thanatos_PickActionFromTable). Otherwise it sets a mark (the value 1 in its part byte 33; what
   the mark does is not known yet) and runs the step it is on (func_006D11C0 for steps 0 to 2).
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

/* Action 6 (chasing) of Thanatos while the room script runs it (entry 6 of its action table D_00709210): you see it
   follow a player. Each frame it makes the player it targets the place it heads for, and runs the step it is on (one
   of two). When it has lost its target it picks another action instead (Enemy_RecoverFromHit).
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

/* Picks the next action of Thanatos while the room script runs it. Online, when another player's machine runs it,
   it only waits (func_006D4380 in scripts_enemy_motion_change.c) and nothing more happens here. Otherwise it looks for
   a player behind it, rolls one of 16 rows of its next-action table (D_007092B0: action and steps), and sets how long
   to keep it: one of 120, 180, 180 or 300 sixtieths of a second (2 to 5 seconds) from D_0023B3D0, divided by gFrameStep
   into frames. Enemy_RecoverFromHit calls it when a hit reaction ends.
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
