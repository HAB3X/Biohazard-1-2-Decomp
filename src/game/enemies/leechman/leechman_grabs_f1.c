/* FILE 1 ONLY | game > enemies > leechman > leechman_grabs_f1.c */
/* The Leech Man (enemy type 27), File 1: its grab attack, and its reaction to a hit that knocks it down.

   The list of its actions and steps, and the words used, are at the top of leechman_steps_f1.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "leechman.h"
#include "vu0.h"

s32 test_actor_target_floor_bit_clear(Thing *t);

/* The Leech Man's grab, shared by its two grab steps.

   What the player sees: the Leech Man closes on its victim over five frames, takes hold, and works on them through four
   rounds of two alternating motions; then it lets go. It lets go early if the victim breaks free or stops being held,
   or if one of the two is no longer on ordinary floor.
   When the game runs it: once a frame, from Leechman_GrabMotion15 or Leechman_GrabMotion19 below. Nothing happens
   without a target.
   In: t, the Leech Man; offset, where it stands compared with the victim; motion, the first of the grab's four motions
   (take hold, the two that alternate, let go).
   Out: nothing; at the end the Leech Man chooses its next action.

   The pieces, by the number in t->act[2]:
        0  work out the five-frame move into place, start "take hold", tell the victim it is caught
        1  move into place; when the motion ends, four rounds to go
        2  start the next round's motion (the two alternate)
        3  play it; check for an early end; count the round
        4  start "let go"
        5  play it, then choose the next action

   Games: File 1 only.
   Versions: Japanese. */
static inline void Leechman_Grab(Thing *t, const Vec3 *offset, s32 motion) {
    Thing *target = t->target; /* the victim */
    LeechmanGrab *grab = (LeechmanGrab *)t; /* the same Leech Man, seen as its own part of the record */
    LeechmanGrab *held = (LeechmanGrab *)target; /* the victim, seen the same way, for its grab answer */

    if (target == NULL) {
        return;
    }
    /* For this frame: nothing can hit it, it moves as far as its animation does, it is carried along. */
    t->moveFlags |= 0x2C;
    switch (t->act[2]) {
    case 0: {
        Vec3 p;

        t->act[2]++; /* on to the next piece */
        /* Piece 0: the offset turned by the way the Leech Man faces, added to the victim's place, is where to stand. A
           fifth of the way there is each frame's move. */
        p = *offset;
        flvecRotY(&p.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        grab->delta.x = (target->pos[0] + p.x - t->pos[0]) / 5.0f;
        grab->delta.z = (target->pos[2] + p.z - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        Leechman_PlayMotion(t, motion, 0.0f);
        held->grabAnswer = 0x62; /* tell the victim: caught (0x62) */
        break;
    }
    case 1:
        /* Piece 1: five frames of moving into place. */
        if (--t->timer1 >= 0) {
            t->pos[0] += grab->delta.x;
            t->pos[2] += grab->delta.z;
        }
        /* When "take hold" ends: four rounds, starting with the first of the two motions. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 4;
            t->timer3 = 0;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        /* Piece 2: even rounds play the second motion of the set, odd rounds the third. */
        if (!(t->timer3 & 1)) {
            Leechman_PlayMotion(t, motion + 1, 0.0f);
        } else {
            Leechman_PlayMotion(t, motion + 2, 0.0f);
        }
        t->timer3++;
        break;
    case 3:
        /* Piece 3. Not both on ordinary floor any more: tell the victim it is free (0x63) and let go. */
        if (!(s8)test_actor_target_floor_bit_clear(t)) {
            t->act[2] = 5;
            held->grabAnswer = 0x63;
            Leechman_PlayMotion(t, motion + 3, 0.0f);
            break;
        }
        /* The victim has broken free (answer 4), or is no longer in the "held" state (0xB0): let go. */
        if (grab->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 5;
            Leechman_PlayMotion(t, motion + 3, 0.0f);
            break;
        }
        /* When the round's motion ends: one round fewer. None left: tell the victim it is free and go to "let go";
           otherwise the next round. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                held->grabAnswer = 0x63;
            } else {
                t->act[2] = 2;
            }
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, motion + 3, 0.0f);
        break;
    case 5:
        t->moveFlags &= ~0x20; /* the "carried along" flag off: the two are no longer tied */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* The grab step that uses the offset D_006D6FE8 and motions 15 to 18. See Leechman_Grab above.

   In: t, the Leech Man. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GrabMotion15(Thing *t) {
    Leechman_Grab(t, &D_006D6FE8, 15);
}

/* The grab step that uses the offset D_006D6FF8 and motions 19 to 22. See Leechman_Grab above.

   In: t, the Leech Man. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GrabMotion19(Thing *t) {
    Leechman_Grab(t, &D_006D6FF8, 19);
}

/* The Leech Man is knocked down by a hit.

   What the player sees: the Leech Man reels in one of four ways, by where the hit landed, and ends up lying on the
   ground in the matching pose.
   When the game runs it: once a frame while the Leech Man is in this step of its hurt action.
   In: t, the Leech Man. Its hitWhere (bits 1 and 2) says where the hit landed.
   Out: nothing; when the motion ends it is down (action 4), at step 0, 4, 2 or 6.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ReactToHit(Thing *t) {
    LeechmanGrab *hit = (LeechmanGrab *)t; /* the same Leech Man, seen as its own part of the record */

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: the reeling motion: 25, 27, 26 or 28. */
        switch (hit->hitWhere & 3) {
        case 0:
            Leechman_PlayMotion(t, 25, 0.0f);
            break;
        case 1:
            Leechman_PlayMotion(t, 27, 0.0f);
            break;
        case 2:
            Leechman_PlayMotion(t, 26, 0.0f);
            break;
        case 3:
            Leechman_PlayMotion(t, 28, 0.0f);
            break;
        }
        break;
    case 1:
        /* Piece 1: when it ends, the matching "down" step: lie down (0), lie turned one way (4), lie still (2), or lie
           turned the other way (6). */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            switch (hit->hitWhere & 3) {
            case 0:
                Leechman_StartAction(t, 4, 0);
                break;
            case 1:
                Leechman_StartAction(t, 4, 4);
                break;
            case 2:
                Leechman_StartAction(t, 4, 2);
                break;
            case 3:
                Leechman_StartAction(t, 4, 6);
                break;
            }
        }
        break;
    }
}
