/* FILE 2 ONLY | game > not sorted yet > enemy_frames_and_small_tasks_f2.c */
/* File 2 code with no folder of its own yet: enemy updates and actions (by action, the room owner's wait, starting
   hidden, type 41's motion events, a change of action), the special item's text job, small tasks, and the handler of
   collision stand-in type 10, which does nothing.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"

s16 Enemy_GetTargetAngle(Thing *t, void *target);
extern void (*D_00715C60[])(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);

void Task_FlickerThenFadeLight();

/* A callback task that follows an owner thing. */
typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x28 */
} OwnerTask;

extern u8 D_003AEF75[];

/* What the special item's text task shows and clears. */

typedef struct {
    s32 itemId;
    ItemTextTarget *target;
} ItemTextData;

s32 Job_WaitIfPlayerBusy(u8 *j, u8 v, s32 mode);
void Prompt_StartChoice(Job *task, s32 a);
void Prompt_StepChoice(Job *task, s32 a, s32 b);
void display_two_cached_confirmation_strings(u16 color);
char *get_message_table_entry_text(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 d, s32 e, char *text);

void start_motion_on_all_tracks_set_two(ActorF2 *a, s32 motion, f32 start,
    f32 blend);

/* File 2 near misses and unmatched drafts that behave like the original (build with -DNON_MATCHING to compile them),
   after those that match. */

/* The every-frame update of one kind of enemy (row 23 of the enemy update table D_006D7110, which Placement gives it
   by type): it measures the distance and angle to its target, runs the function of its current action (D_00715C60),
   marks it as one that players and partners no longer aim at once its health is gone, and, online, sends what
   changed to the other players' machines. Nothing can hit it and it is not put on the floor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameByAction(Thing *t) {
    void *target;

    t->moveFlags = 0x17;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->tellOthers = 0;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    D_00715C60[t->act[0]](t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Switches an enemy to a new action (state), remembers the old one and clears the steps. For action 1 it also picks
   a random variant (0 to 3) and a wait of 60 to 119 sixtieths of a second (one to two seconds; gFrameStep turns it
   into frames). Enemy_WaitLookingForTarget and the code at 0x00548800 and 0x00548B10 call it.
   Games: File 2 only.
   Versions: Japanese. */
void func_00548D70(Thing *t, u8 state) {
    t->prevAct[0] = t->act[0];
    t->act[0] = state;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        t->act[3] = random_number(1) & 3;
        *(s16 *)t->unkC = ((t->act[3] >> 1) & 1) + 1;
        t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
    }
    t->tellOthers = 0x18;
}

/* Action 2 of one kind of enemy (row 2 of D_007173F0, which Enemy_RunActionTableAndTell runs every frame): nothing
   can hit it; only the machine that owns its room counts its wait down, and when the wait ends it makes the enemy's
   next move (Enemy_PickShotSpots) and sets a new wait of three to five seconds, then tells the other players' machines.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TickWaitAsRoomOwner(Thing *t) {
    u8 me;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Enemy_FireAtShotSpots(t);
    me = gGame.playerNo;
    if (me == get_first_room_owner(t->room) && t->act[1] == 0) {
        if (--*(s16 *)t->unk10 < 0) {
            Enemy_PickShotSpots(t);
            *(s16 *)t->unk10 = (random_number(1) % 0x78 + 0xB4) / gFrameStep;
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    }
}

/* The job of a special item's text (D_00718820): while it runs it waits when the player is busy and keeps the player
   in reaction 5. It asks a yes/no question with the item's name and the prompt line; on yes it files the item's id
   in the list of collected items (D_00491166), takes the item's marker away and shows text line 0x1F for 60 frames
   (2 seconds at 30 a second). At the end the player's reaction goes back to 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Item_RunTextTask(Job *task) {
    ItemTextData *d = (ItemTextData *)task->args;
    char text[256];
    DrawObjFull *player;
    char *name;

    Job_WaitIfPlayerBusy((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &gPlayers[gGamePlayerNo[0]];
    switch (task->step) {
    /* first frame: start the yes/no choice */
    case 0:
        task->step = 1;
        Prompt_StartChoice(task, 1);
        break;
    /* every frame: show the question with the item's name until it is answered */
    case 1:
        Prompt_StepChoice(task, 2, 3);
        display_two_cached_confirmation_strings(1);
        name = get_message_table_entry_text(d->itemId);
        if (name != NULL) {
            sprintf(text, D_00751880, name, get_interaction_prompt_string(0x1D));
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        gPlayers[gGamePlayerNo[0]].reactionPending = 2;
        break;
    /* yes: file the item, take its marker away, show the notice */
    case 2:
        D_00491166[D_00490109[0]] = d->itemId;
        D_00490109[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        TimedText_ShowMode2WithPriority(0x1F, 0x3C, 2);
        break;
    /* end: let the player move and free the job */
    case 3:
        Actor_QueueReaction(player, 0);
        Job_Clear(task);
        break;
    }
}

/* Finds the character's job that runs Job_RunClaimSteps (the job function in D_00718828), marks it (unk7) and runs one
   more step of it (func_00590010). Offline every character has its own job list; online the local player's list (row
   0) is used. Several player steps call it (Char_AlignAction30ToGoal, delay_action3d_motion and the code at
   0x0055C520, 0x0055C870, 0x0055DA90, 0x0055DD90).
   Games: File 2 only.
   Versions: Japanese. */
void func_00590380(Thing *t) {
    Job *j;
    s32 i;
    u32 fn;

    j = gJobs[is_session_offline() == 1 ? t->kind : 0];
    fn = D_00718828[0];
    for (i = 0; i < 10; j++, i++) {
        if (j->active != 0 && (u32)j->fn == fn && t->kind == j->player) {
            j->unk7[0] = 1;
            func_00590010(j, t);
            return;
        }
    }
}

/* Does nothing: it is the handler of collision stand-in type 10 (row 10 of D_006D6D00).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_DoNothingForType10(void) {
}

/* Runs Task_FlickerThenFadeLight on the task it is given. Light_SpawnFollowFlash uses it.
   Games: File 2 only.
   Versions: Japanese. */
void func_005A90B0(void *task) {
    Task_FlickerThenFadeLight(task);
}

/* A task that counts down the allowance of its owner's kind (D_3134E4, one count a frame) and ends one frame after
   it runs out. It ends at once when the owner is gone or has no health, or when D_003AEF75 is set. The code at
   0x0068FCB0 starts it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void OwnerTimer_Task(OwnerTask *t) {
    Thing *owner = t->owner;
    s8 *counter;

    if (owner == NULL || owner->hp <= 0 || D_003AEF75[0] != 0) {
        t->state = 0xFF;
    }
    switch (t->state) {
    case 0:
        counter = &D_3134E4[owner->kind];
        if (--*counter < 0) {
            t->state++;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* Plays what goes with each motion of enemy type 41 (caprado's notes call it the Tyrant; not confirmed) as the
   listed frames of the motion pass: sounds, varied sounds, footsteps and attacks. Each case is one motion; the first
   number of each call is the motion frame. Form 1 has sounds of its own and fewer footsteps. It is row 41 of the
   motion-event table D_00718320, run every frame the enemy moves.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy41_PlayMotionEventsF2(MotionActor *t, f32 speed) {
    /* every form but form 1 */
    if (t->def != 1) {
        switch ((u16)t->layers[0].motion) {
        case 0x64:
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            if (Enemy_PlayVariedSoundAtFrame(0x20, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x94, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x6F:
            if (Enemy_PlayVariedSoundAtFrame(0x3A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x78, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x70:
            if (Enemy_PlayVariedSoundAtFrame(0xE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x73:
            if (Enemy_PlayVariedSoundAtFrame(0xC, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x20, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x78, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x94, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x7B:
            if (Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x28, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x6A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x82:
            if (t->unk8 == 7 || t->unk8 == 8) {
                Enemy_SetAttackAtFrame(0x14, t, 0, 0x3D, speed);
            /* form 1: the same frames with its own sounds */
            } else {
                Enemy_SetAttackAtFrame(0x14, t, 0, 0x2B, speed);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x6E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 6, 0, speed);
            break;
        case 0x83:
            if (Enemy_PlayVariedSoundAtFrame(0x44, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x98, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xE8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x110, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x89:
            Enemy_SetAttackAtFrame(0, t, 0, 0xA0, speed);
            break;
        case 0x8A:
            Enemy_SetAttackAtFrame(0, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0, t, 0x1B, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0xF8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xC8:
            Enemy_SetAttackAtFrame(0x22, t, 0, 0xA1, speed);
            Enemy_PlaySoundAtFrame(0x20, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x14, t, 0x33, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x72, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x82, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xC9:
            Enemy_PlaySoundAtFrame(0x16, t, 0x37, 0, speed);
            Enemy_SetAttackAtFrame(0x3C, t, 0, 0xA3, speed);
            Enemy_PlaySoundAtFrame(0x3A, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x8A, t, 0x33, 0, speed);
            Enemy_SetAttackAtFrame(0x88, t, 0, 0xA4, speed);
            Enemy_PlaySoundAtFrame(0x86, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 0x34, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x2C, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x74, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x10A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x122, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCA:
            Enemy_PlaySoundAtFrame(0x84, t, 0x37, 0, speed);
            Enemy_SetAttackAtFrame(0xA0, t, 0, 0xA2, speed);
            Enemy_PlaySoundAtFrame(0x8E, t, 7, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x30, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x114, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCC:
            Enemy_SetAttackAtFrame(0, t, 0, 0xB1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0xE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x1A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4C, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xD2:
            Enemy_SetAttackAtFrame(0x12, t, 0, 0xAE, speed);
            Enemy_SetAttackAtFrame(0x34, t, 0, 0xC8, speed);
            Enemy_SetAttackAtFrame(0x38, t, 0, 0xAF, speed);
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x3C, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x3C, t, 7, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x1E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xD3:
            Enemy_SetAttackAtFrame(0x94, t, 0, 0xB4, speed);
            Enemy_SetAttackAtFrame(0xB4, t, 0, 0xB5, speed);
            Enemy_SetAttackAtFrame(0xD4, t, 0, 0xB4, speed);
            Enemy_SetAttackAtFrame(0xF6, t, 0, 0xB5, speed);
            Enemy_SetAttackAtFrame(0x92, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xBA, t, 0, 0xB7, speed);
            Enemy_SetAttackAtFrame(0xD2, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xF6, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xAC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0xCC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0xEC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x10E, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0x44, t, 0x37, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x196, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x1DE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            Enemy_PlaySoundAtFrame(0x92, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xB4, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xDA, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xF8, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x126, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xB6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xD6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            Enemy_SetAttackAtFrame(0x44, t, 0, 0xA6, speed);
            Enemy_PlaySoundAtFrame(0x40, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x2A, t, 0x33, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xAE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCB:
            Enemy_SetAttackAtFrame(0x12, t, 0, 0xA5, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x16, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x44, t, 0, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed);
            break;
        case 0x14A:
            Enemy_PlaySoundAtFrame(0xE, t, 0x32, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x114, t, 4, 0, speed)) {
                Actor_PlayKindSound(t, 0, 2);
            }
            break;
        case 0x14B:
            Enemy_PlayVariedSoundAtFrame(0x18, t, 0x30, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x28, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        }
    } else {
        switch ((u16)t->layers[0].motion) {
        case 0x64:
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            Enemy_PlayVariedSoundAtFrame(0x20, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x54, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x10, 1, speed);
            break;
        case 0x6F:
            Enemy_PlayVariedSoundAtFrame(0x36, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x58, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x76, t, 0x10, 1, speed);
            break;
        case 0x73:
            Enemy_PlayVariedSoundAtFrame(0xC, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x20, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x78, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x94, t, 0x12, 1, speed);
            break;
        case 0x82:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x2B, speed);
            Enemy_PlayVariedSoundAtFrame(0x4A, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x6E, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 0x16, 0, speed);
            break;
        case 0xCC:
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x1A, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x4C, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x10, 1, speed);
            break;
        case 0xD2:
            Enemy_SetAttackAtFrame(0x12, t, 0, 0xAE, speed);
            Enemy_SetAttackAtFrame(0x34, t, 0, 0xC8, speed);
            Enemy_SetAttackAtFrame(0x38, t, 0, 0xAF, speed);
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x3C, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x3C, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x1E, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x46, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA8, t, 0x10, 1, speed);
            break;
        case 0xD3:
            Enemy_SetAttackAtFrame(0x94, t, 0, 0xB4, speed);
            Enemy_SetAttackAtFrame(0xB4, t, 0, 0xB5, speed);
            Enemy_SetAttackAtFrame(0xD4, t, 0, 0xB4, speed);
            Enemy_SetAttackAtFrame(0xF6, t, 0, 0xB5, speed);
            Enemy_SetAttackAtFrame(0x92, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xBA, t, 0, 0xB7, speed);
            Enemy_SetAttackAtFrame(0xD2, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xF6, t, 0, 0xB6, speed);
            Enemy_SetAttackAtFrame(0xAC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0xCC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0xEC, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x10E, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0x44, t, 0x37, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x196, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x1DE, t, 0x10, 1, speed);
            Enemy_PlaySoundAtFrame(0x92, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xB4, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xDA, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xF8, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0x126, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xB6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xD6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            Enemy_SetAttackAtFrame(0x44, t, 0, 0xA6, speed);
            Enemy_PlayVariedSoundAtFrame(0x2A, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x36, t, 0x10, 1, speed);
            Enemy_PlaySoundAtFrame(0x40, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0xAE, t, 0x10, 1, speed);
            break;
        case 0xCB:
            Enemy_SetAttackAtFrame(0x12, t, 0, 0xA5, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x16, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x24, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x44, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA0, t, 0x10, 1, speed);
            break;
        case 0x14A:
            Enemy_PlaySoundAtFrame(0xE, t, 0x32, 0, speed);
            Enemy_PlaySoundAtFrame(0x114, t, 0x14, 0, speed);
            break;
        case 0x14B:
            Enemy_PlayVariedSoundAtFrame(0x18, t, 0x30, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x28, t, 0x10, 1, speed);
            break;
        }
    }
}

/* Tells whether this machine runs the enemy (Enemy_IsRunByThisMachine). Enemy_WaitForTarget asks it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_IsRoomOwnedHere(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* Action 1 of one kind of enemy (row 1 of D_00750340, which Enemy_RunFrameSavingPlace runs every frame): on its
   first frame it hides the enemy, turns off its shadow and starts motion 0x66 on all tracks.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HideAtStart(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkCE7 = 0xFF;
        a->visible = 0; /* not drawn */
        a->castsShadow = 0;
        start_motion_on_all_tracks_set_two(a, 0x66, 0.0f, 0.0f);
        break;
    }
}

