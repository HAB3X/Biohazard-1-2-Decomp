/* FILE 2 ONLY | game > rooms > script_job_hooks_f2.c */
/* Hooks of File 2 that scripts and jobs reach: the cursor of a yes-or-no choice, the script command that releases a
   group of enemy sets, and the job that holds a character's state while it is flagged.

   No common subject is proven for them: they sit together until their callers are described (the choice cursor is
   called from several screens, the release from the scripts, the job from a job table).
   - draw_choice_cursor draws the cursor of a yes-or-no choice;
   - EnemySet_SetReleased is a script command that releases a group of enemy sets;
   - hold_flag_job_while_character_flagged is a job that goes back to its saved step while a character is flagged.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "game.h"

/* Where the choice cursor is drawn (a grid-sized rectangle, in screen units): the x of the left and the right choice,
   the y, the height and the colour word the draw function takes. */
#define CHOICE_CURSOR_LEFT_X 0x188
#define CHOICE_CURSOR_RIGHT_X 0x1D0
#define CHOICE_CURSOR_Y 0x198
#define CHOICE_CURSOR_HEIGHT 1
#define CHOICE_CURSOR_COLOR 0xC0C00000

/* Draws the cursor box of a two-way choice (yes or no) once, on the left or the right choice. The prompt's job keeps
   which side is picked (its timer0: 0 the left choice, else the right). The box's width depends on the game's
   language setting, since the words differ in length.

   Runs each frame a yes/no prompt is on screen: Prompt_StartChoice and Prompt_StepChoice hand it to the prompt's job
   as its draw hook, and it clears the hook's "draw now" mark after drawing. You see the highlight on Yes or No.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void draw_choice_cursor(void) {
    Thing *e = (Thing *)gJobHooks[1];
    s16 width;

    if (e != NULL && gJobHooks[0] != 0) {
        if (e->timer0 == 0) {
            width = D_00717E38[gOptionsLanguage[0]][0];
            Prompt_DrawBox(CHOICE_CURSOR_LEFT_X, CHOICE_CURSOR_Y, width,
                                                                        CHOICE_CURSOR_HEIGHT, CHOICE_CURSOR_COLOR);
        } else {
            width = D_00717E38[gOptionsLanguage[0]][1];
            Prompt_DrawBox(CHOICE_CURSOR_RIGHT_X, CHOICE_CURSOR_Y, width,
                                                                        CHOICE_CURSOR_HEIGHT, CHOICE_CURSOR_COLOR);
        }
        gJobHooks[0] = 0;
    }
}

/* Lets a waiting enemy start, or holds it again: sets the "released" mark of the first enemy set whose scene flag is
   id and whose group number is variant to value (1 released, 0 held).

   Runs when a File 2 room script releases a group of enemies (func_00673B70). You may then see those enemies start
   to move. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void EnemySet_SetReleased(u8 id, u8 variant, s8 value) {
    s16 i;
    EnemySet *e = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, e++) {
        if (e->flag == id && e->groupNumber == variant) {
            e->released = value;
            return;
        }
    }
}

/* A job step (step 3 of File 2's table of job steps, which the job runner runs each frame). While three things hold,
   it hands the job on to the step it saved and saves itself (3) as the step to come back to, so the job keeps
   running: the character's flag 0x40 is set (what that flag stands for is not known yet), the "we move" mark is
   clear (the byte the room script raises when it sends our player to another room or start point, as op 0x69 does),
   and, for a computer-run partner, the partner is in the room the game goes to next. Once one of these fails, it
   clears the job's two player flags and ends the job.

   What the player sees is not known yet. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void hold_flag_job_while_character_flagged(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && (u8)D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Six pairs of numbers draw_choice_cursor reads as it draws the cursor of a choice. */
s8 D_00717E38[6][2] = { { 2, 3 }, { 3, 2 }, { 3, 3 }, { 2, 4 }, { 2, 2 }, { 2, 2 } };
