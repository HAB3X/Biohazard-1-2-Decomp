/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_f1.c */
/* File 1's control checks for pushing a heavy object (a box or a shelf) with other characters. Each runs beside one
   step of action 1 (the character's normal moving about; act[1] is the step), from File 1's control-check table
   D_006DDB30 (game_ptr_tables_f1.c): step 0xAF (at the object), step 0xB2 (pushing together) and step 0xB4 (ending a
   push). They decide who leads the push and which push step comes next.

   Words used here: unkCB0 (the byte at 0xCB0 of the character) is the object's slot in gRoomObjects, the room's
   object list (0 when there is none; character.h calls it pushObject). The mark 0x4000000 in a character's status is
   PUSH_LEADER: this character moves the object and the others follow it. Motion
   kind 8 is pushing. Grid_ClassifyPush (objects.c) answers 0 when the object can move the way the character faces, 1
   when it cannot move (gone, or blocked), 2 when it already moves another way, 3 or 4 for two object flags (0x20 and
   2; what they are is not known yet). Steps (written in hex, base 16): 0xAF at the object, 0xB0 shoves with a sound,
   0xB1 sends message 4 and stands, 0xB2 pushes together, 0xB4 ends the push.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "caterpillar_init_f1.h"
#include "game_setup.h"
#include "push_and_scripted_f1_decls.h"
#include "ctrl_bits.h"

/* The member these checks read that object.h does not name: unkCB0, the pushed object's slot (pushObject). */
typedef struct {
    u8 pad0[0xCB0];
    u8 unkCB0;
} ActorUnnamedMembers;

s8 Grid_ClassifyPush(u8 id, Actor *o);

/* Puts the character in action 1 (normal moving about) at the given step, from its first piece, and remembers where it
   stands. The push checks below call it whenever they move the character on to its next push step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline void Char_StartAction1Step(DrawObjFull *o, u8 step) {
    o->act[0] = 1;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* File 1's control check for step 0xAF of action 1 (the character at an object it is about to push). It decides the
   next push step: follow another pusher of the same object, or, once the animation reaches piece 3, push alone.

   What the player sees: the character joins a push another player leads, or, alone, pushes, shoves or lets go.
   When the game runs it: once a frame beside step 0xAF.
   In: o, the character. Out: 1 when it started a new step (the old step ends), else 0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_SettleSharedPusher(DrawObjFull *o) {
    u8 i;
    u8 id = ((ActorUnnamedMembers *)o)->unkCB0;

    /* the object is gone: stand again */
    if (id == 0) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return 1;
    }
    /* another character already leads the push of this object (PUSH_LEADER): ask the object how it can move */
    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ActorUnnamedMembers *)&gPlayers[i])->unkCB0) {
                /* 1 to 3 (it cannot move, or moves another way, or has object flag 0x20, not known yet): give up
                   (step 0xB1); 0 and 4 go on */
                switch (Grid_ClassifyPush(id, &o->actor)) {
                case 0:
                    break;
                case 1:
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                case 2:
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                case 3:
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                case 4:
                    break;
                }
                {
                    /* steps[i][0] is player i's step (act[1]): each player's record is 0x10E0 bytes (4320) long,
                       and the step sits 9 bytes into it. match: (kept this way to rebuild the original exactly) the
                       game reads the other player's step afresh after setting its own, so the code reaches it
                       through this list of steps */
                    u8 (*steps)[CHARACTER_SIZE] = (u8 (*)[CHARACTER_SIZE])((u8 *)gPlayers + 9);

                    /* the leader is pushing (step 0xB2): push with it */
                    switch (steps[i][0]) {
                    case 0xB2:
                        o->act[0] = 1;
                        o->act[1] = steps[i][0];
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o); /* remember where it stands as this begins */
                        return 1;
                    }
                }
                /* the leader is not pushing (motion kind 8) any more: give up (step 0xB1) */
                if (gPlayers[i].motionKind != 8) {
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    /* nobody else leads: once the animation reaches piece 3, the object's answer picks the step */
    if (o->act[2] == 3) {
        switch (Grid_ClassifyPush(id, &o->actor)) {
        case 0: /* it can move: lead the push (step 0xB2) */
            o->status |= 0x04000000; /* PUSH_LEADER: it leads the push */
            Char_StartAction1Step(o, 0xB2);
            return 1;
        case 1: /* it cannot move: shove with a sound (step 0xB0) */
            Char_StartAction1Step(o, 0xB0);
            return 1;
        case 2: /* 2 to 4: it moves another way or cannot be pushed now: stop pushing (step 0xB1) */
            Char_StartAction1Step(o, 0xB1);
            return 1;
        case 3:
            Char_StartAction1Step(o, 0xB1);
            return 1;
        case 4:
            Char_StartAction1Step(o, 0xB1);
            return 1;
        }
    }
    return 0;
}

/* File 1's control check for step 0xB2 of action 1 (pushing together). Two players may both lead the push of one
   object; the one with the higher player number gives up leading. When the push animation reaches piece 3, the push
   ends (step 0xB4).

   What the player sees: two players push one object together; one of them keeps leading it, and the push ends when
   the animation does.
   When the game runs it: once a frame beside step 0xB2.
   In: o, the character. Out: 1 when it started a new step, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_YieldSharedGrid(DrawObjFull *o) {
    u8 i;
    DrawObjFull *other;
    ActorUnnamedMembers *v = (ActorUnnamedMembers *)o;

    /* the object is gone: stand again */
    if (v->unkCB0 == 0) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return 1;
    }
    /* two leaders of one object (both with PUSH_LEADER, 0x04000000, in their status): the one with the higher player
       number stops leading */
    if (o->status & 0x04000000) {
        for (i = 0; i < gCharacterCount; i++) {
            if (o->kind != i) {
                other = &gPlayers[i];
                if ((other->status & 0x04000000) && v->unkCB0 == ((ActorUnnamedMembers *)other)->unkCB0
                        && other->kind < o->kind) {
                    o->status &= ~0x04000000;
                }
            }
        }
    }
    /* the push animation reached piece 3: end the push (step 0xB4) */
    if (o->act[2] == 3) {
        o->act[0] = 1;
        o->act[1] = 0xB4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 1's control check for step 0xB4 of action 1 (ending a push). While the player still holds forward, the
   character pushes again: it follows another pusher of the same object, or the object's answer picks the next step.

   When the game runs it: once a frame beside step 0xB4.
   In: o, the character. Out: 1 when it started a new step, else 0.
   What the player sees: holding forward keeps the object moving, alone or behind the player who leads; letting go
   ends the push (step 0xB1, the character stands).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_JoinSharedGridPush(DrawObjFull *o) {
    u8 i;
    u8 id = ((ActorUnnamedMembers *)o)->unkCB0;

    /* the object is gone: stand again */
    if (id == 0) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return 1;
    }
    /* Forward let go: stop pushing (step 0xB1). */
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        Char_StartAction1Step(o, 0xB1);
        return 1;
    }
    /* another character leads the push of this object (PUSH_LEADER, 0x04000000, in its status): follow it */
    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ActorUnnamedMembers *)&gPlayers[i])->unkCB0) {
                {
                    /* steps[i][0] is player i's step (act[1]): each player's record is 0x10E0 bytes (4320) long,
                       and the step sits 9 bytes into it. match: (kept this way to rebuild the original exactly) the
                       game reads the other player's step afresh after setting its own, so the code reaches it
                       through this list of steps */
                    u8 (*steps)[CHARACTER_SIZE] = (u8 (*)[CHARACTER_SIZE])((u8 *)gPlayers + 9);

                    /* the leader is pushing (step 0xB2): push with it */
                    switch (steps[i][0]) {
                    case 0xB2:
                        o->act[0] = 1;
                        o->act[1] = steps[i][0];
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o); /* remember where it stands as this begins */
                        return 1;
                    }
                }
                /* the leader is not pushing (motion kind 8) any more: give up (step 0xB1) */
                if (gPlayers[i].motionKind != 8) {
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    /* nobody else leads: the object's answer picks the step */
    switch (Grid_ClassifyPush(id, &o->actor)) {
    case 0: /* it can move: lead the push (step 0xB2) */
        o->status |= 0x04000000; /* PUSH_LEADER: it leads the push */
        Char_StartAction1Step(o, 0xB2);
        return 1;
    case 1: /* it cannot move: shove with a sound (step 0xB0) */
        Char_StartAction1Step(o, 0xB0);
        return 1;
    case 2: /* 2 to 4: it moves another way or cannot be pushed now: stop pushing (step 0xB1) */
        Char_StartAction1Step(o, 0xB1);
        return 1;
    case 3:
        Char_StartAction1Step(o, 0xB1);
        return 1;
    case 4:
        Char_StartAction1Step(o, 0xB1);
        return 1;
    }
    return 0;
}
