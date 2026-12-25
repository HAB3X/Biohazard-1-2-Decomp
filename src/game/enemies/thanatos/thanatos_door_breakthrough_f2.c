/* FILE 2 ONLY | game > enemies > thanatos > thanatos_door_breakthrough_f2.c */
/* Thanatos, File 2: coming into a room through a door.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "thanatos_door.h"
#include "thanatos_door_breakthrough_f2_decls.h"

/* Thanatos comes into the room.

   What the player sees: Thanatos stands at the door it came through, waits a moment, then bursts in (animation 0x12).
   When the game runs it: once a frame while Thanatos is in this step.
   In: t, Thanatos. The room's record says which door (under 16) or which other way in. Out: nothing; at the end it
   chooses what to do next and forgets its targets.

   The pieces, by the number in act[2]:
        0  show it. A door: stand at the door; the wait is 90 frames if the door is shut or locked, 1 frame if it is
           open. Another way in: Thanatos_PlaceAtRoomEntry puts it there and picks step 1 or 2 of this action
        1  wait, without moving; then start the bursting-in animation
        2  play it to its end

   Player flag 0x50 is set here, except in scenarios 21 to 23.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepDoorBreakthroughF2(Thing *t) {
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
        if (!(gOptionsScenario[0] >= 21 && gOptionsScenario[0] <= 23)) { /* File 2 skips it in scenarios 21 to 23 */
            PlayerFlag_Put(0x50, 1, 0);
        }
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
