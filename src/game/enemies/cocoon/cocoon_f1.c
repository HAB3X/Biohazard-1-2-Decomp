/* FILE 1 ONLY | game > enemies > cocoon > cocoon_f1.c */
/* The moth cocoon that holds a victim (enemy type 38), File 1. It is scenery that takes part in one event: it hangs
   there, the event opens it, and it fades away.

   How to read it: o->act[0] is the cocoon's action (0 set up, 1 its event, 3 fading out, 4 hidden) and act[1] the step
   of the event. The game calls Cocoon_Update once a frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "enemy.h"
#include "room.h"
#include "savedtarget.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "actor_step.h"
#include "game_enemies_cocoon_decls.h"
#include "cocoon_f1_decls.h"

/* The cocoon's list of functions, one for each action. */
typedef struct {
    void (*fn[5])(DrawObjFull *o);
} StateTable;
extern StateTable D_006D57B0;
void Cocoon_OpenAfterDelay(DrawObjFull *o);

void Cocoon_PlayAndFade(DrawObjFull *o);
void Cocoon_ShowOpenedParts(DrawObjFull *o);

/* Runs the cocoon for one frame: calls the function for its action.

   What the player sees: whatever the cocoon is doing: hanging, opening, fading, or nothing once it is gone.

   When the game runs it: once a frame for each cocoon.
   In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_Update(DrawObjFull *o) {
    /* The game's data holds the cocoon's list of five action functions (D_006D57B0): set up, its event, (none),
       fading out, hidden. The original copies the list each frame before using it. */
    StateTable states = D_006D57B0;

    states.fn[o->act[0]](o);
}

/* Action 0: sets the cocoon up when the room loads.

   What the player sees: the cocoon hangs in the room, waiting for its event; if the event has already happened, the
   cocoon is not there.
   When the game runs it: once, on the cocoon's first frame.
   In: t, the cocoon. Out: nothing; it is in action 1 (waiting for its event) or 4 (hidden).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_Init(Thing *t) {
    t->act[0] = 1; /* action 1: its event */
    t->visible = 1; /* drawn */
    t->moveFlags = 0x13; /* walls do not stop it (1), it keeps its floor (2), and 0x10 (not known yet) */
    t->noFloor = 1; /* it is not put on the floor */
    /* Players' aim skips it (1) and partners ignore it (0x200); what 0x100 and 0x1000 do is not known yet. */
    t->enemyFlags |= 0x1301;
    t->hitShape = NULL; /* nothing can hit it: it has no hit shape */
    /* Its timers: timer0 30 and timer3 9000 (what reads them is not known yet; if they count frames, 1 second and 5
       minutes at 30 a second); timer1 the frame of its motion at which it starts to fade, 36 (the word D_0023A7E8). */
    t->timer0 = 30;
    t->timer1 = D_0023A7E8;
    t->timer3 = 9000;
    /* The event has run before: either event flag bit 0x10000000 (in bank 6 of the story's event flags) is set, or
       its record in the room's list is already marked. The mark is its record's "posture" byte set to 1; the cocoon
       uses that byte as "the event is done". Then hide it: action 4. */
    if (gWorldState.flagBanks[6][0] & 0x10000000) {
        gEnemySets[t->set].posture = 1;
    }
    if (gEnemySets[t->set].posture == 1) {
        t->visible = 0; /* not drawn */
        t->act[0] = 4;
    }
}

/* Action 1, the cocoon's event: in step 0 the cocoon waits while the event's scripted scene runs
   (follow_linked_sequence_actor plays its part of the scene; what moves it on to step 1 is not in this file); step 1
   opens the cocoon and fades it.

   When the game runs it: once a frame while the cocoon is in action 1.
   In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_RunEventAction(DrawObjFull *o) {
    if (o->act[1] == 0) {
        follow_linked_sequence_actor(o);
    } else {
        Cocoon_OpenAfterDelay(o);
    }
}

/* The cocoon opens: its motion plays and it fades, and after a wait its opened parts are swapped in.

   What the player sees: the cocoon opens and fades away.
   When the game runs it: once a frame in step 1 of the cocoon's event.
   In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_OpenAfterDelay(DrawObjFull *o) {
    Cocoon_PlayAndFade(o);
    /* Until the swap is done: count the wait down, then show the opened parts, once. The wait (timer2) is not set in
       this file; unless the event's scene code sets it, it is 0 and the swap comes on the first frame. */
    if (o->act[2] == 0) {
        if (--o->timer2 < 0) {
            Cocoon_ShowOpenedParts(o);
            o->act[2] = 1;
        }
    }
}

/* Plays the cocoon's motion and fades it out.

   What the player sees: the cocoon moves, and from a certain frame on grows fainter until it is gone.
   When the game runs it: once a frame, from Cocoon_OpenAfterDelay.
   In: o, the cocoon. Out: nothing; when the motion ends the cocoon goes to action 3 (fading out).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_PlayAndFade(DrawObjFull *o) {
    s32 step; /* how much fainter it gets each frame */
    u8 alpha; /* how solid it is now (255 is fully solid, 0 is gone) */

    /* Move the motion on; when it ends, action 3. */
    if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
        o->act[0] = 3;
    }
    /* Past the frame in timer1 (the frame its animation is at, kept in the cocoon's record as unk1E4): fade. The step
       is 255 spread over half the frames between the fade's first and last frames (two words of the game's data:
       frame 36, D_0023A7E8, and frame 100, D_0023A7EC; the original halves the count), so 255 / 32 = 7 a frame. With
       less than a step left, hide it. Otherwise take the step off, and give the three colours the same value, so it
       darkens as it fades. */
    if (o->unk1E4 > (f32)o->timer1) {
        step = 0xFF / ((D_0023A7EC - D_0023A7E8) / 2);
        if (o->color[3] < step) {
            o->visible = 0; /* not drawn */
            return;
        }
        o->color[3] -= step;
        alpha = o->color[3];
        o->color[2] = alpha;
        o->color[1] = alpha;
        o->color[0] = alpha;
    }
}

/* Action 3: the cocoon goes on fading after its motion has ended, by the same step each frame, and is hidden (action 4)
   when nothing is left.

   What the player sees: the opened cocoon fades the rest of the way and is gone.
   When the game runs it: once a frame in action 3. In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_FadeOut(DrawObjFull *o) {
    s32 step = (D_0023A7EC - D_0023A7E8) / 2; /* half the frames between the fade's first and last (36 and 100): 32 */
    s32 v = 0xFF / step; /* the step: 255 spread over them */

    if (o->color[3] < v) {
        o->visible = 0; /* not drawn */
        o->act[0] = 4;
    } else {
        o->color[3] = o->color[3] - (u8)v;
        o->color[0] = o->color[1] = o->color[2] = o->color[3];
    }
}

/* Action 4: the cocoon is hidden. Each frame it is simply kept not drawn.

   In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_Hide(DrawObjFull *o) {
    o->visible = 0; /* not drawn */
}

/* Starts a motion (an animation) from its first frame, straight into the new pose with no fade from the old one.

   When the game runs it: from the scripted-scene actors (linked_sequence_actor_f1.c and its neighbours). It sits in
   the cocoon's file because the original keeps it there, next to the cocoon's code; it serves those actors, not the
   cocoon.
   In: t, the enemy; motion, the motion's number. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartMotionAtOnce(void *t, s32 motion) {
    Enemy_StartMotion(t, motion, 0.0f, 0.0f); /* start at frame 0, fading over 0 frames */
}

/* Swaps in the opened cocoon: of the model's seven parts, parts 3, 4 and 5 are shown and parts 0, 1, 2 and 6 are
   hidden.

   When the game runs it: once, partway through the opening (Cocoon_OpenAfterDelay). In: o, the cocoon. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Cocoon_ShowOpenedParts(DrawObjFull *o) {
    s32 i;

    for (i = 0; i < 7; i++) {
        /* unkF4 holds one byte for each part of the model: 1 shown, 0 hidden. 0x38 is a list of seven on/off marks,
           one for each part, with only parts 3, 4 and 5 on, so only those come out as 1. */
        o->unkF4[i] = ((1 << i) & 0x38) != 0;
    }
}

/* What the cocoon does, by action. */
StateTable D_006D57B0 = { {
    (void (*)(DrawObjFull *o))Cocoon_Init,
    (void (*)(DrawObjFull *o))wait_for_player_action_d7_d8_then_link,
    (void (*)(DrawObjFull *o))Cocoon_RunEventAction,
    (void (*)(DrawObjFull *o))Cocoon_FadeOut,
    (void (*)(DrawObjFull *o))Cocoon_Hide,
} };
