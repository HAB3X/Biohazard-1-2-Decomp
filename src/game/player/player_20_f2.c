/* FILE 2 ONLY | game > player > player_20_f2.c */
/* Three File 2 monster steps of the hidden action (action 5: the monster is out of sight until its moment comes) and
   a draft that restarts a monster's normal moves. Which monster the first belongs to is not known yet; the second is
   the scissortail's. Times: counts divided by gFrameStep (2 in normal play) are written in sixtieths of a second, so
   they count down once a frame at the game's 30 frames a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "game_player_f2_decls.h"
#include "player_20_f2_decls.h"

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
void Scissortail_StartMotion(ActorD *a, s32 motion);
s32 Enemy_LookForTarget(ActorD *a);
void Scissortail_ReactToTarget(ActorD *a);
void Enemy_SetSpawnSpot(ActorD *a, s32 x, s32 y);
void request_spatial_actor_sound_bank12(ActorD *a, s32 bank, s32 id);
void Sound_StartFromBank(ActorD *a, s32 bank, s32 x);
#ifdef NON_MATCHING
/* Picks step 1 for seven rolls in eight and step 0 for the eighth (the roll's low three bits all 0). Only the draft
   below (func_0070D990) uses it, to pick which normal move a monster starts over in; the game itself still runs the
   original machine code of that draft, so this copy is not in the built game.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static inline u8 Pick_Step(u16 roll) {
    u8 step = 0;

    if (roll & 7) {
        step = 1;
    }
    return step;
}
#endif

/* A monster's entrance: step 1 of its hidden action (picked from the hidden action's list of steps, after
   hold_actor_hidden_until_scene_ready). Runs once a frame; the player sees it appear at its spawn spot and play its
   entrance animation (motion 0x19).
   Pieces: 0 shows it, sets event flag 0x43 (unless set), plays sounds 0x34 and 0x4A and starts the animation; 1 waits
   for the animation to end, notes 3 as its hidden step in its enemy set (and sends 3 to the other players' machines),
   goes on to action 5 step 2 and sets event flag 0x7A (unless set). Walls do not stop it while it runs.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7F70(ActorD *a) {
    s32 slot;

    a->moveFlags |= 1; /* for this frame: walls do not stop it */
    a->unkCB0 |= 0x301; /* three more of its flags on (1, 0x100 and 0x200; what they do is not known yet) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->motion = -1;
        a->visible = 1; /* drawn */
        Enemy_SetSpawnSpot(a, 2, 1);
        if (!(D_0048FFF8[0] & 8)) {
            EvFlag_PutAsOurs(0x43, 1);
        }
        request_spatial_actor_sound_bank12(a, 0x34, 0);
        Actor_ChangeMotionSlow(a, 0x19, 0.0f);
        a->contactFlags &= 0xFE;
        Sound_StartFromBank(a, 0x4A, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            a->unkC48 = 3;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 3;
            Enemy_SendChangedMessage(a, 0x32, slot, 3);
            Actor_SetAction(a, 5, 2);
            if (!(D_0048FFFC[0] & 0x04000000)) {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        break;
    }
}

/* The scissortail coming back: step 2 of its hidden action (picked from the scissortail's list of hidden steps, run
   by Actor_UpdateInvulnerable). Runs once a frame; the player sees it reappear with full health and play motion 8 for
   3 seconds. Pieces: 0 shows it in full colour, restores its health, marks its enemy set as alive, forgets its
   targets and sets a 3-second wait (180 sixtieths of a second, divided by gFrameStep so it counts down once a frame);
   1 counts the wait down, then goes for a target if it sees one (Scissortail_ReactToTarget) or picks its next step,
   and notes in its enemy set that it is no longer hidden (told to the other players' machines).

   Games: File 2 only.
   Versions: Japanese. */
void func_0062D980(ActorD *a) {
    s16 left;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Scissortail_StartMotion(a, 8);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        /* four of its one-byte records set to 0xFF, the game's "none" (what each holds is not known yet) */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->timer1 = 0xB4 / gFrameStep;
        a->hp = a->maxHp;
        Enemy_SendChangedMessage(a, 8);
        a->unkC4C = 0;
        slot = a->set;
        gEnemySets[slot].dead = 0;
        Enemy_ForgetTargets(a, slot);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            if (Enemy_LookForTarget(a) != 0) {
                Scissortail_ReactToTarget(a);
            } else {
                reroll_actor_step(a);
            }
            a->unkC48 = 0;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 0;
            Enemy_SendChangedMessage(a, 0x32, slot);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#ifdef NON_MATCHING

/* Draft (does not rebuild the original yet). Unless the monster is dying or hit (Enemy_CheckDeathOrHit), keeps its
   action and step, then starts it over in normal moves (action 1) at step 1 (seven times in eight) or step 0, and
   tells the others (message 1), when any of these holds: another player's machine runs its room; a count the monster
   keeps (its field unkD24, not known yet) is above 0; or a test of the monster (Enemy44_AnswerNearestPlayer)
   answers no. Nothing in the built game shows when it runs.
   Code note: 4 machine words still differ from the original, only in which of the processor's working slots
   (registers) hold the step; the game plays the same.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070D990(ActorF2 *a) {
    u8 local;

    if (Enemy_CheckDeathOrHit(a) == 0) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        local = gGamePlayerNo[0];
        if (local != get_first_room_owner(a->room) || ((ActorAltF2 *)a)->unkD24 > 0 ||
            Enemy44_AnswerNearestPlayer(a) == 0) {
            a->act[0] = 1;
            a->act[1] = Pick_Step(random_number(1));
            a->act[2] = 0;
            a->act[3] = 0;
            Enemy44_SetStepTimer(a);
            a->unkC54 = 1;
        }
    }
}
#endif
