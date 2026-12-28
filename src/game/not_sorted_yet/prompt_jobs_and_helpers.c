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
#include "room_cameras_externs.h"
#include "room.h"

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

/* The Hive (job 9 of its list): shows the room from camera args[3] and asks a yes/no question (message args[1]). Yes
   switches to camera args[4], sets event flag args[0] and 40 frames (1.3 seconds) later shows message args[1] + 1. At
   the end the camera is let go. A busy player ends the job at once. Our player stands still meanwhile (reaction 5).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThenSwapCameras(Job *j) {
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
        if (gRoomCameras.forced == j->args[3]) {
            gRoomCameras.forcedTime = 0;
            gRoomCameras.cams[gRoomCameras.forced].on = 0;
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
        if (gRoomCameras.forced == j->args[3] || gRoomCameras.forced == j->args[4]) {
            gRoomCameras.forcedTime = 0;
            gRoomCameras.cams[gRoomCameras.forced].on = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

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

#ifdef VERSION_F1
/* Our player claims spot args[0] of the room and, once it is theirs, goes to a door (args[1]) and holds it: the spot's
   flag is set as they start and, when it is a player flag, cleared again at the end. Mark cannot: he stands there, a
   sound plays (D_0070E2A0) and he gives up after 30 frames.
   Step map:
     0 asks for the claim (300 frames) and holds the player still (reaction 5);
     1 waits for the answer: 0 it is ours, go on; 1 somebody else has it, stop; 2 not known yet;
     2 works out the place to stand from the matrix of the room's part and starts reaction 4;
     3 60 frames later, stands fixed at the door;
     4 Mark goes to step 8, anyone else goes on;
     5 starts holding the door (reaction 0x11) and sets the spot's flag;
     6 holds it (motion kind 0x2B, step 0x6D) until the job's signal comes, then lets go;
     8 Mark waits for the signal or for his 30 frames;
     9 goes back to the step saved in unk3 while the player has flag 0x40 (and D_0048BF50 is 0), else as 7;
     7 clears a player flag, gives the claim up and ends the job.
   A player who gets busy, or gets status 0x20000, before step 6 goes to step 7. The signal is args[3], set by other
   code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ClaimSpotAndHoldDoor(PoseActionJob *j) {
    DrawObjFull *p;
    PoseSpotAction *s;
    f32 off[4];
    f32 at[4];
    f32 m[16];

    if (Player_IsBusy()) {
        if (j->step != 6) {
            j->step = 7;
        }
    } else if (j->step == 6) {
        gGame.unkB9 = 2;
    } else {
        gGame.unkB9 = 3;
    }
    p = OUR_ACTOR;
    s = (PoseSpotAction *)j->args[1];
    if (p->status & 0x20000) {
        if (j->step != 6 && j->step != 7) {
            j->step = 7;
            Actor_QueueReaction(p, 0);
        }
    }
    switch (j->step) {
    case 0:
        Claim_RequestOrRelease(j->args[0], 1, 300);
        j->step++;
        j->unk3 = 9;
        Actor_QueueReaction(p, 5);
        j->signal = 0;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            Actor_QueueReaction(p, 0);
            j->step = 7;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        j->wait = 60;
        Mtx_SetAngles(0, s->yaw, 0, (Mat44 *)m);
        flmatGetTrans(at, D_00470090.partMtx[s->part].m[0]);
        p->doorAction = 0x13;
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, gZoneKind14Offset, m);
        Vec3_Add(p->standPos, at, off);
        Actor_QueueReaction(p, 4); /* line up at the door and work it */
        j->step = 3;
        break;
    case 3:
        if (--j->wait == 0) {
            Actor_QueueReaction(p, 0xF); /* stand fixed at it */
            j->step = 4;
        }
        break;
    case 4:
        if (p->character == CHARACTER_MARK) {
            str_play_vol(D_0070E2A0, 60, 1);
            j->step = 8;
            j->timerC = 30;
            break;
        }
        j->step = 5;
        /* fall through */
    case 5:
        Mtx_SetAngles(0, s->yaw, 0, (Mat44 *)m);
        flmatGetTrans(at, D_00470090.partMtx[s->part].m[0]);
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, gZoneKind14Offset, m);
        Vec3_Add(p->standPos, at, off);
        Actor_QueueReaction(p, 0x11); /* the door moves along, then turn round */
        j->step = 6;
        if (s->flagMode == 1) {
            EvFlag_PutAsOurs(s->flagId, 1);
        } else if (s->flagMode == 2) {
            PlayerFlag_Put(s->flagId, 1, j->player);
        }
        break;
    case 6:
        if (p->motionKind == 0x2B && p->act[1] == 0x6D && j->signal != 0) {
            ItemMenu_CloseStatus();
            Actor_QueueReaction(p, 0x1C); /* let go of the door */
            j->step = 7;
        }
        break;
    case 9:
        if ((u8)D_0048BF50[0] == 0 && (p->flags & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 9;
            break;
        }
#ifdef VERSION_F1_PAL
        Actor_QueueReaction(p, 0);
#endif
        /* fall through */
    case 7:
        if (s->flagMode == 2) {
            PlayerFlag_Put(s->flagId, 0, j->player);
        }
        Claim_RequestOrRelease(j->args[0], 0, 0);
        Job_Clear((Job *)j);
        break;
    case 8:
        if (j->signal != 0) {
            Actor_QueueReaction(p, 0x27); /* stand */
            j->step = 7;
        } else if (--j->timerC < 0) {
            Actor_QueueReaction(p, 0x10); /* a door animation, then stand */
            j->step = 7;
        }
        break;
    }
}
#endif
#pragma push
#pragma optimization_level 4 /* match: at the file's own level the two table steps come out in the other order */
/* Picks the motion a character plays when hit: one at random from the four of its hit strength and side (dir 0
   front, 1 back) that it has and did not play last time (struckMotion); that one again when no other is left. A light
   hit (hitFlags mask 1) always plays 0x1049. Action step 0x40 counts as strength 3.
   When it runs: as a hit or knock-back step starts; the player sees a different stagger each time.
   In: o, the character; dir, the side. Out: the motion's number.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy (../player/select_hit_response_motion_f2.c).
   Games: Both games.
   Versions: Japanese. */
u16 select_hit_response_motion(DrawObjFull *o, u8 dir) {
    u16 cand[4]; /* the motions it may play */
    u8 strength;
    u8 i;
    u8 n;        /* how many are in cand */
    u16 *ids;
    u16 motion;

    if (o->act[1] == 0x40) {
        strength = 3;
    } else {
        strength = o->hitStrength;
        if (o->hitFlags & 1) {
            return 0x1049;
        }
    }
    memset(cand, 0, 8);
    ids = D_006F1730[dir][strength];
    for (i = n = 0; i < 4; i++) {
        if (ids[i] != 0 && Char_LookUpMotionVariantEntry(o, ids[i]) != 0) {
            motion = D_006F1770[dir][strength][i];
            if (o->struckMotion != motion) {
                cand[n++] = motion;
            }
        }
    }
    if (n == 0) {
        return o->struckMotion;
    }
    return cand[random_number(1) % n];
}
#pragma pop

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
