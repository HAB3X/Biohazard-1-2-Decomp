/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_door_step_f1.c */
/* The zombie, File 1: arriving at a door and deciding what to do about it.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "zombie_choose_door_step_f1_decls.h"


/* Action 7 (the door): the zombie reaches the door and picks its next piece from what the door is doing.

   What the player sees: the zombie walks up to a door or other way through. It goes through, waits, or starts to climb
   through, by what is there.
   In: t, the zombie. Out: nothing; act[2] is set to the next piece.

   How it picks: it tests the room's trigger zones 70 game units ahead of it. The zone found says what kind of thing
   is there
   (v->kind):
        0            no door action: action 7, step 3
        7            go through: piece 3, with a 2-second timer; nothing can hit it
        0x1A, 0x29   by the door's state: 1 or 6 go through (piece 3); 5 wait (piece 4); 4 run the door's own
                     program for 30 frames, 1 second (piece 5); any other, piece 6 with animation
                     0x57 (the climbing-through one)
        1 to 6, 0x27, 0x28   piece 6 with animation 0x57
   With no zone found, it goes through if the door's state is 1 or 6. Then it moves 5 game units a frame toward the
   point kept for the door, until within 5 game units.
   Runs every frame it is in piece 2 of Zombie_GoThroughDoor (action 7, step 0).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseDoorStep(Thing *t) {
    DoorStepView *v = (DoorStepView *)t;
    Vec3 pt;
    Vec3 rot;
    f32 dx;
    f32 dz;
    s16 yaw;
    s32 status;

    /* Its animation does not move it here, and nothing can hit it. Work out the point 70 game units ahead and test the
       zones there. */
    t->skipRootMotion = 1;
    t->moveFlags = 4;
    pt.x = 0.0f;
    pt.y = 0.0f;
    pt.z = 70.0f;
    Actor_RotateVector(t, &pt.x, &rot.x);
    pt.x = t->pos[0] + rot.x;
    pt.y = t->pos[1] + rot.y;
    pt.z = t->pos[2] + rot.z;
    v->active = 0;
    v->kind = 0;
    Zone_Trigger(50.0f, &pt.x, (DrawObjFull *)t, 4);
    if (v->active != 0) {
        switch (v->kind) {
        case 0:
            Enemy_EnterAction(t, 7, 3);
            return;
        case 7:
            t->act[2] = 3;
            t->unkD7A = 1; /* unkD7A set to 1 (what it marks is not known yet) */
            t->timer1 = 0x78 / gFrameStep;
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Switch_SetUpFromZone((s32)t, v->door);
            break;
        case 0x1A:
        case 0x29:
            switch (Switch_GetStatus(v->door)) {
            case 1:
            case 6:
                t->act[2] = 3;
                t->unkD7A = 1; /* unkD7A set to 1 (what it marks is not known yet) */
                t->timer1 = 0x78 / gFrameStep;
                t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                Switch_SetUpFromZone((s32)t, v->door);
                break;
            case 5:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                break;
            case 4:
                t->act[2] = 5;
                t->unkD7A = 1; /* unkD7A set to 1 (what it marks is not known yet) */
                t->timer1 = 0x1E;
                t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                Actor_StartDoorModelProgram(t, v->arg);
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                break;
            default:
                t->act[2] = 6;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 6;
            Zombie_SetMotionBlend(t, 0x57, 0);
            break;
        }
    } else {
        status = Switch_GetStatus(v->door);
        if (status == 1 || status == 6) {
            t->act[2] = 3;
            t->unkD7A = 1; /* unkD7A set to 1 (what it marks is not known yet) */
            t->timer1 = 0x78 / gFrameStep;
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Switch_SetUpFromZone((s32)t, v->door);
        }
    }
    /* Shuffle toward the door point. */
    dx = v->goal[0] - t->pos[0];
    dz = v->goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = Geom_HeadingTo(t->pos, v->goal);
        t->pos[0] = t->pos[0] + 5.0f * Angle_Sin16(yaw);
        t->pos[2] = t->pos[2] + 5.0f * Angle_Cos16(yaw);
    }
}
