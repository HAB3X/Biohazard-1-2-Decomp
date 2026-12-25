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

/* The every-frame update of enemy type 34 (not named yet; File 2's enemy update table gives this function to that
   type). It measures the distance and angle to its target, runs the function of its current action (D_00715C60: 0
   start, 1 wait looking for a target, 2 a second action), marks it as one that players and computer partners no
   longer aim at once its health is gone, and, online, sends what changed to the other players' machines. Nothing can
   hit it and it is not put on the floor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameByAction(Thing *t) {
    void *target;

    t->moveFlags = 0x17; /* this frame: walls do not stop it, it keeps its floor, nothing hits it, and bit 0x10 */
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
        t->enemyFlags |= 0x201; /* mark 1: players' aim skips it; mark 0x200: partners' aim skips it too */
    } else {
        t->enemyFlags &= ~0x201;
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Switches enemy type 34 (not named yet) to a new action, remembers the old one and clears the steps and its two
   counts. For action 1 (waiting) it also picks a random variant (0 to 3), sets its second count to 1 or 2 by that
   variant, and sets a wait of 60 to 119 sixtieths of a second (one to two seconds; dividing by gFrameStep turns it
   into frames). Online it then sends event 0x18 (a new action) to the other players' machines. Its actions 0 and 2
   (Enemy_StartLurking, Enemy_StepLungeOut), its waiting action (Enemy_WaitLookingForTarget) and
   Enemy_StepOrDieByHealth call it.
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
    if (t->act[0] == 1) { /* waiting: a random variant and a random wait */
        t->act[3] = random_number(1) & 3;
        *(s16 *)t->unkC = ((t->act[3] >> 1) & 1) + 1; /* 1 for variants 0 and 1, 2 for 2 and 3 */
        t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
    }
    t->tellOthers = 0x18; /* (online) send event 0x18, its new action */
}

/* Action 2 of enemy type 51 (not named yet; row 2 of its action table D_007173F0, which Enemy_RunActionTableAndTell
   runs every frame). Nothing can hit it. Each frame it first runs Enemy_FireAtShotSpots (what that does is not known
   yet). Only the machine whose player owns the enemy's room counts its wait down, and only in step 0; when the wait
   runs out it makes the enemy's next move (Enemy_PickShotSpots; which move the player sees is not known yet), sets a
   new wait of 180 to 299 sixtieths of a second (three to five seconds; dividing by gFrameStep turns it into frames)
   and tells the other players' machines.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TickWaitAsRoomOwner(Thing *t) {
    u8 me;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Enemy_FireAtShotSpots(t); /* (what this does is not known yet) */
    me = gGame.playerNo;
    if (me == get_first_room_owner(t->room) && t->act[1] == 0) {
        if (--*(s16 *)t->unk10 < 0) {
            Enemy_PickShotSpots(t);
            *(s16 *)t->unk10 = (random_number(1) % 0x78 + 0xB4) / gFrameStep;
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    }
}

/* The job that offers the player a fact item to file (job kind 0 of the item jobs, D_00718820), every frame while it
   lives. File 2's facts are collectable notes: the results screen counts how many were filed (D_00490109).
   It waits while the player is busy and holds the player still (reaction 5) while it asks a yes/no question with the
   item's name and the prompt lines. On yes it adds the item to the list of filed facts (D_00491166), takes the item's
   marker away and shows text line 0x1F for 60 frames (2 seconds at 30 a second). At the end the player gets reaction
   0 (moving about again).
   Steps: 0 start the choice; 1 ask; 2 file the fact; 3 end.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Item_RunTextTask(Job *task) {
    ItemTextData *d = (ItemTextData *)task->args;
    char text[256];
    DrawObjFull *player;
    char *name;

    Job_WaitIfPlayerBusy((u8 *)task, 3, 1);
    /* the game's hold-everything mark is on (set_control_gate_4bae8d): end the job now */
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3; /* the step to come back to: the end */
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
        /* 2: still waiting, but dropped if the player goes into another room (1 would not be) */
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

/* Finds the character's running job of kind 2 in the item jobs (D_00718820; that kind runs Job_RunClaimSteps, kept in
   D_00718828), marks it (its byte 7 set to 1, which that job reads; what it does there is not known yet) and runs one
   more step of it (func_00590010). Offline every character has its own job list; online the local player's list
   (row 0) is used. Several player steps call it when they finish a move: Char_AlignAction30ToGoal,
   delay_action3d_motion and four more that have no name yet.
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

/* Does nothing: what zone kind 10 does when a character touches it (row 10 of the zones' touch table D_006D6D00; a
   zone is an invisible area of the room that does something when touched).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollisionProxy_DoNothingForType10(void) {
}

/* Each frame of the flash light that Light_SpawnFollowFlash makes at a character (an orange glow): runs its flicker
   and fade (Task_FlickerThenFadeLight). Nothing in the C code calls Light_SpawnFollowFlash yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_005A90B0(void *task) {
    Task_FlickerThenFadeLight(task);
}

/* A short per-player timer: when a character uses a healing item or takes a hit, func_0068FCB0 starts this task and
   sets that player's count (D_3134E4, one count per player) to 15. Each frame the task takes one off (15 frames, half
   a second at 30 a second) and ends the frame after it runs out. It also ends at once when its character is gone or
   has no health left, or when the room camera has a special view (D_003AEF75). While it runs, func_0068FCB0 starts no
   second one for that character.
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

/* Plays what goes with each animation of enemy type 41 (caprado's notes call it the Tyrant; not confirmed) as the
   listed frames of the animation pass: sounds, footsteps and attacks. Each case is one animation (its number). How to
   read a line:
   - Enemy_PlayVariedSoundAtFrame(frame, t, sound, ...) plays sound row `sound` of the enemy's sounds when the
     animation passes `frame` (an animation frame, 30 a second at normal speed); where it answers 1, a footstep sound
     follows (Actor_PlayKindSound);
   - Enemy_PlaySoundAtFrame(frame, t, sound, ...) plays a sound at that frame;
   - Enemy_SetAttackAtFrame(frame, t, 0, sound) switches its attack on at that frame (it can hurt what it touches)
     with that sound; (frame, t, 2, 0) switches it off.
   Every form but form 1 plays the first list; in animation 0x82 the attack's sound depends on its action (7 and 8
   have their own). Form 1 plays the second list: the same frames, its own sounds, no footsteps. It is row 41 of the
   animation-event table D_00718320, run every frame the enemy moves.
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
            /* in actions 7 and 8 the attack starts with sound 0x3D, in the others with 0x2B */
            if (t->unk8 == 7 || t->unk8 == 8) {
                Enemy_SetAttackAtFrame(0x14, t, 0, 0x3D, speed);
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
        /* form 1: the same motions with sounds of its own and no footsteps */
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

/* Answers 1 when this console runs the enemy: always in a game played alone, and online only when this console's
   player owns the enemy's room (Enemy_IsRunByThisMachine) - which is why the name speaks of the room. Else 0.
   Enemy_WaitForTarget asks it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_IsRoomOwnedHere(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* Action 1 of enemy type 62 (not named yet; row 1 of its action table D_00750340, which Enemy_RunFrameSavingPlace
   runs every frame): on its first frame it hides the enemy, turns off its shadow, sets its byte 0xCE7 to 0xFF (what
   that does is not known yet) and starts animation 0x66 on every animation layer; later frames do nothing. The
   player does not see it until another action shows it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HideAtStart(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkCE7 = 0xFF; /* (what this does is not known yet) */
        a->visible = 0; /* not drawn */
        a->castsShadow = 0;
        start_motion_on_all_tracks_set_two(a, 0x66, 0.0f, 0.0f);
        break;
    }
}

