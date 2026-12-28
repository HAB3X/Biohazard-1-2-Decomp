/* FILE 2 ONLY | game > player > player_47_f2.c */
/* File 2's own copy of action 1's steps 0x21 and 0x22 (a character plays a short list of animations, then stands),
   and the first two phases of an NPC's talk (func_007037C0 in player_36_f2.c runs one phase a frame).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "actor_f2.h"
#include "game_player_types.h"
#include "hurt_terminal_step.h"
#include "player_47_f2_decls.h"

/* One motion of a list (motion 0xFFFF ends it). */

/* The next entry of the character's animation list, kept at byte 0xBA4 of the character.
   Code note: match: (kept this way to rebuild the original exactly) the place is worked out by hand from the
   character's address; reading it by name builds shorter code than the original. */
#define REC(o) (*(MotRec **)((s32)(o) + 0xBA4))

/* Puts the character back in action 1 with the idle motion 0x2050. */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->motionKind = 0; \
    (o)->actionFlags &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    Actor_SetTrackRestartMarks(o)

void Npc_SaveRecordPlace(void);

/* Action 1's steps 0x21 and 0x22 in File 2 (entries of the step table jtbl_006DED10): the character plays a short
   list of animations one after another, then stands. Step 0x21 plays the list kept in D_006DF0A0 and step 0x22 the one
   in D_006DF0C0 (others see motion kinds 0x12 and 0x13, not named yet); each entry is an animation number with the
   frame to start at and how many animation frames to blend over, and the number 0xFFFF (65,535) marks the end of a
   list. Which moves of the game these are is not known yet. Walls do not stop it and nothing can hit it meanwhile.
   Runs every frame while the character is in the step.
   Pieces (act[2]): 0 to 2 run straight on into each other on the first frame (no break): set up, pick the list,
   start its first animation; 3 plays it, turning the character by a stored turn (unkC4E) while its timer (timer0)
   lasts; 4 starts each next animation as the one before ends; 5 stands again (action 1, step 0, the standing
   animation 0x2050). For a character another machine runs, the stored turn and its timer start at 0 here, so there
   it turns only if a message from its own machine sets them (not shown here).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void actor_action_one_states21_22_motion(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
    case 1:
        o->act[2]++; /* on to the next piece */
        switch (o->act[1]) {
        case 0x21:
            o->motionKind = 0x12; /* what others see it doing: number 0x12 (not named yet) */
            FIELD(o, MotRec *, 0xBA4) = D_006DF0A0;
            break;
        case 0x22:
            o->motionKind = 0x13; /* what others see it doing: number 0x13 (not named yet) */
            FIELD(o, MotRec *, 0xBA4) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, (s16)REC(o)->motion, REC(o)->start, REC(o)->blend);
        FIELD(o, MotRec *, 0xBA4) += 1;
        if (o->kind != gGame.playerNo) {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
        }
        break;
    case 3:
        if (o->timer0 != 0) {
            o->timer0--;
            o->rot[1] += *(s16 *)o->unkC4E;
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if (REC(o)->motion == 0xFFFF) {
                o->act[2]++; /* on to the next piece */
            } else {
                Char_StartMotion(o, (s16)REC(o)->motion, REC(o)->start, REC(o)->blend);
                FIELD(o, MotRec *, 0xBA4) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Moves an NPC's conversation on to its next phase (the NPC keeps its phase number in scriptPhase) and clears three of
   the NPC's numbers that the phases use (at 0xFEC, 0xFEE and 0xFEF; what each holds is not known yet). Called by the
   two phases below.

   Games: File 2 only.
   Versions: Japanese. */
static void func_00703840(ActorF2 *a) {
    a->unkFEC = 0;
    a->scriptPhase++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Phase 0 of an NPC's conversation: the NPC waits for the story to reach the talk. Each frame it sets the NPC's status
   bit 0x4000 (what it does is not known yet) and puts it in state 0 (ActorF2_EnterState); once story flag 0x400 of the
   second word of the world's flags (gWorldState.flags[1]) is set, it goes on to phase 1 and saves where the NPC stands
   in its record (Npc_SaveRecordPlace). What the player sees then is phase 1's work. Runs once a frame from the NPC's
   phase list (func_007037C0 in player_36_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_StartConversation(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    ActorF2_EnterState(a, 0);
    if (gWorldState.flags[1] & 0x400) {
        func_00703840(a);
        Npc_SaveRecordPlace();
    }
}

/* Phase 1 of an NPC's conversation: sets the NPC up for it and goes on. It makes the NPC safe from every hit (status
   bit 0x10000000, which also stops its health changing, and a no-hit timer that never runs out), lets walls stop it
   again, sets six of its numbers (listed below; what each does is not known yet), puts it in state 8 and sets its
   health to 2 (why 2 is not known yet), then goes on to phase 2 and saves where it stands in its record. Runs once,
   from the NPC's phase list (func_007037C0 in player_36_f2.c).

   Games: File 2 only.
   Versions: Japanese. */
void func_007038F0(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    a->moveFlags &= ~1; /* walls stop it again */
    a->unkBB8 |= 0x10000000; /* safe from hits and health changes */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* six numbers of the conversation (what each does is not known yet) */
    a->unkFF0 = 0x65B;
    a->unkFF2 = 0;
    a->unk1167 = 1;
    a->unkFE8 = 1;
    a->unkFD3 = 0xFF;
    ActorF2_EnterState(a, 8);
    a->hp = 2;
    func_00703840(a);
    Npc_SaveRecordPlace();
}
