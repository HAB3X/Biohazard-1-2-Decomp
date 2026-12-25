/* BOTH GAMES | game > enemies > placement > cutscene_actor.c */
/* An enemy that a scripted scene plays with: its frame.

   Games: Both games.
   Versions: Japanese. */

#include "enemy_placement.h"

/* Runs an enemy that belongs to a scripted scene, for one frame.

   What the player sees: during the scene the enemy appears, moves and turns as the scene's script tells it, and plays
   the animation the script gave it.
   When the game runs it: once a frame for such an enemy (Enemy_AllocModelNode, placement_save_room.c, makes
   it its update); it does nothing unless a scene is playing.
   In: a, the enemy. Out: nothing.
   Name: worked out from what it does.
   In action 6: script step 1 shows the enemy (and runs on into step 2). Step 2: when the script marked a new
   animation, switch to step 0x23 (35, playing the scripted animation); while the script's move has frames left, move
   the enemy that far along the script's direction and turn it by the script's turn a frame (turnStep; 0x10000 is a
   full turn); in step 0x23 play the scripted animation and move by it.

   Games: Both games.
   Versions: Japanese. */
void ScriptedEnemy_Update(CutsceneActor *a) {
    f32 mat[16];
    f32 moved[3];
    f32 step[3];

    /* Only while a scene's message plays (gGame.msgPlaying; File 2 reads the same byte by its address, 0x4912C8). */
#ifdef VERSION_F2
    if (*(s8 *)0x4912C8 == 0) {
        return;
    }
#else
    if ((s8)gGame.msgPlaying == 0) {
        return;
    }
#endif
    switch (a->act[0]) {
    case 0:
        break;
    case 6:
        switch (a->scriptStep) {
        case 0:
            break;
        case 1:
            a->visible = 1; /* drawn */
            a->scriptStep++;
        case 2:
            if (a->scriptFlags & 2) {
                a->act[1] = 0x23;
                a->scriptFlags &= ~2;
                a->scriptSub = 0;
                a->act[3] = 0;
                a->act[2] = 0;
            }
            /* Unless the script asked to keep the move scaled to the enemy's size (keepScaledMove): */
            if (a->keepScaledMove == 0) {
                a->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
            }
            if (a->moveFrames != 0) {
                flmatInit(mat);
                Mtx_SetAngles(a->movePitch, a->moveYaw, 0, (Mat44 *)mat);
                step[0] = 0.0f;
                step[1] = 0.0f;
                step[2] = a->moveDist;
                flvecApplyMat33(moved, step, mat);
                ((VecXyz *)a->pos)->x += ((VecXyz *)moved)->x;
                ((VecXyz *)a->pos)->y += ((VecXyz *)moved)->y;
                ((VecXyz *)a->pos)->z += ((VecXyz *)moved)->z;
                a->yaw += (s16)a->turnStep;
                a->moveFrames--;
                if (a->moveFrames == 0) {
                    a->moveDist = a->movePitch = a->moveYaw = *(s32 *)&a->turnStep = 0;
                }
            }
            switch (a->act[1]) {
            case 0x23:
                Char_StepScriptedMotion((DrawObjFull *)a);
                Char_RotatedDisplacement((DrawObjFull *)a);
                Char_UpdateMatrix((DrawObjFull *)a);
                break;
            }
            break;
        }
        break;
    }
}
