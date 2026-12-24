/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_f1.c */
/* GAME.BIN (File 1): actor turn, approach, roam, glide, fade and relocation states. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "caterpillar_init_f1.h"
#include "game_setup.h"
#include "push_and_scripted_f1_decls.h"

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xCB0];
    u8 unkCB0;
} ActorUnnamedMembers;

s8 Grid_ClassifyPush(u8 id, Actor *o);

/* Starts action 1 with the given step.
   File 1 only. */
static inline void Char_StartAction1Step(DrawObjFull *o, u8 step) {
    o->act[0] = 1;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Settles who owns a room object several players push: an actor without an object restarts action 1 in motion 0x2050;
   one next to another pusher of the same object follows that actor's step, or (at step 3) takes the object itself.
   Returns 1 when it started an action.
   File 1 only. */
s32 Grid_SettleSharedPusher(DrawObjFull *o) {
    u8 i;
    u8 id = ((ActorUnnamedMembers *)o)->unkCB0;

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
    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ActorUnnamedMembers *)&gPlayers[i])->unkCB0) {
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
                    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the
                       other actor's step byte as an array of its own, so it is re-read after the store */
                    u8 (*steps)[0x10E0] = (u8 (*)[0x10E0])((u8 *)gPlayers + 9);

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
                if (gPlayers[i].motionKind != 8) {
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    if (o->act[2] == 3) {
        switch (Grid_ClassifyPush(id, &o->actor)) {
        case 0:
            o->status |= 0x04000000;
            Char_StartAction1Step(o, 0xB2);
            return 1;
        case 1:
            Char_StartAction1Step(o, 0xB0);
            return 1;
        case 2:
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

/* Gives up a shared room object when another player holding the same one has a lower player number: an actor without an
   object restarts action 1 in motion 0x2050; one that lost the arbitration ends step 3 by starting action 1/0xB4.
   Returns 1 when it started an action.
   File 1 only. */
s32 Char_YieldSharedGrid(DrawObjFull *o) {
    u8 i;
    DrawObjFull *other;
    ActorUnnamedMembers *v = (ActorUnnamedMembers *)o;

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

/* Joins a push of a shared room object: an actor without an object stands again in motion 0x2050, one whose flags
   word (0xF80) lacks bit 0 goes to step 0xB1. When another player already pushes the same object it follows that
   player's step 0xB2 or goes to 0xB1; otherwise the side it stands on picks step 0xB2 (and it holds the object),
   0xB0 or 0xB1. Returns 1 when it started an action.
   File 1 only. */
s32 Char_JoinSharedGridPush(DrawObjFull *o) {
    u8 i;
    u8 id = ((ActorUnnamedMembers *)o)->unkCB0;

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
    if (!(FIELD(o, u32, 0xF80) & 1)) {
        Char_StartAction1Step(o, 0xB1);
        return 1;
    }
    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ActorUnnamedMembers *)&gPlayers[i])->unkCB0) {
                {
                    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the
                       other actor's step byte as an array of its own, so it is re-read after the store */
                    u8 (*steps)[0x10E0] = (u8 (*)[0x10E0])((u8 *)gPlayers + 9);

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
                if (gPlayers[i].motionKind != 8) {
                    Char_StartAction1Step(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    switch (Grid_ClassifyPush(id, &o->actor)) {
    case 0:
        o->status |= 0x04000000;
        Char_StartAction1Step(o, 0xB2);
        return 1;
    case 1:
        Char_StartAction1Step(o, 0xB0);
        return 1;
    case 2:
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
