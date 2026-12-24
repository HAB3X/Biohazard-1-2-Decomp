/* BOTH GAMES | game > not sorted yet > prompt_jobs_and_helpers.c */
/* Jobs that ask a yes/no question or offer a choice and then set event or player flags or force a room camera; the
   random choices of a game; and a few helpers they and others use (the item place for a use, a rotated velocity, a
   hit motion). */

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

s32 Item_LookUpCombination(ItemSlot *it, s32 id, s16 *out);
/* Returns its argument unchanged; keeps the compiler from folding the value away.
   Both games. */
static inline f32 Identity_F32(f32 v) { return v; }

/* Adds the actor's local velocity (0xC0), turned by its three angles (0x90 to 0x94), to its position. */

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

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.)
   File 1 only. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Adds the velocity stored at offset 0xC0, turned by the actor's rotation, to its position.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: Identity_F32 around the y
   and z velocity loads it before the position, like the original. Both games.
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

/* The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none.
   @bug: mode is not set for any other kind.
   Both games. */
u8 Char_FindItemPlaceForUse(DrawObjFull *o, s32 slot, s32 kind) {
    s16 extra;
    s16 type;
    s16 i;
    s32 mode;

    type = Item_LookUpCombination(&gRoomItems[(u8)slot], kind, &extra);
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

/* Job: follows two countdowns (D_473160[0] and [1]), each with a flag (args[0], args[1], in player flag block 6), a
   room model (args[2], args[3]) and a curve task (args[5], args[6]). Each time a countdown goes lower the model's
   curve 2 starts again; at 0 the task is stopped and the flag is raised as an event flag. The job ends once both
   flags are set.
   File 1 only. */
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

/* Job: a yes/no prompt (message args[0]). Yes raises event flag args[1] when event flag 0x207 is set and it is still
   clear, sets flag args[2] in player flag block 3 and flag args[3] in block 0, and shows text args[0] + 1. A busy
   player (or gGame.unkBD) ends it at once.
   File 1 only. */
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
   to gForcedCameraTime; only a volatile cast on that read gave it. Tried plain, a u8 cast, the store as s32 / u16 /
   u8, the two lines as an inline helper */
/* Job: forces room camera args[3] and asks a yes/no question (message args[1]). Yes lets go of camera args[3] if it is
   the current one, forces camera args[4], raises event flag args[0] and, 40 frames later, shows text args[1] + 1. At
   the end the current camera is let go if it is args[3] or args[4]. A busy player ends it at once.
   File 1 only. */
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

/* Job: a yes/no prompt (message args[2]). On yes it checks that every player still in the game is in room 0x21; if
   not it asks again with message args[3]. Once they are, it raises event flag args[0], player flag args[1] and flag
   args[2] in player flag block 3. A busy player ends it at once.
   File 1 only. */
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

/* Job: a yes/no prompt (message args[4], the next one for character 6); yes sets event flag args[1] and plays sound
   0x66 at our player.
   File 1 only. */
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

/* 1 word: the original loads the 1 of case 2 with daddiu, not addiu; the variable's type, a goto into case 3, a copy
   from another variable and moving the line do not change it */
#ifdef NON_MATCHING
extern Vec3 D_006D6680;

/* Job: a yes/no prompt (message args[4]); yes plays sound 0x75 and puts player flag args[0] on, no puts it off;
   20 frames later (at once for no) our player stops waiting and the job ends.
   File 1 only. */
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

/* Job: a yes/no prompt (message args[4]) with room camera args[3] forced unless it is 0xFF; yes shows text args[2].
   File 1 only. */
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

/* Job: claims timed slot 1 and, when the claim is ours, forces room camera 7 and asks message args[4]. Yes sets
   event flag args[1] and player flag args[3], then 40 frames later event flag args[0]; the job then waits until
   event flag args[0] is clear again. On the way out it releases the claim and clears flag args[2] in player flag
   blocks 0 and 3. A cancel (Job_WaitIfPlayerBusy) during the first steps ends it at once; later it only sets
   unk5, which skips letting go of camera 7 after the 40 frames.
   File 1 only. */
void Job_OfferClaimedChoice(Job *j) {
    u8 step = j->step;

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
        Claim_RequestOrRelease(1, 1, 300);
        j->step = 1;
        break;
    case 1:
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
        if (Prompt_StepChoice(j, 3, 6) == 6) {
            Camera_StopAndCancelInteraction(7);
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 3:
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(j->args[3], 1, j->player);
        j->step = 4;
        j->unkC = 40;
        break;
    case 4:
        if (--j->unkC < 0) {
            j->step = 5;
            EvFlag_PutAsOurs(j->args[0], 1);
            if ((s8)j->unk5 == 0) {
                Camera_StopAndCancelInteraction(7);
            }
        }
        break;
    case 5:
        if (FlagTest(gWorldState.flagBanks[6], j->args[0])) {
            break;
        }
    case 6:
        Claim_RequestOrRelease(1, 0, 0);
    case 7:
        gWorldState.flags[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        D_48ACD0[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        Job_Clear(j);
        break;
    }
}

/* Job: shows text args[1] and, when our player carries item 0x135, claims timed slot 2 and counts 60 frames down
   (twice as fast while the claim is pending). Another player's claim, or event flag args[0] already set, ends it;
   otherwise it then asks message args[1] + 1, and yes shows text args[1] + 2, sets event flag args[0] and uses up
   the item. Then the claim is released and the job ends.
   File 1 only. */
void Job_OfferItem135Use(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (Player_IsBusyOrFlagged()) {
        j->step = 5;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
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

/* Job: a yes/no prompt (message args[1]); yes sets event flag args[0] and shows text args[2].
   Both games; in File 2 the message is args[2], yes sets player flag args[1], and either way flag args[0] is
   cleared.
   Both games. */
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

/* Job: rolls this game's random choices. gScriptCounters[2] gets one of eight values (D_0023A868) and [1] and [0] are
   set to 1 and 0; player flags are set for one of eight flags after args[0], one of 0x1C to 0x1E, one of 0x3D to 0x3F
   and 0x45 plus this player's entry of a random order of four (D_006D6690); offline, event flags 0x70 to 0x72 are
   set or cleared at random. Bit 24 is set in one player flag word (D_0048ACD8), and offline in two more.
   File 1 only. */
void Job_RollRandomScenarioChoices(Job *j) {
    s32 n;
    s32 m;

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
    if (is_session_offline() == 1) {
        EvFlag_PutAsOurs(0x70, random_number(1) & 1);
        EvFlag_PutAsOurs(0x71, random_number(1) & 1);
        EvFlag_PutAsOurs(0x72, random_number(1) & 1);
        D_0048AD18[0] |= 0x1000000;
        D_0048AD58[0] |= 0x1000000;
    }
    Job_Clear(j);
}

/* Job: asks for timed claim args[0] and waits for the answer; when it is ours, sets player flag args[1].
   Both games. */
void tick_record_selected_transition_channel(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (Player_IsBusyOrFlagged() || VER(0, p->status & 0x1B0)) {   /* File 2 also stops on these status bits */
        j->step = 2;
    } else {
        gGame.unkB9 = 3;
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

/* Job: a yes/no prompt (message args[4]) with room camera args[2] forced unless it is 0xFF; yes sets event flag
   args[1].
   Both answers clear player flag args[0] and end the job.
   File 1 only. */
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

/* As Job_AskWithCameraThenFlag, also marking our player as busy with the prompt (code 5).
   File 1 only. */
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

/* As Job_AskWithCameraThenFlag, but an event flag that is set already counts as yes, and no sets the
   player flag instead of clearing it.
   File 1 only. */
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

/* 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter
   with `andi s5,zero,0xFF`
   Both games. */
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
/* Tracks room 0x18 entries in gScriptCounters and claims slot 0 once the visit threshold is met to set flags.
   File 1 only. */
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
