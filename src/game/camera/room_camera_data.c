/* BOTH GAMES | game > camera > room_camera_data.c */
/* Camera numbers: where the eye sits from the point it looks at when the camera shows an item or a door (the second set
   is for a player in danger), and the up-and-down shake used by Task_StepCamHeightCurve.

   How the games differ: File 2 uses other offsets.

   Games: Both games.
   Versions: Japanese. */
#include "cam_height_step.h"
#include "ver.h"

f32 D_006D7ACC[3] __attribute__((aligned(4))) = { 0.0f, VER(60.0f, 20.0f), VER(-90.0f, -105.0f) };
f32 D_006D7AD8[3] = { 0.0f, VER(60.0f, 20.0f), VER(-78.0f, -90.0f) };

/* The shake: an amount (times the task's scale) by which both the eye and the point it looks at move, and the frame it
   applies from. The frame -1 at the end starts the cycle again. */
CamHeightKey D_006D7AF0[] = {
    { 0.0f, 0 }, { 1.043633f, 2 }, { -1.043633f, 4 }, { 0.0f, 6 }, { 0.0f, -1 },
};
