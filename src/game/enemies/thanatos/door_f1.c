/* FILE 1 ONLY | game > enemies > thanatos > door_f1.c */
/* Action 9, step 0 room-entry door breakthrough and spawn placement for the File 1 Thanatos Tyrant (type 43).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "thanatos_door.h"

/* Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion
   0x12, and resets its room entry state once the animation completes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StepDoorBreakthrough(Thing *t) {
    s32 door;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->act[3] = 0;
        t->visible = 1; /* drawn */
        t->castsShadow = 1;
        t->doorPending = 0;
        t->doorAction = 0;
        door = D_0071A054[t->set].v;
        PlayerFlag_Put(0x50, 1, 0);
        if ((u8)door < 16) {
            Char_StartDoorOrPose(1, door, t);
            switch (Switch_GetStatus((u8)door)) {
            case 2:
            case 3:
            case 4:
                t->timer0 = 90 / gFrameStep;
                Thanatos_SetMotion(t, 0, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                t->timer0 = 1;
                Switch_SetUpFromZone(t, door);
                break;
            case 1:
                t->timer0 = 1;
                break;
            }
        } else {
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
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x12, 0, 0.0f, 10.0f);
        }
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) != 0) {
            Thanatos_ChooseNext(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}
