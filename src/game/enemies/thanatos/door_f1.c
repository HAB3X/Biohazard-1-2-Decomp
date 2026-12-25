/* FILE 1 ONLY | game > enemies > thanatos > door_f1.c */
/* Thanatos Tyrant (enemy type 43), File 1: the first step of coming into a room (action 9, step 0), through a door
   or another way in. File 2's copy is Thanatos_StepDoorBreakthroughF2, in thanatos_door_breakthrough_f2.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "thanatos_door.h"

/* Action 9, step 0: Thanatos comes into the room.

   What the player sees: Thanatos appears at the door it comes through, waits a moment, then bursts in (motion 0x12).
   Runs every frame while Thanatos is in action 9, step 0 (from Thanatos_ComeIntoRoom). In: t, Thanatos. Out: nothing;
   at the end it chooses what to do next and forgets its targets.

   Its enemy set's entry in D_0071A054 says how it comes in: a number under 16 is a door of the room; 16 or more is
   another way in, which Thanatos_PlaceAtRoomEntry handles.

   The pieces, by the number in act[2]:
        0  show it and set it up at its way in (below)
        1  wait (timer0), standing still; then start bursting in (motion 0x12)
        2  play the burst to its end; then choose what to do next

   How the games differ: File 2's copy skips player flag 0x50 in scenarios 21 to 23.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StepDoorBreakthrough(Thing *t) {
    s32 door;

    switch (t->act[2]) {
     /* Piece 0: show it, with its shadow, and clear any door it was about to use. */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->act[3] = 0;
        t->visible = 1; /* drawn */
        t->castsShadow = 1;
        t->doorPending = 0;
        t->doorAction = 0;
        door = D_0071A054[t->set].v; /* how it comes in, from its enemy set's entry */
        PlayerFlag_Put(0x50, 1, 0); /* player flag 0x50 on (what it marks is not known yet) */
        if ((u8)door < 16) {
            /* Through door number `door`: put it on the door's spot, facing in (mode 1 of Char_StartDoorOrPose,
               which also gives standPos and standHeading). Then how long it waits depends on the door's state
               (Switch_GetStatus, from the room's door records; what each state stands for in the game is not
               proven yet). */
            Char_StartDoorOrPose(1, door, t);
            switch (Switch_GetStatus((u8)door)) {
            case 2:
            case 3:
            case 4:
                /* wait 1.5 seconds (90 sixtieths), standing (motion 0) */
                t->timer0 = 90 / gFrameStep;
                Thanatos_SetMotion(t, 0, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                /* burst in on the next frame, and set the door itself moving (Switch_SetUpFromZone) */
                t->timer0 = 1;
                Switch_SetUpFromZone(t, door);
                break;
            case 1:
                /* burst in on the next frame */
                t->timer0 = 1;
                break;
            }
        } else {
            /* Another way in: Thanatos_PlaceAtRoomEntry puts it there and answers 0, 1 or 2. With 0 or 2 it goes to
               step 2 of this action (a pause, motion 3); with 1, to step 1 (bursting into the room, motion 6).
               timer1 is that step's wait: 2 seconds (120 sixtieths). */
            t->timer1 = 120 / gFrameStep;
            switch ((u8)Thanatos_PlaceAtRoomEntry(t, door)) {
            case 0:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                Thanatos_SetMotion(t, 3, 0, 0.0f, 0.0f);
                return;
            case 1:
                t->act[1] = 1;
                t->act[2] = 0;
                t->act[3] = 0;
                Thanatos_SetMotion(t, 6, 0, 0.0f, 0.0f);
                return;
            default:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                Thanatos_SetMotion(t, 3, 0, 0.0f, 0.0f);
                break;
            }
        }
        /* stand on the door's spot, facing the way it gives */
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        break;
    /* Piece 1: wait, the animation not moving it; then burst in (motion 0x12, blended in over 10 frames). */
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x12, 0, 0.0f, 10.0f);
        }
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        break;
    /* Piece 2: when the burst ends, choose what to do next and forget its targets, so it looks afresh. */
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) != 0) {
            Thanatos_ChooseNext(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}
