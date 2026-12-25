/* FILE 2 ONLY | game > scripts > scripts_16_f2.c */
/* File 2's room script ops (instructions of the small program each room carries to run its events): item zones,
   sending players on to start points, turning a room model, moving a room object and a counter test; plus the three
   tasks that lift pieces of a room. Each op gets the numbers after its code (args[0], args[1] ...) and answers 0 to
   go on, or 2 when an if failed and it jumped.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "game_scripts_types.h"
#include "game_types.h"
#include "game_setup.h"
#include "game_talk_speech_decls.h"


typedef struct {
    u8 pad0[3];
    s8 live;
    u16 key;
    u8 pad6[0x36];
} ResRecord;

extern s16 gFreeZoneCount;
extern ResNode *gZoneList;
extern ResRecord gRoomItems[];

/* A character's start position: whole-unit coordinates and heading. */
typedef struct {
    s32 x;              /* 0x00 */
    s32 z;              /* 0x04 */
    s16 yaw;            /* 0x08 */
    u8 padA[0x14 - 0xA];
    s32 y;              /* 0x14 */
    u8 pad18[0x20 - 0x18];
} SpawnPoint;

extern u8 D_0048BF50[];
extern u8 D_4900F0[][3];    /* per player: 0 until it is placed, the room it goes to (op 0x69's second number,
                               args[1]), its start point */
extern SpawnPoint D_48EC70[];
void restore_actor_saved_transform(Actor *t);


extern u8 D_00470090[];

u8 resolve_resource_byte_id_table32(u8 model);

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 slot;
    u8 pad4[0x16 - 4];
    u8 x;
    u8 y;
    u8 pad18[0x40 - 0x18];
} GridObjectSlot;

extern GridObjectSlot gRoomObjects[];
extern s16 D_0039721C[];
extern s16 D_0039721E[];

void Grid_UpdatePositionRecord(u8 slot);

extern u32 gScriptCounters[];

/* Answers 1 when a equals b. The counter test below (script_op_if_counter_unsigned_compare) uses it.
   match: (kept this way to rebuild the original exactly) passing both numbers through this small step makes the
   compiler compare them in the original's order.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 Equal(u32 a, u32 b) {
    return a == b;
}

/* An enemy as the hit-reaction code sees it. */

extern void (*gHitEffects[])(HitEnemy *t, u8 a);
extern u8 gOptionsHalfRate[];

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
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
    f32 pose[16];           /* 0x30: the slot's place when it started (a 4x4 grid of numbers that places a model);
                               the lift tasks raise its height, pose[13] */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};
void bind_model_slot_to_pose(s32 slot, void *pose);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];

/* Answers height plus rise. The three lift tasks below use it for the model's new height.
   match: (kept this way to rebuild the original exactly) adding through this small step keeps the model's height as
   the first of the two numbers, as the original adds them.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern MoveKey *D_0024A3A4;         /* the fixed lift keys */

extern MoveKey *D_0024A3AC;         /* the fixed lift keys */

extern MoveKey *D_0024A3B8;         /* the fixed lift keys */

/* Room script op 0x3E (62): finds the pick-up zone (zone kind 0x80, the area round an item lying in the room) of the
   item with key number args[0] and sets its mode to 1, with three more numbers (args[1] to args[3]). What mode 1
   and the numbers change when you pick the item up is not known yet. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0066D4F0(u16 *args) {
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

/* Room script op 0x3F (63): as op 0x3E, but sets the item's pick-up zone to mode 2 (what mode 2 changes is not known
   yet). Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0066D590(u16 *args) {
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

/* Room script op 0x69 (105): sends player args[0] (4 is ours) on. args[1] picks how, by two special codes: 240
   (0xF0) sets their stand point and heading from start point args[2] of the room's list of start points (whole game
   units), then puts them back where they were saved (their saved place and turn); 241 (0xF1) only puts them back
   where they were saved; any other args[1] is the room they go to next, with start point args[2]. When that player
   is us it raises the "we move" mark (a game byte the job steps test). Returns 0 (the script goes on). You see the
   player moved to the spot, or taken to the next room.
   Name: worked out from what it does. The name says "book", but nothing here is a book.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_BookStartPoint(u8 *args) {
    u8 who;
    u8 a;
    u8 b;
    DrawObjFull *t;

    who = args[0];
    a = args[4];
    b = args[8];

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = &gPlayers[who];
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_48EC70[b].x;
        t->standPos[1] = D_48EC70[b].y;
        t->standPos[2] = D_48EC70[b].z;
        t->standHeading = D_48EC70[b].yaw;
    /* 0xF0 runs on into 0xF1 (no break): both put the player back as saved. */
    case 0xF1:
        restore_actor_saved_transform(&t->actor);
        break;
    default:
        D_4900F0[who][0] = 0;
        D_4900F0[who][1] = a;
        D_4900F0[who][2] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Room script op 0x6C (108): as op 0x69 (Scr_BookStartPoint above), but first it gives the player reaction args[3]
   (a reaction is a short action the character plays, by its number). Returns 0 (the script goes on).
   Name: worked out from what it does. The name says "book": it sends a player to a start point.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_BookStartPointAndReact(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    DrawObjFull *t;

    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = &gPlayers[who];
    t->reactionPending = 1;
    t->reaction = mode;
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_48EC70[b].x;
        t->standPos[1] = D_48EC70[b].y;
        t->standPos[2] = D_48EC70[b].z;
        t->standHeading = D_48EC70[b].yaw;
    /* 0xF0 runs on into 0xF1 (no break). */
    case 0xF1:
        restore_actor_saved_transform(&t->actor);
        break;
    default:
        D_4900F0[who][0] = 0;
        D_4900F0[who][1] = a;
        D_4900F0[who][2] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Room script op 0xB4 (180): turns room model args[0] (a piece of the room, such as a shelf or a gate) by entry
   args[1] of a fixed table (three angles per entry, one for each line of turning) and moves it by the entry's
   distances (game units). The distances are measured along the model's own directions: "forward" is the way the
   model faces, not the room's. Returns 0 (the script goes on). You see that piece of the room jump to its new place.
   Name: worked out from what it does (the "matrix" in the name is the 4x4 grid of numbers that places a model).
   Games: File 2 only.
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

/* Room script op 0xC4 (196): moves room object args[0] (0 to 15; a thing you can push or stand on) to square args[1],
   args[2] of the room's floor grid (the room's floor cut into squares; their size is set by each room) and updates
   its place on the grid. A square outside the room's grid is ignored. Returns 0 (the script goes on). You see the
   object at its new place.
   Name: worked out from what it does.
   Games: File 2 only.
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
    if (id < 0 || id >= 0x10) {
        return 0;
    }
    if (x < 0 || x >= D_0039721C[0]) {
        return 0;
    }
    if (y < 0 || y >= D_0039721E[0]) {
        return 0;
    }
    obj = gRoomObjects;
    for (i = 0; i < 16; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            Grid_UpdatePositionRecord(obj->slot);
            break;
        }
    }
    return 0;
}

/* Room script op 0x113, an if: compares script counter args[0] (0 to 7; a number the room's script keeps, such as
   the players' total points from op 0x116) with args[1]. args[2] is the test: 0 equal, 1
   not equal, 2 at least, 3 at most, 4 more than, 5 less than. A counter past 7 does nothing (returns 0). When the test
   fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it
   returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 has 4 counters (0 to 3).
   Games: File 2 only.
   Versions: Japanese. */
s32 script_op_if_counter_unsigned_compare(u32 *args) {
    u32 value = args[1];
    u32 mode = args[2];
    u32 counter = args[0];

    if (counter > 7) {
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

/* match: (kept this way to rebuild the original exactly) the compiler setting below makes the code read the
   model's place again on every pass of its loop, as the original does. */
#pragma push
#pragma opt_loop_invariants off
/* A room model task (started by a File 2 room job, Job_RaiseModelWithCamera): ties the room model to the task's own
   copy of its place, so the task moves it; plays sound 1, and lifts the model by the heights of a fixed list of keys
   (game units, against curve frames that count 60 a second, so two curve frames go by each game frame in normal play).
   When the keys end it saves the new place as the model's resting place and ends. Runs every frame while it moves; you
   see a piece of the room rise.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StepModelRiseA(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 1);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3A4[t->key];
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

/* match: (kept this way to rebuild the original exactly) the compiler setting below makes the code read the
   model's place again on every pass of its loop, as the original does. */
#pragma push
#pragma opt_loop_invariants off
/* As Task_StepModelRiseA, with sound 4 and its own list of keys; started by a File 2 room job (Job_SwapRoomModels).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StepModelRiseB(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 4);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3AC[t->key];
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

/* match: (kept this way to rebuild the original exactly) the compiler setting below makes the code read the
   model's place again on every pass of its loop, as the original does. */
#pragma push
#pragma opt_loop_invariants off
/* As Task_StepModelRiseA, with sound 1 and its own list of keys; started by a File 2 room job
   (Job_RaiseModelAsEventRuns).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StepModelRiseC(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 1);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3B8[t->key];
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
