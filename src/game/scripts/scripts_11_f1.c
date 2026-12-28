/* FILE 1 ONLY | game > scripts > scripts_11_f1.c */
/* File 1's room script ops (instructions of the small program each room carries to run its events): sending players
   on, model tasks, extended flags, showing and hiding room parts, turning a room model, moving a room object, a
   counter test and special enemies; plus enemy steps placed here. Each op gets the numbers after its code (args[0],
   args[1] ...) and answers 0 to go on, or 2 when an if failed and it jumped.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"
#include "partner_ai.h"
#include "game_rooms_objects_decls.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "game_scripts_types.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "room_variant_step.h"
#include "game_enemies_type_58_decls.h"
#include "game_enemies_thanatos_decls.h"

extern u32 gScriptCounters[];

/* Answers 1 when a equals b. The counter test below (script_op_if_counter_unsigned_compare) uses it.
   match: (kept this way to rebuild the original exactly) passing both numbers through this small step makes the
   compiler compare them in the original's order.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 Equal(u32 a, u32 b) {
    return a == b;
}

typedef struct {
    s32 v;
    u8 pad[0x1C];
} Row20W;
typedef struct {
    s16 v;
    u8 pad[0x1E];
} Row20H;
extern u8 D_0048BF50[];
extern u8 D_0048AE92[];
extern Row20W D_00489C10[];
extern Row20W D_00489C14[];
extern Row20H D_00489C18[];
extern Row20W D_00489C24[];
void restore_actor_saved_transform(Actor *t);

void bind_model_slot_to_pose(u8 k, void *m);
void SlotTask_TurnSlotMatrix(void);

s32 Room_ModelOfTableEntry(u8 id);


extern u8 D_00470090[];

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 slot;
    u8 pad4[0x18 - 4];
    u8 x;
    u8 y;
    u8 pad1A[0x3C - 0x1A];
} GridObjectSlot;

extern GridObjectSlot gRoomObjects[];
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];



extern u8 gFrameStep;
typedef struct {
    u8 pad0[ENM(0xD6D)];
    u8 mode;
    s8 timer;
} CamView;

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

typedef struct {
    u8 pad0[0xC];
    s16 wait; /* 0x0C */
    u8 padE[0x11C - 0xE];
    DrawObjFull *held; /* 0x11C */
} HitView;

extern DrawObjFull *D_0023C024;
extern s16 D_00709540[16];
void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);

extern s8 D_0023C030;

void Enemy_RecoverFromHit(Thing *t);
s32 Thanatos_ScriptedTryRetarget(Thing *t);

/* Room script op 0x69 (105): sends player args[0] (4 is ours) on. args[1] picks how, by two special codes: 240
   (0xF0) sets their stand point and heading from start point args[2] (the room's spots where players appear), then
   puts them back where they were saved (their saved place and turn); 241 (0xF1) only puts them back where they were
   saved; any other args[1] is the room they go to next, with start point args[2]. When that player is us it raises
   the "we move" mark (a game byte the job steps test). Returns 0 (the script goes on). You see the player moved to
   the spot, or taken to the next room.
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it sends a player to a
   start point.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_queue_actor_control(u8 *args) {
    u8 who;
    u8 a;
    u8 b;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = (Thing *)&gPlayers[who];
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_00489C10[b].v;
        t->standPos[1] = D_00489C24[b].v;
        t->standPos[2] = D_00489C14[b].v;
        t->standHeading = D_00489C18[b].v;
    /* 0xF0 runs on into 0xF1 (no break): both put the player back as saved. */
    case 0xF1:
        restore_actor_saved_transform(&t->actor);
        break;
    default:
        gWorldState.players[who].placed = 0;
        gWorldState.players[who].room = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Room script op 0x6C (108): as op 0x69 above, but first it gives the player reaction args[3] (a reaction is a short
   action the character plays, by its number). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list). The "mode" in the name is that reaction.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_queue_actor_control_with_mode(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = (Thing *)&gPlayers[who];
    t->reactionPending = 1;
    t->reaction = mode;
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_00489C10[b].v;
        t->standPos[1] = D_00489C24[b].v;
        t->standPos[2] = D_00489C14[b].v;
        t->standHeading = D_00489C18[b].v;
    /* 0xF0 runs on into 0xF1 (no break). */
    case 0xF1:
        restore_actor_saved_transform(&t->actor);
        break;
    default:
        gWorldState.players[who].placed = 0;
        gWorldState.players[who].room = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Room script op 0x92: starts a task (a small job the game runs each frame) that turns one of the room's models:
   args[0] picks the model from the room script's list of 32 models, and args[1] is a number the task keeps (what it
   picks is not known yet). Returns 0 (the script goes on). You see that piece of the room turn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_create_actor_callback_task(s32 *args) {
    u8 *e;

    if ((e = create_callback_task(
             0, SlotTask_TurnSlotMatrix)) != NULL) {
        e[6] = resolve_resource_byte_id_table32(*(u8 *)args);
        bind_model_slot_to_pose(e[6], e + 0x30);
        e[4] = args[1];
    }
    return 0;
}

/* Room script op 0xA4: switches on room args[0]'s mark in a list of one mark per room (the "extended flags"). File 1's
   effect that sits on a character's joint shows only in rooms with this mark (Effect_UpdateOnCharacterJoint); what
   else reads the list is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    gExtendedFlags[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

/* Room script op 0xB0: shows the room part (a piece of the room's scenery) that the room script's list of 32 models
   gives for args[0]: it switches off that part's "hidden" mark (0x80). Returns 0 (the script goes on). You see the
   piece appear.
   Name: worked out from what it does (first given by a fan's label list). The name does not say "show"
   (Scr_HideRoomPart, op 0xB1, is its opposite).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_clear_actor_mapping_flag80(u32 *args) {
    u8 k = resolve_resource_byte_id_table32(args[0]);

    gRoomModelFlags[k] &= 0x7F;
    return 0;
}

/* Room script op 0xB2: shows the room part that a second list gives for args[0]: the room data's list of 16 models
   (Room_ModelOfTableEntry), not the room script's list of 32 that op 0xB0 uses. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list). The name does not say "show".
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_clear_alternate_actor_mapping(u32 *args) {
    u8 k = Room_ModelOfTableEntry(args[0]);

    gRoomModelFlags[k] &= 0x7F;
    return 0;
}

/* Room script op 0xB3: hides the room part that the room data's list of 16 models gives for args[0] (the opposite of
   op 0xB2). Returns 0 (the script goes on). You see the piece vanish.
   Name: worked out from what it does (first given by a fan's label list). The name does not say "hide".
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_alternate_actor_mapping(u32 *args) {
    u8 k = Room_ModelOfTableEntry(args[0]);

    gRoomModelFlags[k] |= 0x80;
    return 0;
}

/* Room script op 0xB4 (180): turns room model args[0] (a piece of the room, such as a shelf or a gate) by entry
   args[1] of a fixed table (three angles per entry, one for each line of turning) and moves it by the entry's
   distances (game units). The distances are measured along the model's own directions: "forward" is the way the
   model faces, not the room's. Returns 0 (the script goes on). You see that piece of the room jump to its new place.
   Name: worked out from what it does (first given by a fan's label list; the "matrix" in the name is the 4x4 grid of
   numbers that places a model).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_adjust_actor_matrix(u8 *args) {
    f32 shift[3] = {0.0f, 0.0f, 0.0f};
    f32 rot[16];
    MatrixAdjust *adjust;
    f32 *actorMat;
    s32 index;

    actorMat = (f32 *)(D_00470090 + (resolve_resource_byte_id_table32(args[0]) << 6) + 0xB20);
    index = *(s32 *)(args + 4);
    adjust = &D_006E3530[index];
    flmatInit(rot, D_006E3530, index);
    flvecApplyMat33(shift, adjust->off, actorMat);
    flmatRotXYZ33(rot, adjust->rot[0], adjust->rot[1], adjust->rot[2]);
    flmatMul33_2(rot, actorMat);
    flmatCopy33((Mat44 *)actorMat, (Mat44 *)rot);
    actorMat[12] += shift[0];
    actorMat[13] += shift[1];
    actorMat[14] += shift[2];
    return 0;
}

/* Room script op 0xC4 (196): moves room object args[0] (0 to 31; a thing you can push or stand on) to square
   args[1], args[2] of the room's floor grid (the room's floor cut into squares; their size is set by each room) and
   updates its place on the grid. A square outside the room's grid is ignored. Returns 0 (the script goes on). You
   see the object at its new place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_grid_object_pos(u32 *args) {
    s16 i;
    u8 x;
    GridObjectSlot *obj;
    u8 id;
    u8 y;

    x = args[1];
    y = args[2];
    id = args[0];
    if (id < 0 || id >= 0x20) {
        return 0;
    }
    if (x < 0 || x >= D_00395EAC[0]) {
        return 0;
    }
    if (y < 0 || y >= D_00395EAE[0]) {
        return 0;
    }
    obj = gRoomObjects;
    for (i = 0; i < 32; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            Grid_UpdatePositionRecord(obj->slot);
            break;
        }
    }
    return 0;
}

/* Room script op 0x113, an if: compares script counter args[0] (0 to 3; a number the room's script keeps for itself,
   such as how many times something happened) with args[1]. args[2] is the test: 0 equal, 1
   not equal, 2 at least, 3 at most, 4 more than, 5 less than. A counter past 3 does nothing (returns 0). When the test
   fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it
   returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_if_counter_unsigned_compare(u32 *args) {
    u32 value = args[1];
    u32 mode = args[2];
    u32 counter = args[0];

    if (counter > 3) {
        return 0;
    }
    gScriptIfDepth[D_0048BF51[0]]++;
    switch (mode) {
    case 0:
        if (!Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (gScriptCounters[counter] < value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (value < gScriptCounters[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (gScriptCounters[counter] <= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (gScriptCounters[counter] >= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

/* Room script op 0x161: switches off the enemies of type 51 (0x33; which enemy that is is not known yet) that
   belong to owner args[0] (a number the enemy and its set both carry, naming the group they belong to) and are
   switched on (their first setting is not 0): they get no health left and the setting goes back to 0, both in the
   enemy set records and for those in play (who also stop what they do). Nothing happens for an owner of 0. Returns
   0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_disarm_type33_records(u8 *args) {
    u8 id;
    s32 i;
    EnemySet *s;
    Thing *t;

    id = args[0];
    if (id <= 0) {
        return 0;
    }
    for (i = 0, s = gEnemySets; i < 256; i++, s++) {
        if (s->owner == id && s->type == 0x33 && s->params[0] != 0) {
            s->hp = 0; /* no health left */
            s->params[0] = 0;
        }
    }
    for (i = 0, t = gEnemyPool; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] != 0) {
            t->hp = 0; /* no health left */
            t->params[0] = 0;
            t->act[0] = 0;
        }
    }
    return 0;
}

/* Room script op 0x163: switches on every enemy of type 53 (0x35; which enemy that is is not known yet) that belongs
   to owner args[0] (the group number the enemy and its set carry) and is not switched on yet: it gets health args[2],
   its first setting becomes 1 ("on"), and its second and third settings get args[3] and args[1] (what those two
   change is not known yet). This is done in its enemy set record and, when it is in play, in the enemy itself.
   Nothing happens for an owner or health of 0 or less. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
        for (i = 0, t = gEnemyPool; i < 50; i++, t++) {
            if (t->active != 0 && t->unkC2B == id && t->kind == 0x35 && t->params[0] == 0) {
                t->hp = hp;
                t->params[0] = 1;
                t->params[1] = a;
                t->params[2] = b;
            }
        }
    }
    return 0;
}

/* Room script op 0x1AD (429, found only in the per-player table used in single play): for player args[0] (0 to 2)
   when in the game, sets one of the player's marks to 1 and status mark 0x400000 (a status is a set of on/off marks
   the game keeps for each player). What the two marks do is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_SetPlayerStatusBit(u32 *args) {
    u32 n = args[0];
    DrawObjFull *o;

    if (n >= 3) {
        return 0;
    }
    o = &gPlayers[n];
    if (o->active == 0) {
        return 0;
    }
    o->unk31[1] = 1;
    o->status |= 0x400000;
    return 0;
}

/* A step of the room script's Thanatos: plays motion 10 (0xA, the turn-round animation); when it ends it waits 2
   sixtieths of a second (one frame in normal play), then turns him half a turn (0x8000; 0x10000 is a full turn) and
   puts him in action 5 (waiting). On a fresh start (step 255, 0xFF) it also sends the other players' games
   message 0x3C, so they show the same. Runs every frame while he turns round: you see him turn about.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D0C00(Thing *t) {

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

/* A step of the room script's Thanatos: plays the motion his action names (act[1], blended over 20 motion frames),
   then waits for his second timer (frames, counting down by 1 each frame at 30 a second) to run out. If the motion
   has ended by then, he recovers (Enemy_RecoverFromHit); if not, he plays it to its end and then looks for a new
   target (Thanatos_ScriptedTryRetarget), recovering only when he finds none. A fresh start (255) also tells the
   other players (message 0x3D). Runs every frame while he is in this action.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D11C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023C030 = Actor_AdvanceMotionTracks(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023C030 != 0) {
                Enemy_RecoverFromHit(t);
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0 && Thanatos_ScriptedTryRetarget(t) == 0) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* The number the room script's Thanatos's walk gives this frame: 0 when he is within 300 game units
   of his target; else 1 when his walk motion (motion 200, 0xC8) is not playing; else, on frames 26, 48, 62, 108 and
   140 of that motion, the numbers 42, 24, 26, 40 and 24 (0 on other frames). What each number makes happen is not
   known yet. It reads the frame cut to a whole number from 0 to 255 (func_006C21E0, its twin, reads it another way).
   His patrol and chase walk steps call it each frame.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_006D2B30(Thing *t) {
    if (t->targetDist <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].motion == 0xC8) {
        switch ((u8)(u32)t->layers[0].frame) {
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

/* In an online session (session sub-mode 1 or 2), sends the other players the room script Thanatos's latest change
   (his message number, tellOthers), so their games show the same. Thanatos_UpdateScripted calls it each frame.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D34D0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* A step of the room script's Thanatos when he is struck and held: nothing can hit him and players' aim skips him.
   He plays motion 22 (0x16, his reaction to the blow; if the motion playing was one particular motion and is at
   frame 40 or later, he is first turned half round), then motion 28 (0x1C). After that he waits 0x5A (90) sixtieths
   of a second, 1.5 seconds: 90 divided by gFrameStep, 45 frames at 30 a second in normal play. Then, when one
   number of his record is 0 (which number that is is not known yet), it sets event flag 0x99 (153; what that sets
   off in the story is not known yet); after that he keeps playing his motion. Starting at step 0 also counts the hit
   for the player who held him (Player_CountHit); a fresh start (255) tells the other players (message 0x46). Runs every
   frame while he is held in this hit.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D3510(Thing *t) {
    HitView *v = (HitView *)t;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->parts[33] |= 1;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    D_0023C024 = v->held;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(D_0023C024);
    /* Step 0 runs on into the fresh start (no break). */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        if (D_00709540[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] += -0x8000;
                flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            }
        }
        Enemy_StartMotionForSet(t, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            v->wait = 0x5A / gFrameStep;
            Enemy_StartMotionForSet(t, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--v->wait <= 0) {
            t->act[2]++; /* on to the next piece */
            if (t->unk4 == 0) {
                EvFlag_PutAsOurs(0x99, 1);
                return;
            }
        }
        break;
    default:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Called by Enemy_StartMotionForSet each time the room script's Thanatos starts a new motion. When the motion still
   playing is one particular motion (the first of a small fixed list) and is between its frames 240 and 770, it adds
   a quarter turn (0x4000; 0x10000 is a full turn) to his heading and clears the turn of his model's main joint (bone
   1: one joint of the model's skeleton). Every call in that window adds another quarter turn, not just the first.
   It is the body of turn_yaw_quarter_in_frame_window, for this kind of enemy. It is handed the same five values as
   Enemy_StartMotionForSet and reads only the first, the enemy.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D3800(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (D_0070950A[0] == (u16)t->layers[0].motion) {
        if (!(t->layers[0].frame < 240.0f) && t->layers[0].frame <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            return;
        }
    }
}
