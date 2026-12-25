/* FILE 2 ONLY | game > enemies > zombie > zombie_grab_steps_f2.c */
/* The zombie's first kind of grab of a player (File 2): pieces of action 2, step 0, which
   Enemy_RunStepWhileTargetInMotionB0 (enemies_f2.c) runs from D_00726A60 by act[2].

   The zombie and the player it grabs talk through a byte each (unkB36, their grab answer): the zombie writes the
   player's, the player writes the zombie's. Zombie_FirstGrabConnect waits until the player is in their being-held
   motion (0xB0), works out where the zombie should stand in front of the player and tells the player they are caught
   (answer 0x62); Zombie_FirstGrabPullIn moves it there over five frames; Zombie_GrabHold keeps it there and bites
   while the player's answer says what happens next (4, 5 or 6: the player shakes it off or throws it). The other
   grabs have their own copies of these pieces (Zombie_SecondGrabConnect and the rest, in zombie_chase_f2.c).

   When the game runs them: every frame the zombie is in that piece. Times: a count set as N / gFrameStep is N 60ths
   of a second; a plain count lowered by 1 a frame counts 30 a second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "gamedecl.h"
#include "vu0.h"

/* Piece 1 of the first grab: the zombie waits for the player to be in their being-held motion (0xB0). Then it starts
   its pull motion 0x1D, works out the move to its place 35 units in front of the player (D_00726A48, turned the way
   the zombie faces; spread over five frames), tells the player they are caught (answer 0x62) and goes on to the next
   piece. When its reach timer runs out first (timer2, one second from Zombie_StartGrabPull) it misses: it picks
   another move and no longer holds anyone (enemy flag 0x2000 off). You see it reach for you and pull you in.
   Runs every frame it is in action 2, step 0, piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FirstGrabConnect(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1; /* its animation does not move it this frame */
    if (target->motionKind == 0xB0) { /* the player is caught */
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend((Thing *)a, 0x1D, 0);
        /* its place: the offset turned by its heading (kTwoPi / 65536 turns the game's angle, 0x10000 a full turn,
           into radians), from the player's feet; the move there is kept in accel */
        off = D_00726A48;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        Vec3_Add(&off, (Vec3 *)target->pos, &off);
        Vec3_Sub((Vec3 *)((ActorAltF2 *)a)->accel, &off, (Vec3 *)a->pos);
        a->timer0 = 5; /* five frames of pull */
        target->unkB36 = 0x62; /* tell the player: caught */
        a->unkD05 = 0; /* the byte at 0xD05 (not known yet) */
        return;
    }
    if (--a->timer2 <= 0) { /* missed */
        Enemy_StartAction1ByOnline(a);
        a->enemyFlags &= ~0x2000; /* it holds no one */
    }
}

/* Piece 2 of the first grab: the zombie makes the move Zombie_FirstGrabConnect worked out, a fifth of it a frame for
   five frames, and when its pull motion 0x1D ends it starts motion 0x1F and goes on to the next piece, with a count
   of four bites (timer1) for Zombie_GrabHold and timer2 back to 0. When the player answers 6 (they shake it off) it
   goes to piece 6 (Zombie_ShakenOffStep) with motion 0x20 instead. You see it pull you close.
   Runs every frame it is in action 2, step 0, piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FirstGrabPullIn(ActorF2 *a) {
    s16 left;

    left = a->timer0;
    if (left > 0) {
        a->timer0 = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->accel[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->accel[2] / 5.0f;
    }
    a->unkC9E = 1; /* its animation does not move it this frame */
    if (a->unkB36 == 6) { /* the player's answer 6: shaken off */
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x20, 0);
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        a->act[2]++; /* on to the next piece */
        a->timer1 = 4;
        a->timer2 = 0;
        Zombie_SetMotionBlend((Thing *)a, 0x1F, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Piece 5 of the first grab, the hold: the zombie stays 14 units in front of the player (D_00726A80, turned the way it
   faces) and bites. The player's answer decides what happens: 5, they throw it off (action 3, step 5,
   Zombie_ThrownOff, with timer2 100 and timer1 1 for that step); 4 or 6, they shake it off (piece 6,
   Zombie_ShakenOffStep, with motion 0x2B or 0x2E). Without an answer its two bite motions, 0x29 and 0x2A, take turns,
   one a loop, until the count in timer1 runs out; then it tells the player it lets go (answer 2) and goes to piece
   7 (Zombie_StayBesideTarget) with motion 0x2D. You see it bite you until you break free or it lets go.
   Runs every frame it is in action 2, step 0, piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GrabHold(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A80;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) { /* thrown off */
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer2 = 100;
        a->timer1 = 1;
    } else if (a->unkB36 == 4) { /* shaken off, one way */
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) { /* shaken off, the other way */
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x2E, 0);
    } else if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) { /* one bite done (the motion came round again) */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) { /* the bites are done: let go */
            a->act[2] = 7;
            target->unkB36 = 2; /* tell the player: let go */
            Zombie_SetMotionBlend((Thing *)a, 0x2D, 0);
            return;
        }
        if (a->timer1 & 1) {
            Zombie_SetMotionBlend((Thing *)a, 0x29, 0);
        } else {
            Zombie_SetMotionBlend((Thing *)a, 0x2A, 0);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}
