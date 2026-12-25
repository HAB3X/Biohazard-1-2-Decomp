/* BOTH GAMES | game > not sorted yet > prompt_jobs_and_helpers.c */
/* Jobs that ask the player a yes/no question or offer a choice, then set flags or move the camera, mostly for File 1's
   The Hive and Below Freezing Point; the random set-up of a Below Freezing Point game; and a few helpers other code
   uses (which item place a reload uses, moving a thrown thing, the motion a hit character plays).

   Words used below. A job is a small program a room's script starts; it runs once every frame (30 a second) until it
   ends itself (Job_Clear). The script hands it a few numbers (args[0], args[1] ...): which message to show, which flag
   to set, which camera to use. So what each question says, and what each flag does in the story, depends on the room
   that starts it; the job only carries them out. A room script starts a job with its command 0xD0 (Scr_StartEvent),
   which picks the job by its place in the scenario's list of jobs (The Hive's list is D_006D52D0, Below Freezing
   Point's D_006D65A0), or with command 0xD1 (Scr_SetupEvent) from the list D_006D67A0. A flag is a yes/no mark the game
   keeps: event flags record what has happened in the story; player flags record things about one player. "Our player"
   is the player on this machine. While a question is on screen, our player stands still (reaction 5: held, not free to
   move); a busy player (one already in a scene or out of the game) ends most jobs at once.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_types.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_player_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "prompt_jobs_and_helpers_decls.h"
#include "enums/character.h"
#include "world_state.h"

s32 Item_FindComboByKind(ItemSlot *it, s32 id, s16 *out);
/* A step that does nothing: it hands back the number it is given. Actor_AddRotatedVelocity passes two numbers through
   it every frame only because the original program does its additions in an order that this extra step reproduces when
   the code is rebuilt; the game plays the same without it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) { return v; }

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

extern struct {
    u8 used;
    u8 unk1[0x197];
} gRoomCameraUse[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
void Prompt_StartChoice(Job *j, s8 side);
void Camera_ForceRoomCamera(u8 n, u16 v);
void TimedText_ShowMode0(u16 msg, s32 a);
s32 Job_WaitIfPlayerBusy(Job *j, u8 v, s32 mode);
s32 Player_IsBusyOrFlagged(void);
s8 Prompt_StepChoice(Job *j, s8 yes, s8 no);

/* Answers whether flag number n is set (non-zero) or not (0), in a list of flags kept 32 to a word. Only this file's
   File 1 jobs use it, so the File 2 build leaves it out.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Moves a thrown thing one frame along its own speeds (up, sideways and the way it faces), turned the way it faces, so
   it flies the way it was thrown. Runs every frame from the steps of things enemies throw (Pose_LaunchArc,
   tick_falling_pose_work, tick_upward_falling_pose_work).
   Name: worked out from what it does (first given by a fan's label list).
   match: (kept this way to rebuild the original exactly) the two numbers passed through Identity_F32 make the original
   order of the additions.
   Games: Both games.
   Versions: Japanese. */
void Actor_AddRotatedVelocity(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], &m);
    flvecApplyMat33(v, o->vel, (f32 *)&m);
    o->pos[0] = o->pos[0] + v[0];
    o->pos[1] += Identity_F32(v[1]);
    o->pos[2] += Identity_F32(v[2]);
}

/* Finds which of a character's item places goes with a room item it wants to use, so a reload knows which item to take.
   kind is the use: 1 loads a weapon from it, 0xC tops a weapon's ammunition up from it. Out: the item place (0 up) or
   0xFF when none fits. For a top-up, the room item must hold fewer rounds than the character's item at that place; when
   it holds as many or more, the answer is 0xFF. The reload step (Char_StepReload) and the weapon load check
   (Char_CanLoadWeapon) call it.
   @bug: for any kind other than 1 and 0xC the search's setting (mode) is never set, so it searches with whatever number
   was left there.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 Char_FindItemPlaceForUse(DrawObjFull *o, s32 slot, s32 kind) {
    s16 extra;
    s16 type;
    s16 i;
    s32 mode;

    type = Item_FindComboByKind(&gRoomItems[(u8)slot], kind, &extra);
    if (type == 0) {
        return 0xFF;
    }
    switch ((s16)kind) {
    case 1:
        mode = 0;
        break;
    case 0xC:
        mode = 1;
        break;
    }
    i = Char_FindItemPlaceByCount(o, mode, type);
    if (i == 0xFF) {
        return 0xFF;
    }
    if ((s16)kind == 0xC) {
        if (gRoomItems[(u8)slot].count >= gRoomItems[o->items[i]].count) {
            return 0xFF;
        }
    }
    return i;
}

/* A room model curve task (SceneCurve_StepSlotMatrix runs it). */
typedef struct {
    s8 active;
    u8 pad1[3];
    s8 state;
    u8 pad5;
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7[9];
    s16 frame;          /* 0x10 */
    u8 pad12[0x24 - 0x12];
    u8 *curve;          /* 0x24 */
    void *owner;        /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30 */
} ModelCurveTask;

extern u8 *gScreenWorkMem[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);
void SceneCurve_StepSlotMatrix(void *task);

/* Below Freezing Point (job 16 of its list): moves two room models each time a countdown of the room goes down, and
   sets a flag when a countdown reaches 0. The script names, for each of the two countdowns (D_473160[0] and [1]), an
   event flag (args[0], args[1]) and a room model (args[2], args[3]). Each time a countdown goes lower, its model plays
   its movement (a "curve": a list of the model's positions over time) again from the start. At 0 the movement stops and
   the flag is set. The job ends once both flags are set. It keeps its two movement tasks in args[5] and args[6].
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_PlayModelCurvesOnCountdowns(Job *j) {
    s32 *a = j->args;
    s32 done = 0;
    s16 *cnt = D_473160;
    s32 i;
    s32 *p;
    ModelCurveTask *task;
    ModelCurveTask **slot;
    s16 *last;
    u8 *w;

    /* First frame: note both countdowns as they are now. */
    if (j->step == 0) {
        j->step = 1;
        ((s16 *)&j->unkC)[0] = cnt[0];
        ((s16 *)&j->unkC)[1] = cnt[1];
        a[5] = 0;
        a[6] = 0;
    }
    for (i = 0; i < 2; i++, cnt++) {
        p = &a[i];
        if (!(gWorldState.flagBanks[6][(u32)p[0] >> 5] & (1 << (p[0] & 0x1F)))) {
        /* This countdown has run out: stop its curve task and set its flag. */
        if (*cnt <= 0) {
            task = (ModelCurveTask *)p[5];
            if (task != NULL && task->active == 1 && task->owner == j) {
                Model_ClearSlotFlag(task->slot);
                Task_Free(task);
            }
            EvFlag_PutAsOurs(p[0], 1);
            continue;
        }
        last = (s16 *)((u8 *)j + i * 2 + 0xC);
        /* It went lower since last frame: start its model's curve again from the start. */
        if (*cnt < *last) {
            slot = (ModelCurveTask **)&p[5];
            task = *slot;
            if (task != NULL && task->active == 1 && task->owner == j) {
                Model_ClearSlotFlag(task->slot);
                Task_Free(task);
            }
            *slot = NULL;
            if ((task = create_callback_task(j,
                SceneCurve_StepSlotMatrix)) != NULL) {
                w = gScreenWorkMem[0] + 0x8000;
                task->slot = (*(u8 **)(w + 4))[p[2]];
                bind_model_slot_to_pose(task->slot, task->pose);
                task->state = 0;
                task->curve = (u8 *)((*(s32 **)(w + 0x10))[2] + (s32)w);
                task->frame = 0;
                *slot = task;
            }
            *last = *cnt;
        }
        } else {
            done++;
        }
    }
    if (done == 2) {
        Job_Clear(j);
    }
}

extern u32 D_48ACD0[];

/* The Hive (job 10 of its list): a yes/no question (message args[0]). Yes sets event flag args[1] (only when event flag
   0x207 is already set and args[1] is not), a flag (args[2]) in flag bank 3 and a flag counted across all the banks
   (args[3]), then shows message args[0] + 1 for 60 frames (2 seconds). A busy player ends the job at once; when the
   game's byte gGame.unkBD is set (its use is not known yet) the job ends at once without freeing our player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThenSetThreeFlags(Job *j) {
    if (Player_IsBusyOrFlagged()) {
        j->step = 3;
    } else if (gGame.unkBD) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[0], 1);
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[0], 1);
        break;
    case 2:
        if (FlagTest(gWorldState.flagBanks[6], 0x207) && !FlagTest(gWorldState.flagBanks[6], j->args[1])) {
            EvFlag_PutAsOurs(j->args[1], 1);
        }
        D_48ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
        gWorldState.flags[(u32)j->args[3] >> 5] |= 1 << (j->args[3] & 0x1F);
        TimedText_ShowMode0(j->args[0] + 1, 0x3C);
    case 3:
        Actor_QueueReaction(OUR_ACTOR, 0);
    case 4:
        Job_Clear(j);
        break;
    }
}

#ifdef NON_MATCHING /* Job_AskThenSwapCameras: 146 instructions for 147: the game reads the camera again after the store
   to gForcedCameraTime (the camera's time), and only marking that read "volatile" (telling the compiler to read it
   again) gave it; every other way of writing it tried so far gives one instruction too few */
/* The Hive (job 9 of its list): shows the room from camera args[3] and asks a yes/no question (message args[1]). Yes
   switches to camera args[4], sets event flag args[0] and 40 frames (1.3 seconds) later shows message args[1] + 1. At
   the end the camera is let go. A busy player ends the job at once.
   Not finished: a first draft that does not rebuild the original yet (one instruction short: the original reads the
   camera number a second time), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThenSwapCameras(Job *j) {
    u32 cur;

    if (Player_IsBusyOrFlagged()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Camera_ForceRoomCamera((u8)j->args[3], 0xFFFF);
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[1], 1);
        break;
    case 1:
        Prompt_StepChoice(j, 2, 4);
        Prompt_ShowMessageAndConfirm(j->args[1], 1);
        break;
    case 2:
        j->step = 3;
        j->unkC = 40;
        cur = gRoomCamerasCurrent[0];
        if (cur == j->args[3]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[cur].used = 0;
        }
        Camera_ForceRoomCamera((u8)j->args[4], 0xFFFF);
        EvFlag_PutAsOurs(j->args[0], 1);
        break;
    case 3:
        if (--j->unkC > 0) {
            break;
        }
        TimedText_ShowMode0(j->args[1] + 1, 0x3C);
    case 4:
        if (gRoomCamerasCurrent[0] == j->args[3] || gRoomCamerasCurrent[0] == j->args[4]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}
#endif

/* The Hive (job 4 of its list): a yes/no question (message args[2]). A yes checks that every player still in the game
   is in room 0x21 (room 33 of The Hive; its files are named R02833...). When they all are, it sets event flag args[0],
   player flag args[1] and a flag (args[2]) in flag bank 3. When someone is missing it asks a second question (message
   args[3]); a yes to that one sets the same flags without checking the room again, and a no ends the job. A busy player
   ends the job at once.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskAllInRoomThenSetFlags(Job *j) {
    u32 i;
    s8 all;
    DrawObjFull *p;

    if (Player_IsBusyOrFlagged()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[2], 1);
        break;
    case 1:
        if ((s8)Prompt_StepChoice(j, 2, 4) == 2) {
            all = 1;
            for (i = 0; i < gCharacterCount; i++) {
                p = &gPlayers[i];
                if (!(Char_IsOutOfGame(p, 0) & 0xFF) && p->room != 0x21) {
                    all = 0;
                }
            }
            if (all) {
                j->step = 3;
            } else {
                Prompt_StartChoice(j, 1);
                Prompt_ShowMessageAndConfirm(j->args[3], 1);
            }
        } else {
            Prompt_ShowMessageAndConfirm(j->args[2], 1);
        }
        break;
    case 2:
        Prompt_StepChoice(j, 3, 4);
        Prompt_ShowMessageAndConfirm(j->args[3], 1);
        break;
    case 3:
        EvFlag_PutAsOurs(j->args[0], 1);
        PlayerFlag_Put(j->args[1], 1, j->player);
        D_48ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
    case 4:
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Below Freezing Point (job 1 of its list): a yes/no question (message args[4]; Yoko gets the next message, args[4] +
   1). Yes sets event flag args[1] and plays sound 0x66 of sound table 2 where our player stands. While the question is
   up our player is held still (reaction 8). A busy player ends the job at once. The name was a fan's guess; the code
   shows a question, a flag and a sound.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_selected_player_request8_message(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (Player_IsBusyOrFlagged()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(p, 8);
        p->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        if (p->character == CHARACTER_YOKO) {
            j->args[4] += 1;
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 1:
        Prompt_StepChoice(j, 2, 4);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        Actor_QueueReaction(p, 0);
        request_bank2_sound_remapped(p->pos, 0x66);
    case 4:
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* One instruction differs: the original loads the number 1 of step 2 with another instruction that gives the same
   number; no way of writing it tried so far gives that instruction */
#ifdef NON_MATCHING
extern Vec3 D_006D6680;

/* Below Freezing Point (job 3 of its list): a yes/no question (message args[4]). Yes plays sound 0x75 of sound table 2
   at a set place in the room (D_006D6680) and sets player flag args[0]; no clears it. 20 frames (two thirds of a
   second) after a yes, or at once after a no, our player may move again and the job ends.
   Not finished: a first draft that does not rebuild the original yet (one instruction loads the number 1 another way),
   so the game uses the original's code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskYesNoSetPlayerFlag(Job *j) {
    Vec3 at = D_006D6680;
    s32 on = 0;

    if (Player_IsBusyOrFlagged()) {
        j->step = 3;
        FIELD(j, s16, 0x1A) = 0;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 7);
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        FIELD(j, s16, 0x1A) = 0;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        request_bank2_sound_remapped(&at.x, 0x75);
        FIELD(j, s16, 0x1A) = 20;
        on = 1;
    case 3:
        j->step = 4;
        PlayerFlag_Put(j->args[0], on, j->player);
    case 4:
        if (--FIELD(j, s16, 0x1A) < 0) {
            Actor_QueueReaction(OUR_ACTOR, 0);
            Job_Clear(j);
        }
        break;
    }
}
#endif

/* Below Freezing Point (job 4 of its list): shows the room from camera args[3] (unless it is 0xFF: no camera) and asks
   a yes/no question (message args[4]). Yes shows message args[2] for 60 frames (2 seconds). Either way the camera is
   let go and the job ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskWithCameraThenText(Job *j) {
    s32 id;

    Job_WaitIfPlayerBusy(j, 3, 0);
    switch (j->step) {
    case 0:
        id = j->args[3];
        if (id != 0xFF) {
            Camera_ForceRoomCamera(id, 0xFFFF);
        }
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        j->step++;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        TimedText_ShowMode0(j->args[2], 0x3C);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[3]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

extern u32 D_48ACD0[]; /* player flag block 3 */

/* Below Freezing Point (job 8 of its list): a choice only one player may take at a time. It asks for claim 1 (a lock
   the players' machines agree on, so two players online cannot answer together; it lapses after 300 frames, 10
   seconds). When the claim is ours it shows the room from camera 7 and asks message args[4]. Yes sets event flag
   args[1] and player flag args[3], then 40 frames (1.3 seconds) later event flag args[0]; then it waits until something
   else clears event flag args[0]. On the way out it gives the claim back and clears flag args[2] in flag bank 0 and in
   flag bank 3. A busy player in the first steps ends it at once; later it only notes it (byte unk5) and so keeps camera
   7. EventFlagOwner_Set checks for this job too.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_OfferClaimedChoice(Job *j) {
    u8 step = j->step;

    /* A busy player: early on, end the job; later, only note it (unk5). */
    if (Job_WaitIfPlayerBusy(j, 6, 0)) {
        switch (step) {
        case 0:
            j->step = 7;
        case 1:
        case 2:
            Camera_StopAndCancelInteraction(7);
            break;
        default:
            j->step = step;
            j->unk5 = 1;
            break;
        }
    }
    switch (j->step) {
    case 0:
        /* Step 0: ask for claim 1. */
        Claim_RequestOrRelease(1, 1, 300);
        j->step = 1;
        break;
    case 1:
        /* Step 1: ours (0) asks the question; another player's (1) gives up; 2 is still waiting. */
        switch (classify_timed_claim_slot_against_local(1)) {
        case 0:
            j->step = 2;
            Camera_ForceRoomCamera(7, 0xFFFF);
            Prompt_StartChoice(j, 1);
            Prompt_ShowMessageAndConfirm(j->args[4], 1);
            break;
        case 1:
            Actor_QueueReaction(OUR_ACTOR, 0);
            j->step = 6;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        /* Step 2: wait for the answer; yes goes to 3, no to 6. */
        if (Prompt_StepChoice(j, 3, 6) == 6) {
            Camera_StopAndCancelInteraction(7);
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 3:
        /* Step 3: yes. Set the flags and wait 40 frames. */
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(j->args[3], 1, j->player);
        j->step = 4;
        j->unkC = 40;
        break;
    case 4:
        /* Step 4: after the wait, set event flag args[0]. */
        if (--j->unkC < 0) {
            j->step = 5;
            EvFlag_PutAsOurs(j->args[0], 1);
            if ((s8)j->unk5 == 0) {
                Camera_StopAndCancelInteraction(7);
            }
        }
        break;
    case 5:
        /* Step 5: wait until that flag is cleared again, then fall through to the end. */
        if (FlagTest(gWorldState.flagBanks[6], j->args[0])) {
            break;
        }
    case 6:
        /* Steps 6 and 7: give the claim back (6 only) and clear flag args[2]. */
        Claim_RequestOrRelease(1, 0, 0);
    case 7:
        gWorldState.flags[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        D_48ACD0[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        Job_Clear(j);
        break;
    }
}

/* Below Freezing Point (job 14 of its list): offers to use up item 0x135 (309; not named yet). It shows message
   args[1]. When our player carries the item it asks for claim 2 (a lock the players' machines agree on, so only one
   player takes it; it lapses after 300 frames, 10 seconds) and waits 60 frames (2 seconds; the wait runs twice as fast
   while the claim is not settled). If another player has the claim, or event flag args[0] is set already, it ends; else
   it asks message args[1] + 1, and a yes shows message args[1] + 2, sets event flag args[0] and takes the item away.
   EventFlagOwner_Set checks for this job too.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_OfferItem135Use(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (Player_IsBusyOrFlagged()) {
        j->step = 5;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        /* Step 0: the text; with the item, ask for claim 2 and fall into step 1 (no item: end). */
        TimedText_ShowMode0(j->args[1], 0x3C);
        if (Actor_HasItem(p, 0x135) == 1) {
            j->step = 1;
            j->unkC = 60;
            j->unk3 = 6;
            Actor_QueueReaction(p, 5);
            p->reactionPending = 2;
            Claim_RequestOrRelease(2, 1, 300);
        } else {
            j->step = 7;
            break;
        }
    case 1:
        /* Step 1: ours goes on (unless the flag is set already); another player's ends it; still waiting counts down
           faster. */
        switch (classify_timed_claim_slot_against_local(2)) {
        case 0:
            if (FlagTest(gWorldState.flagBanks[6], j->args[0])) {
                j->step = 5;
            } else {
                j->step = 2;
            }
            break;
        case 1:
            j->step = 5;
            break;
        case 2:
            j->unkC--;
            break;
        }
    case 2:
        /* Step 2: after the wait, ask the question. */
        if (--j->unkC < 0) {
            Prompt_StartChoice(j, 1);
            Prompt_ShowMessageAndConfirm(j->args[1] + 1, 1);
            j->step = 3;
        }
        break;
    case 3:
        Prompt_StepChoice(j, 4, 5);
        Prompt_ShowMessageAndConfirm(j->args[1] + 1, 1);
        break;
    case 4:
        /* Step 4: yes. Show the reply, set the flag, use up the item; then fall through to free our player (5), give
           the claim back (6) and end (7). */
        TimedText_ShowMode0(j->args[1] + 2, 0x3C);
        EvFlag_PutAsOurs(j->args[0], 1);
        Char_ConsumeItemById(p, 0x135);
    case 5:
        Actor_QueueReaction(p, 0);
    case 6:
        Claim_RequestOrRelease(2, 0, 0);
    case 7:
        Job_Clear(j);
        break;
    }
}

/* Below Freezing Point (job 9 of its list; File 2 has it in its own list too): a yes/no question. In File 1 a yes sets
   event flag args[0] and shows message args[2] for 60 frames (2 seconds). A busy player ends the job at once. The name
   was a fan's guess; the code shows a question and a flag.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 asks message args[2]; a yes sets player flag args[1] and shows no message; either answer
   clears player flag args[0].

   Games: Both games.
   Versions: Japanese. */
void tick_message64_then_flag60(Job *j) {
    if (Player_IsBusyOrFlagged()) {
        j->step = 3;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
#ifdef VERSION_F2
        j->step++;
#else
        j->step = 1;
#endif
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(MSG_ARG(j), 1);
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(MSG_ARG(j), 1);
        break;
    case 2:
#ifdef VERSION_F2   /* File 2 sets flag args[1], shows no text, and on a stop clears flag args[0] */
        j->step++;
        PlayerFlag_Put(j->args[1], 1, j->player);
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
#else
        EvFlag_PutAsOurs(j->args[0], 1);
        TimedText_ShowMode0(j->args[2], 0x3C);
    case 3:
#endif
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

extern u32 D_0048AD18[], D_0048AD58[];

/* Below Freezing Point (job 5 of its list): rolls the random parts of this game once, when the scenario starts, and
   ends the same frame. It sets how many visits to room 0x18 the event there waits for (gScriptCounters[2], one of eight
   numbers in D_0023A868; Job_StepRoom18VisitGate counts the visits), and starts that count at 0. It then sets four
   player flags, each picked at random: one of eight after args[0], one of 0x1C to 0x1E, one of 0x3D to 0x3F, and one
   from 0x45 on (this player's place in a random order of the four players, D_006D6690). Which story choices these flags
   make (where things are, which doors open) is in the scenario's script, not here. It also sets bit 24 of word 2 in
   flag bank 3; offline (one player), it also sets or clears event flags 0x70 to 0x72 at random and sets the same bit in
   flag banks 4 and 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RollRandomScenarioChoices(Job *j) {
    s32 n;
    s32 m;

    /* Pick the counters' values, then the player flags, each at random. */
    n = random_number(0) & 7;
    gScriptCounters[2] = D_0023A868[n];
    gScriptCounters[1] = 1;
    gScriptCounters[0] = 0;
    n = j->args[0] + D_0023A870[(n + (random_number(0) >> 3)) & 7];
    PlayerFlag_Put(n, 1, j->player);
    m = (n + (random_number(0) >> 6)) % 3;
    PlayerFlag_Put(m + 0x1C, 1, j->player);
    PlayerFlag_Put((m ^ random_number(0)) % 3 + 0x3D, 1, j->player);
    n = random_number(0);
    PlayerFlag_Put(D_006D6690[(n + random_number(2)) & 0xF][gGame.playerNo] + 0x45, 1, j->player);
    gWorldState.flagBanks[3][2] |= 0x1000000;
    /* Offline only: the three event flags at random. */
    if (is_session_offline() == 1) {
        EvFlag_PutAsOurs(0x70, random_number(1) & 1);
        EvFlag_PutAsOurs(0x71, random_number(1) & 1);
        EvFlag_PutAsOurs(0x72, random_number(1) & 1);
        D_0048AD18[0] |= 0x1000000;
        D_0048AD58[0] |= 0x1000000;
    }
    Job_Clear(j);
}

/* Below Freezing Point (job 10 of its list; File 2 has it in its own list too): asks for claim args[0] (a lock the
   players' machines agree on, so only one player takes it; it lapses after 300 frames, 10 seconds) and waits for the
   answer. When the claim is ours it sets player flag args[1]. A busy player gives the claim back and ends the job. The
   name was a fan's guess; the code shows a claim and a flag.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 also stops when our player is dying, dead or down (any of its status bits 0x10, 0x20,
   0x80 and 0x100), and sets the flag for player 0.

   Games: Both games.
   Versions: Japanese. */
void tick_record_selected_transition_channel(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (Player_IsBusyOrFlagged() || VER(0, p->status & 0x1B0)) {   /* File 2 also stops on these status bits */
        j->step = 2;
    } else {
        gGame.unkB9 = 3;
        /* Clears one of our player's bytes to 0xFF each frame (its use is not known yet). */
        p->unk31[1] = 0xFF;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(p, 5);
        p->reactionPending = 2;
        Claim_RequestOrRelease(j->args[0], 1, 0x12C);
        j->unk3 = 2;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            PlayerFlag_Put(j->args[1], 1, VER(j->player, 0));   /* File 2 sets it for player 0 */
        case 1:
            Actor_QueueReaction(p, 0);
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        Claim_RequestOrRelease(j->args[0], 0, 0);
        Actor_QueueReaction(p, 0);
        Job_Clear(j);
        break;
    }
}

/* File 1 (job 0 of the list D_006D67A0, started by room script command 0xD1): shows the room from camera args[2]
   (unless it is 0xFF: no camera) and asks a yes/no question (message args[4]). Yes sets event flag args[1]. Either
   answer lets the camera go, clears player flag args[0] and ends the job. Our player stays free to move.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskWithCameraThenFlag(Job *j) {
    s32 id;

    Job_WaitIfPlayerBusy(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            Camera_ForceRoomCamera(id, 0xFFFF);
        }
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        j->step++;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    }
}

/* File 1 (job 1 of the list D_006D67A0, started by room script command 0xD1): the same question as job 0 (camera
   args[2], message args[4], yes sets event flag args[1], then player flag args[0] is cleared), but our player is held
   still while the question is up ("Busy" in the name).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskWithCameraThenFlagBusy(Job *j) {
    s32 id;

    Job_WaitIfPlayerBusy(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            Camera_ForceRoomCamera(id, 0xFFFF);
        }
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        j->step++;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        Actor_QueueReaction(OUR_ACTOR, 0);
        break;
    }
}

/* File 1 (job 2 of the list D_006D67A0, started by room script command 0xD1): shows the room from camera args[2]
   (unless 0xFF) and asks a yes/no question (message args[4]). Yes, or an event flag args[1] that is set already, sets
   event flag args[1] and clears player flag args[0]; no sets player flag args[0]. Either way the camera is let go and
   the job ends. The name was a fan's guess.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_prompt_with_flag64_completion(Job *j) {
    s32 id;

    Job_WaitIfPlayerBusy(j, 3, 1);
    if (FlagTest(gWorldState.flagBanks[6], j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            Camera_ForceRoomCamera(id, 0xFFFF);
        }
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        j->step++;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}
#ifdef NON_MATCHING
extern u16 D_006F1730[];
extern u16 D_006F1770[];

/* Picks the motion a character plays when it is hit, so it does not jerk the same way twice running. dir is the side it
   was hit from (0 the front, 1 the back). It picks at random one of the four motions for its hit strength and side that
   its model has and that it is not playing now; when none is left it keeps its current motion. A light hit (hit flag 1)
   always plays motion 0x1049. When its step number is 0x40 it takes strength 3, the strongest. The struck and
   blown-away steps call it (Char_StepStruck, Char_StepBlownAway, Char_StepStruckF2).
   Not finished: a first draft that does not rebuild the original yet (8 instructions differ), so the game uses the
   original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 select_hit_response_motion(DrawObjFull *o,
        u8 dir) {
    u16 cand[4];
    u8 cls;
    u8 i;
    u8 n;
    u16 *ids;
    u16 *motions;
    u8 cnt;

    if (o->act[1] == 0x40) {
        cls = 3;
    } else {
        cls = o->hitStrength;
        if (o->hitFlags & 1) {
            return 0x1049;
        }
    }
    memset(cand, 0, 8);
    n = 0;
    ids = (u16 *)((s32)D_006F1730 + (cls << 3) + (dir << 5));
    i = 0;
    motions = (u16 *)((s32)D_006F1770 + (cls << 3) + (dir << 5));
    for (; (u8)i < 4; i++) {
        if (ids[i] != 0 && Char_LookUpMotionVariantEntry(o, ids[i]) != 0 && FIELD(o,
                u16, 0xC32) != motions[i]) {
            cand[n++] = motions[i];
        }
    }
    cnt = n;
    if (cnt == 0) {
        return FIELD(o, u16, 0xC32);
    }
    return cand[random_number(1) % cnt];
}
#endif

#ifndef VERSION_F2
/* Below Freezing Point (job 6 of its list): an event that waits until the players have entered room 0x18 (room 24) as
   many times as the random set-up picked. It counts each entry into room 0x18 in gScriptCounters[0] (the room last seen
   is kept in [1]). When our player is in room 0x18 and the count has reached gScriptCounters[2] (set by
   Job_RollRandomScenarioChoices), it asks for claim 0 (a lock the players' machines agree on; it lapses after 30
   frames, 1 second) and, when the claim is ours, sets event flag args[1] and player flag args[0]. While the count is
   short it only counts and ends at once (the script starts it again). It also ends at once offline, once the event has
   happened (event flag 0x4F: bit 0x8000 of word 2 of the event flags), or when our player is out of the game or dying
   (status 8).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_StepRoom18VisitGate(Job *j) {
    DrawObjFull *c = &gPlayers[j->player];

    if ((gWorldState.flagBanks[6][2] & 0x8000) || is_session_offline() == 1 || Char_IsOutOfGame(c, 0) != 0
        || (c->status & 8)) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        if (gScriptCounters[1] != gOptions.room) {
            gScriptCounters[1] = gOptions.room;
            if (gScriptCounters[1] == 0x18 && gScriptCounters[0] != 0xFF) {
                gScriptCounters[0]++;
            }
        }
        if (gOptions.room == 0x18 && gScriptCounters[0] >= gScriptCounters[2]) {
            j->step = 1;
        } else {
            Job_Clear(j);
        }
        break;
    case 1:
        Claim_RequestOrRelease(0, 1, 30);
        j->step = 2;
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(0)) {
        case 0:
            EvFlag_PutAsOurs(j->args[1], 1);
            PlayerFlag_Put(j->args[0], 1, j->player);
        case 1:
            j->step = 3;
            break;
        case 2:
            break;
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}
#endif
