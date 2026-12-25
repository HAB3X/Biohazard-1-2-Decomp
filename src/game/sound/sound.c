/* BOTH GAMES | game > sound > sound.c */
/* The enemies' sounds as their animations play, and some tasks that move parts of the room.

   Most functions here are "sound lists", one per kind of enemy. How to read the sound lists: each enemy's
   animation (motion) has a number; the list is a "switch" on that number, and under each "case" are the things
   that happen as that animation reaches set frames (a frame is one picture of the animation; 60 a second). The
   lines read:
        Enemy_PlaySoundAtFrame(frame, t, sound, range, speed)         at "frame", play sound number "sound" (with
                                                                      a range above 1, one of that many sounds
                                                                      from "sound" on, at random)
        Enemy_PlayVariedSoundAtFrame(frame, t, sound, vary, speed)    the same; vary 1 takes turns between "sound"
                                                                      and the next one
        Sound_PlayFootstep(frame, t, kind, speed)                     a footstep of that kind of step
        Enemy_SetAttackAtFrame(frame, t, mode, sound, speed)          mode 0: from here the enemy can hurt what it
                                                                      touches (and "sound" plays); mode 2: it stops
        Enemy_SpawnFloorEffectAtFrame(frame, t, ..., speed)           a mark or splash on the floor or water
        Enemy_StartDoorModelAtFrame(frame, t, speed)                  a door starts to move
   "speed" is how fast the animation plays, so a frame is not missed when it plays fast.

   The room tasks (RoomPart_..., ModelSlot_...) move one part of the room's model along a recorded path ("curve":
   a list of values, each with the frame it is reached at; between two, the value is worked out in proportion).

   How the games differ: File 2 has its own copies of the type 30, crow and giant spider lists (sound_f2.c).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy_splash.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"
#include "crow_actions.h"
#include "motionm.h"
#include "game_sound_decls.h"


#include "room_model_task.h"

typedef struct {
    u8 unk0[0xB20];
    Mat44 pose[1];
} SoundPoseTab;

#define RPART(k) (&((SoundPoseTab *)(r + (k) * 0x40))->pose[0])

#ifdef VERSION_F1
/* A child task of Task_MoveFourRoomParts: slides one part of the room's model (a door, a panel) forwards or back
   along a recorded path, waits, then slides it along a second path.

   What the player sees: a piece of the room moves out, pauses, and moves again.
   When the game runs it: once a frame while the task lives. At 30 frames a second it takes two steps of the path a
   frame, so the move takes the same time as at 60.
   In: t, the task: model, the room part; curve, its first path in the table of recorded slide paths (D_006DA5C0;
   the second path is curve + 2); wait, the pause in frames (it drops by 1 a frame, 30 a second); parent, the task
   that started it. Out: nothing.

   The steps, by the number in t->state:
        0     copy the part's resting place and turn (its "pose") and make the part follow this copy
        1, 3  move along the path one frame (two at 30 frames a second); at its end tell the parent and go on
        2     wait; then tell the parent and start the second path (state 3)
        4     let the part go back to its own pose and end the task
   The parent counts the three "tells" in one of its bytes (0x89 into the parent task), so it knows when the part has
   finished.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void RoomPart_SlideZWithAcks(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    f32 z;
    u8 *parent;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx); /* the part now follows this copy */
        break;
    case 1:
    case 3:
        /* one path step a frame, two at 30 frames a second */
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            k = D_006DA5C0[t->curve] + t->key;
            /* the path's value at this frame, in proportion between its two nearest points */
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            /* past the next point: move on to it */
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            /* a point whose frame is below 0 ends the path */
            if (k[1].t < 0) {
                t->state++;
                if ((parent = t->parent) != NULL) {
                    parent[0x89]++; /* tell the parent */
                }
            }
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            z = RPART(t->model)->m[3][2];
            t->mtx.m[3][2] = z + f; /* its place, moved forwards or back by the path's value */
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            if ((parent = t->parent) != NULL) {
                parent[0x89]++; /* tell the parent */
            }
            t->state++;
            t->frame = 0;
            t->key = 0;
            t->curve += 2;
        }
        break;
    case 4:
        Model_ClearSlotFlag(t->model); /* the part follows its own pose again */
        Task_Free(t); /* end this task */
        break;
    }
}

/* A child task that tilts one part of the room's model (turning it about the left-right line) along a recorded
   path whenever its parent picks a path.

   What the player sees: a piece of the room swings, and after the last swing a sound (0x18) plays.
   When the game runs it: once a frame while the task lives (two path steps a frame at 30 frames a second).
   Task_ShakeRoomPartByCounter starts it and picks its paths.
   In: t, the task: model, the room part; curve, set by the parent to 0, 1 or 2 to start that path of the table of
   recorded tilt paths (D_006DA6E0; 3: nothing to do). Out: nothing.

   The steps, by the number in t->state:
        0  copy the part's pose, make the part follow the copy, and wait for a path (curve 3)
        1  turn along the path. At its end: path 1 plays sound 0x18 and goes to step 2; any other path starts over at
           step 0. At each path's end it clears its busy mark (unkB), which the parent set when it picked the path:
           so the parent knows the swing is over and may start another.
        2  keep the turned pose as the part's own and end the task

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void RoomPart_TurnXOnSignal(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->curve = 3;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx); /* the part now follows this copy */
        break;
    case 1:
        /* one path step a frame, two at 30 frames a second */
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->curve >= 3) {
                continue;
            }
            k = D_006DA6E0[t->curve] + t->key;
            /* the path's value at this frame, in proportion between its two nearest points */
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            /* past the next point: move on to it */
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            /* a point whose frame is below 0 ends the path */
            if (k[1].t < 0) {
                if (t->curve == 1) {
                    t->state++;
                    request_bank2_sound_remapped(NULL, 0x18);
                } else {
                    t->state = 0;
                    t->curve = 3;
                }
                t->unkB = 0;
            }
            /* the turn by the path's value, applied to the part's resting pose; its place stays the same */
            Mtx_SetAngles(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model); /* the part follows its own pose again */
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t); /* end this task */
        break;
    }
}
#endif


/* Plays the giant caterpillar's sounds as its animations reach set frames (see "How to read the sound lists" at the
   top of this file). In motion 0x6E it plays sound 0 or 1 by whether the count of frames played so far is odd or
   even, and the varied sound 0 as well.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each giant caterpillar.
   In: t, the caterpillar; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        if (gGame.playFrames & 1) {
            Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0xC, t, 1, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    }
}

#pragma push
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original reads
   gOptions.halfRate again on every pass of the step loop instead of reading it once before the loop. */
#pragma opt_loop_invariants off
/* A child task that turns one part of the room's model about the up-down line along a recorded path each time its
   parent wakes it, then rests until woken again.

   What the player sees: a piece of the room (a wheel, a door) turns round and stops.
   When the game runs it: once a frame while the task lives (two path steps a frame at 30 frames a second).
   Job_FollowRoomCounterWithTwoTasks starts two of them and wakes them when a room counter changes.
   In: t, the task: model, the room part; curve, its path in the table of recorded turn paths (D_0023AAF0); go, 1
   while it should turn. Out: nothing.

   The steps, by the number in t->state:
        0  copy the part's pose and make the part follow the copy
        1  while go is 1, turn along the path; at its end go back to 0 and rest
        2  keep the turned pose as the part's own and end the task

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void ModelSlot_TurnYByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx); /* the part now follows this copy */
        break;
    case 1:
        /* one path step a frame, two at 30 frames a second */
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF0[t->curve][t->key];
            /* the path's value at this frame, in proportion between its two nearest points */
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            /* past the next point: move on to it */
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            /* a point whose frame is below 0 ends the path */
            if (k[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            /* the turn by the path's value, applied to the part's resting pose; its place stays the same */
            Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model); /* the part follows its own pose again */
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t); /* end this task */
        break;
    }
}

/* The same as ModelSlot_TurnYByCurve, but it tilts the part (about the left-right line) along a path of the table
   of recorded tilt paths (D_0023AAF8), and at the path's end it clears both numbers its parent sets to wake it: go,
   and a second one (unk12; what the parent uses it for is not known yet).
   What the player sees: a piece of the room tips over and stops.

   When the game runs it: once a frame while the task lives; Task_TurnRoomPartByCounter starts it.
   In: t, the task. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void ModelSlot_TurnXByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx); /* the part now follows this copy */
        break;
    case 1:
        /* one path step a frame, two at 30 frames a second */
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF8[t->curve][t->key];
            /* the path's value at this frame, in proportion between its two nearest points */
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            /* past the next point: move on to it */
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            /* a point whose frame is below 0 ends the path */
            if (k[1].t < 0) {
                t->go = 0;
                t->unk12 = 0;
                t->state = 0;
            }
            /* the turn by the path's value, applied to the part's resting pose; its place stays the same */
            Mtx_SetAngles(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model); /* the part follows its own pose again */
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t); /* end this task */
        break;
    }
}
#pragma pop

/* The same as ModelSlot_TurnYByCurve, with one fixed path: its turn values are in one table (D_0023AB00) and the
   frames they fall on in another (D_0023AB04). What the player sees: a piece of the room spins round, with a sound
   (ScriptJob_SpinModelWithSound starts it).

   When the game runs it: once a frame while the task lives; room script job 0x12 of room 1 starts it.
   In: t, the task. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void ModelSlot_TurnYByFixedCurve(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_pose(t->model, &t->mtx); /* the part now follows this copy */
        break;
    case 1:
        /* one path step a frame, two at 30 frames a second */
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            /* the path's value at this frame, in proportion between its two nearest points */
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            e = D_0023AB04 + t->key;
            f += k[0].v;
            t->frame++;
            /* past the next point: move on to it */
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            /* a point whose frame is below 0 ends the path */
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            /* the turn by the path's value, applied to the part's resting pose; its place stays the same */
            Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model); /* the part follows its own pose again */
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t); /* end this task */
        break;
    }
}

/* Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off
   on others (see "How to read the sound lists" at the top of this file). In action 7 (entering the room) two of its
   animations differ, and one opens a door at frame 0x28.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each alpha hunter.
   In: t, the hunter; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        Enemy_PlaySoundAtFrame(8, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x10, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0xA, 0, speed);
        Enemy_SetAttackAtFrame(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x86, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
        } else {
            Enemy_SetAttackAtFrame(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x12, 0, speed);
        Enemy_SetAttackAtFrame(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 0, speed);
        Enemy_SetAttackAtFrame(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 0, speed);
        Enemy_SetAttackAtFrame(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_SetAttackAtFrame(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            Enemy_StartDoorModelAtFrame(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(6, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of enemy type 30 (not identified yet; see docs/VALUES.md; its code is in
   src/game/enemies/type_30) as its animations reach set frames: for each of eleven motions (0x6E to 0x136), the
   sound and the frame to play it on (Enemy_PlaySoundAtFrame: frame, enemy, sound, how many to pick from).

   When the game runs it: every frame, from Enemy_RunMotionEvents for an enemy of type 30. In: t, the enemy; speed,
   its animation's speed. Out: nothing. File 2's copy is in sound_f2.c.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(6, t, 2, 2, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    }
}
#endif
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the crow's sounds as its fourteen animations reach set frames (see "How to read the
   sound lists" at the top of this file). File 2's copy is in sound_f2.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each crow.
   In: t, the crow; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}
#endif

/* Three numbers (a position) and four angles (a heading), so the typewriter's place can be copied in one go. */
typedef struct {
    f32 v[3];
} PropVec3Copy;

typedef struct {
    s16 a[4];
} PropRot4Copy;

/* The typewriter (the one you save the game at; enemy type 61): sets it up on its first frame and keeps it in the
   list of things that can be hit.

   What the player sees: the typewriter stands in the room. It makes a box-shaped zone (kind 0x86: the spot where you
   use it) 100 game units across, centred on it, that carries the typewriter's first parameter.
   When the game runs it: once a frame, as the typewriter's update (the last entry of the table of each enemy type's
   update functions).
   In: t, the typewriter. Out: nothing.

   Every frame first: walls do not stop it, it keeps its floor (moveFlags 0x13), nothing can hit it (noHitTimer
   NO_HIT_FOREVER), and the players' and partners' aim skip it. So no typewriter can ever be hit.
   The steps, by the number in t->act[0]:
        0  first frame: show it, no shadow drawn under it, turn its picture to its heading; def 1 gets a shadow shape,
           any other def none (the "cannot be hit" mark step 0 also sets for other defs lasts only this frame, and
           changes nothing, since nothing can hit it anyway); note where it stands; make the zone
        1  every later frame: nothing more (step 0 does not run on into it)

   Name: worked out from what it does.
   How the games differ: File 2 keeps its corner and shadow tables at other addresses, and stores the parameter and
   the typewriter itself in other places of the zone.

   Games: Both games.
   Versions: Japanese. */
void Typewriter_Update(Thing *t) {
    s32 corners[4][2];
#ifdef VERSION_F2
    QuadUnitCorners unit = D_0071E2E0;
#else
    QuadUnitCorners unit = D_006DC750;
#endif
    s32 i;
    Zone *z;

    t->moveFlags = 0x13; /* every frame: walls do not stop it, it keeps its floor, and the value 0x10 (not known yet) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x309; /* players' and partners' aim skip it (the values 1, 0x200), and the values 8 and 0x100
                               (not known yet) */
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->castsShadow = 0; /* no round shadow under it */
        /* turn its picture to its heading */
        flmatInit(t->mtx);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
        /* def 1: a shadow shape; any other def none, and a "cannot be hit" mark for this frame only (moveFlags is set
           to 0x13 again at the top of the next frame) */
        if (t->def == 1) {
            t->moveFlags &= ~4;
#ifdef VERSION_F2
            t->shadowDef = D_0071E2A0;
#else
            t->shadowDef = D_006DC710;
#endif
        } else {
            t->moveFlags |= 4; /* for this frame only: nothing can hit it */
            t->shadowDef = NULL;
        }
        /* note where it stands, as last frame's place too */
        *(PropVec3Copy *)t->prevPos = *(PropVec3Copy *)t->pos;
        *(PropRot4Copy *)t->prevRot = *(PropRot4Copy *)t->rot;
        /* The zone: four corners 50 game units out from it each way, from 50 below to 50 above it. */
        for (i = 0; i < 4; i++) {
            corners[i][0] = (s32)(t->pos[0] + 50.0f * unit.c[i][0]);
            corners[i][1] = (s32)(t->pos[2] + 50.0f * unit.c[i][1]);
        }
        z = Zone_CreateKind86(corners, (s32)(t->pos[1] - 50.0f), (s32)(t->pos[1] + 50.0f));
#ifdef VERSION_F2
        *(u8 *)&z->unk44 = t->params[0];
        z->u.def = (s32 *)t;
#else
        *(u8 *)&z->u.id = t->params[0];
#endif
        break;
    case 1:
        break;
    }
    Enemy_AddToHittableList(t); /* every frame: keep it in the list of things that can be hit */
}

/* Plays the leech man's sounds as its thirty-seven animations reach set frames, and its own sound 0x11 once a
   second (every 30 frames; see "How to read the sound lists" at the top of this file). Most of its lines are
   footsteps.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each leech man.
   In: t, the leech man; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_PlayMotionEvents(Thing *t, f32 speed) {
    /* its own sound, heard from where it is, every 30 frames */
    if (gFrameCounter % 30 == 0) {
        request_spatial_actor_sound_bank12(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x18, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0x13, 0, speed);
        Sound_PlayFootstep(0xC, t, 3, speed);
        Sound_PlayFootstep(0xCC, t, 3, speed);
        break;
    case 0x78:
        Enemy_PlaySoundAtFrame(0x70, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xFA, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x1AE, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x50, t, 3, speed);
        Sound_PlayFootstep(0x84, t, 3, speed);
        Sound_PlayFootstep(0xBE, t, 3, speed);
        Sound_PlayFootstep(0x106, t, 3, speed);
        Sound_PlayFootstep(0x15A, t, 3, speed);
        Sound_PlayFootstep(0x1B0, t, 3, speed);
        break;
    case 0x79:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x22, t, 1, speed);
        Sound_PlayFootstep(0x3E, t, 1, speed);
        Sound_PlayFootstep(0x54, t, 1, speed);
        Sound_PlayFootstep(0x76, t, 1, speed);
        Sound_PlayFootstep(0x92, t, 1, speed);
        Sound_PlayFootstep(0xB4, t, 1, speed);
        Sound_PlayFootstep(0xCE, t, 1, speed);
        Sound_PlayFootstep(0xEC, t, 1, speed);
        break;
    case 0x7A:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x20, t, 1, speed);
        Sound_PlayFootstep(0x4A, t, 1, speed);
        Sound_PlayFootstep(0x60, t, 1, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x50, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x7A, t, 0, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        break;
    case 0x7E:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x3C, t, 3, speed);
        break;
    case 0x7F:
        Enemy_PlaySoundAtFrame(0xC, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 0, speed);
        break;
    case 0x80:
        Enemy_PlaySoundAtFrame(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        Sound_PlayFootstep(8, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        break;
    case 0x83:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        Sound_PlayFootstep(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x20, t, 0xB, 0, speed);
        Sound_PlayFootstep(0x2C, t, 0, speed);
        Sound_PlayFootstep(0x4C, t, 0, speed);
        break;
    case 0xCA:
        Sound_PlayFootstep(0xC, t, 0, speed);
        Sound_PlayFootstep(0x14, t, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xE, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x1C, t, 0, speed);
        Sound_PlayFootstep(0x36, t, 0, speed);
        Sound_PlayFootstep(0x4A, t, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        Sound_PlayFootstep(0x16, t, 0, speed);
        Sound_PlayFootstep(0x2E, t, 0, speed);
        Sound_PlayFootstep(0x4E, t, 0, speed);
        break;
    case 0xCF:
        Sound_PlayFootstep(0x16, t, 0, speed);
        Sound_PlayFootstep(0x20, t, 0, speed);
        break;
    case 0xD0:
        Enemy_PlaySoundAtFrame(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        Enemy_PlaySoundAtFrame(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0x32, t, 6, 0, speed);
        Sound_PlayFootstep(0x40, t, 0, speed);
        Sound_PlayFootstep(0x5A, t, 0, speed);
        Sound_PlayFootstep(0x78, t, 0, speed);
        Sound_PlayFootstep(0xD0, t, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x7E, t, 3, speed);
        Sound_PlayFootstep(0x9C, t, 3, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x46, t, 0, speed);
        Sound_PlayFootstep(0x60, t, 0, speed);
        break;
    case 0x12E:
        Sound_PlayFootstep(0xC, t, 0, speed);
        Sound_PlayFootstep(0x20, t, 0, speed);
        Sound_PlayFootstep(0x46, t, 0, speed);
        Sound_PlayFootstep(0x74, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x24, t, 0, speed);
        Sound_PlayFootstep(0x3A, t, 0, speed);
        Sound_PlayFootstep(0x6C, t, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x1C, t, 0, speed);
        Sound_PlayFootstep(0x36, t, 0, speed);
        Sound_PlayFootstep(0x4E, t, 0, speed);
        Sound_PlayFootstep(0x80, t, 2, speed);
        Sound_PlayFootstep(0x86, t, 2, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x19, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 0, speed);
        Sound_PlayFootstep(0x2E, t, 0, speed);
        Sound_PlayFootstep(0x6A, t, 4, speed);
        Sound_PlayFootstep(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x22, t, 4, speed);
        Sound_PlayFootstep(0x50, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* The rat's animation events: in animation 0x66, one of three sounds at random as it starts and one of two at frame
   12. Enemy_RunMotionEvents runs it once a frame for each rat.
   In: t, the rat; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Rat_PlayMotionEvents(Thing *t, f32 speed) {
    u16 motion = t->layers[0].motion;

    switch (motion) {
    case 0x66:
        if (t->motion != motion) {
            t->motion = motion;
            Enemy_PlaySoundAtFrame(0, t, 2, 3, speed);
        }
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    }
}

/* Plays the giant bee's sounds as its animations reach set frames (see "How to read the sound
   lists" at the top of this file). In animation 0x134 it plays sound 6 while it has health and sound 7 once it has
   none.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each giant bee.
   In: t, the bee; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xA0:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x54, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x2C, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->hp > 0) {
            Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        }
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    }
}


/* Plays Neptune's (the giant shark's) sounds, marks on the floor or water, and switches its attack on and off as its
   animations reach set frames (see "How to read the sound lists" at the top of this file).

   When the game runs it: every frame, from Enemy_RunMotionEvents, for Neptune.
   In: t, Neptune; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Neptune_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_SetAttackAtFrame(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, t, 3, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, 0xB, 0, speed);
        Enemy_SetAttackAtFrame(0x60, t, 0, 0x55, speed);
        Enemy_SpawnFloorEffectAtFrame(0x6E, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x8C, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x1A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_SetAttackAtFrame(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0x28, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0x1E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x5A, t, 2, 0, 0xE, speed);
        Enemy_SetAttackAtFrame(0x58, t, 0, 0x6B, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(4, t, 6, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(4, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(6, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0x1A, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the giant spider's sounds as its animations reach set frames (see "How to read the sound lists" at the
   top of this file). File 2's copy is in sound_f2.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents, for each giant spider.
   In: t, the spider; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0x36, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(8, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    }
}
#endif
