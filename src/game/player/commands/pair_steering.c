// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > commands > pair_steering.c */
/* Helping a hurt friend along: what the character who carries does when the player moves the stick and presses buttons.

   In the game one character can take another, who is badly hurt, on its shoulder and walk with them. This file is the
   carrier's side: turning the controls into the next step. The helper's first step (0x97, putting the other's arm over
   its shoulder) is in shoulder_partner.c; the held one's side is Char_StepBeingRevived (char_step_being_revived_f1.c in
   File 1).

   How to read it: act[0] is the character's action (1 is "moving about normally"), act[1] the step of that action, and
   act[2] how far through the step it is. Walking as a pair has its own steps of action 1; their numbers have names just
   below.

   How the games differ: File 2 checks more before going on, and lets Cindy start her own action with the aim button.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "shoulder_partner.h"
#include "player_movement.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/character.h"
#include "enums/condition.h"

/* The helper's steps of action 1 while it holds up a character it helped off the floor (that character's side is
   Char_StepBeingRevived, steps 0xA3 to 0xAD). The names say what the stick asks for. 0xA1 is also one of them (the
   code below only watches the carried one during it); it has no name yet. */
#define PAIR_STAND 0x98
#define PAIR_TURN_RIGHT 0x99
#define PAIR_TURN_LEFT 0x9A
#define PAIR_FORWARD 0x9B
#define PAIR_FORWARD_RIGHT 0x9C
#define PAIR_FORWARD_LEFT 0x9D
#define PAIR_BACK 0x9E
#define PAIR_BACK_RIGHT 0x9F
#define PAIR_BACK_LEFT 0xA0
#define PAIR_LET_GO 0xA2 /* letting the carried one down */
#define PAIR_USE 0xB5    /* the action button: use what is near, still as a pair */
#define PAIR_DOOR 0xDD   /* going through a door or the like as a pair */

/* The three short-hands below end the function: each one has a "return 1" inside, which answers "the step was
   changed".

   Goes to another step of action 1, from its first part.
   Both games. */
#define GO_TO(o, step)                                                         \
    start_step(o, 1, step);                                                    \
    return 1

/* The same, from its third piece (act[2] = 2): the pair is walking already, so the step's opening is skipped. */
#define GO_ON_TO(o, step)                                                      \
    (o)->act[0] = 1;                                                           \
    (o)->act[1] = step;                                                        \
    (o)->act[2] = 2;                                                           \
    (o)->act[3] = 0;                                                           \
    Char_SaveStart(o);                                                         \
    return 1

/* Lets go of the carried one at once: the let-go step, at its finishing piece (0xFF). */
#define LET_GO(o)                                                              \
    (o)->act[0] = 1;                                                           \
    (o)->act[1] = PAIR_LET_GO;                                                      \
    (o)->act[2] = 0xFF;                                                        \
    (o)->act[3] = 0;                                                           \
    Char_SaveStart(o);                                                         \
    return 1

/* Cindy can start her own action (action 2, step 0x25) with the aim button without letting go. File 2 only; in File 1
   this is empty. */
#ifdef VERSION_F2
#define START_CINDYS_OWN(o)                                                    \
    if ((o)->character == CHARACTER_CINDY && ((o)->ctrl.pressed & CTRL_AIM)) { \
        start_step(o, 2, 0x25);                                                \
        return 1;                                                              \
    }
#else
#define START_CINDYS_OWN(o)
#endif

/* Steers a character who is carrying someone on its shoulder.

   What the player sees: with a friend on your shoulder you can walk forward and back, turn, and use doors and things,
   all slowly. Pressing run lets the friend down. So does being in danger yourself, or the friend going away or starting
   something else.
   When the game runs it: once a frame for the carrier, before its step runs.
   In: o, the carrier. Its controls are in o->ctrl: "cur" is what is held now, "pressed" what was pressed this frame.
   Out: 1 when it changed the carrier's step (the caller then starts the new step), 0 when the step stays.

   The step map (names from the list above):
        PAIR_STAND                         standing; the stick starts a walk or a turn
        PAIR_TURN_LEFT, _RIGHT             turning on the spot
        PAIR_FORWARD, _LEFT, _RIGHT        walking forward, straight or curving
        PAIR_BACK, _LEFT, _RIGHT           walking back, straight or curving
        0xA1                               watched only: let go if the carried one has stopped being carried
        PAIR_LET_GO                        letting the carried one down
        PAIR_USE                           the action button was pressed: use what is near
        PAIR_DOOR                          going through a door as a pair

   @bug (in the original game): in the steps that go on without a carried one (PAIR_USE, PAIR_DOOR), the carried one's
   action is read all the same with no carried one to read it from, so it reads the console's memory near the
   start (byte 8). On the PS2 that does no harm.

   It is the control check of action 1, steps 0x98 to 0xA2, 0xB5 and 0xDD, in both games' control-check tables
   (D_006DDB30 in File 1, D_0071ED30 in File 2).
   Name: worked out from what it does.
   Code note (match): the "switch" blocks with one case stand for plain "if" tests; written as plain tests the code
   does not rebuild the original.

   How the games differ: where the games differ is marked below.

   Games: Both games.
   Versions: Japanese. */
s32 Char_SteerPair(DrawObjFull *o) {
    DrawObjFull *link = Char_GetLinked(o); /* the one on its shoulder, or NULL (nobody) */

/* First, is the pair still a pair? File 2's checks. */
#ifdef VERSION_F2
    /* Nobody on the shoulder: let go, unless the step is one that goes on alone (PAIR_USE, PAIR_DOOR). */
    if (link == NULL) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case PAIR_USE:
            case PAIR_DOOR:
                break;
            default:
                LET_GO(o);
            }
            break;
        default:
            LET_GO(o);
        }
    }
    /* The carried one must be in action 1 and not in its step 0xAD (the carried one's steps are 0xA3 to 0xAD); if not,
       let go, unless in PAIR_DOOR or PAIR_USE. The "case 1" runs on into "default" on purpose. */
    switch (link->act[0]) {
    case 1:
        if (link->act[1] != 0xAD) {
            break;
        }
    default:
        if (o->act[1] != PAIR_DOOR && o->act[1] != PAIR_USE) {
            LET_GO(o);
        }
        break;
    }
    /* The carried one must still name this character as its carrier. */
    if (Char_GetLinked(link) != o) {
        LET_GO(o);
    }
    /* A player's character: something in the way stops everything else this frame. */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
#else
    /* File 1's checks: the same three, written as ifs, and each lets the let-go step itself carry on. */
    if (link == NULL) {
        switch (o->act[1]) {
        case PAIR_LET_GO:
        case PAIR_USE:
        case PAIR_DOOR:
            break;
        default:
            LET_GO(o);
        }
    }
    if (link->act[0] != 1 || (link->act[0] == 1 && link->act[1] == 0xAD)) {
        if (o->act[1] != PAIR_DOOR && o->act[1] != PAIR_USE && o->act[1] != PAIR_LET_GO) {
            LET_GO(o);
        }
    }
    if (Char_GetLinked(link) != o && o->act[1] != PAIR_LET_GO) {
        LET_GO(o);
    }
#endif
    /* A player's character (except in PAIR_DOOR): trigger zones and standing idle are checked first; if one of them
       changed the step, stop here. */
    if (o->act[1] != PAIR_DOOR && o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[1]) {
    /* The step with no name yet: from its third piece on, let go (and clear the "paired" status flag) if the carried
       one has left action 1 or is in none of the carried steps 0xA3 to 0xAD. */
    case 0xA1:
        if (o->act[2] >= 2) {
            if (link->act[0] != 1) {
                o->status &= ~STATUS_PAIRED;
                LET_GO(o);
            }
            switch (link->act[1]) {
            case 0xA3:
            case 0xA4:
            case 0xA5:
            case 0xA6:
            case 0xA7:
            case 0xA8:
            case 0xA9:
            case 0xAA:
            case 0xAB:
            case 0xAC:
            case 0xAD:
                break;
            default:
                o->status &= ~STATUS_PAIRED;
                LET_GO(o);
            }
        }
        break;
    case PAIR_STAND:
        /* Standing. In danger (health state): let the friend down. */
        if (o->condition == CONDITION_DANGER) {
            GO_TO(o, PAIR_LET_GO);
        }
/* A computer-run partner offline lets the friend down too (File 2: unless its helping wait, the number at 0x10D6
   that maintain_reference_interaction sets, still runs). */
#ifdef VERSION_F2
        if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc && o->f2_unk10D6 == 0) {
            GO_TO(o, PAIR_LET_GO);
        }
#else
        if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc) {
            GO_TO(o, PAIR_LET_GO);
        }
#endif
        /* The buttons and the stick, in this order: action button, Cindy's aim (File 2), run (let go), then forward,
           back, right, left. */
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            GO_TO(o, PAIR_USE);
        }
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, PAIR_FORWARD);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, PAIR_BACK);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_TO(o, PAIR_TURN_RIGHT);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_TO(o, PAIR_TURN_LEFT);
        }
        break;
    case PAIR_TURN_RIGHT:
        /* Turning right: run lets go; forward or back starts walking; letting the stick go stands still. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, PAIR_FORWARD);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, PAIR_BACK);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_TO(o, PAIR_STAND);
        }
        break;
    case PAIR_TURN_LEFT:
        /* Turning left: the same. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, PAIR_FORWARD);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, PAIR_BACK);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_TO(o, PAIR_STAND);
        }
        break;
    case PAIR_FORWARD:
        /* Walking forward: run lets go; no "forward" stands still; right or left curves the walk. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_ON_TO(o, PAIR_FORWARD_RIGHT);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_ON_TO(o, PAIR_FORWARD_LEFT);
        }
        break;
    case PAIR_FORWARD_RIGHT:
        /* Forward and right: run lets go; no "forward" stands; back walks back; no "right" walks straight on. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, PAIR_BACK);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_ON_TO(o, PAIR_FORWARD);
        }
        break;
    case PAIR_FORWARD_LEFT:
        /* Forward and left: the same, with left. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, PAIR_BACK);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_ON_TO(o, PAIR_FORWARD);
        }
        break;
    case PAIR_BACK:
        /* Walking back: run lets go; no "back" stands; right or left curves the walk. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_ON_TO(o, PAIR_BACK_RIGHT);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_ON_TO(o, PAIR_BACK_LEFT);
        }
        break;
    case PAIR_BACK_RIGHT:
        /* Back and right: run lets go; no "back" stands; forward walks forward; no "right" walks straight back. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, PAIR_FORWARD);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_ON_TO(o, PAIR_BACK);
        }
        break;
    case PAIR_BACK_LEFT:
        /* Back and left: the same, with left. */
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, PAIR_LET_GO);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, PAIR_STAND);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, PAIR_FORWARD);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_ON_TO(o, PAIR_BACK);
        }
        break;
    case PAIR_USE:
        /* Using something: in the step's piece 3, see whether the action button does anything here. */
        switch (o->act[2]) {
        case 3:
            if (Char_CheckActionButton(o)) {
                return 1;
            }
            break;
        }
        break;
    case PAIR_DOOR:
        /* At a door: in piece 3, ask to go through; if a zone takes the character, tell the other players' machines. */
        switch (o->act[2]) {
        case 3:
            o->doorPending = 1;
            if (Char_DoZoneAction(o, 0)) {
                Char_SendUpdate(o, 3);
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}
