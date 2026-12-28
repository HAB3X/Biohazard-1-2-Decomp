/* FILE 1 ONLY | game > not sorted yet > job_ask_yes_no_set_player_flag_f1.c */
/* Below Freezing Point: the job that asks our player a yes/no question and keeps the answer as a player flag. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "game.h"
#include "job.h"
#include "job_ask_yes_no_set_player_flag_f1_decls.h"

/* Below Freezing Point (job 3 of its list): asks our player a yes/no question (message args[4]). Yes plays sound 0x75
   of sound table 2 at a set place in the room (D_006D6680) and sets player flag args[0]; no clears the flag. 20 frames
   (two thirds of a second) after a yes, or at once after a no, our player may move again and the job ends.
   A player who is busy or marked by a script counts as a no.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskYesNoSetPlayerFlag(Job *j) {
    Vec3 at = D_006D6680;
    u8 on = 0;

    if (Player_IsBusyOrFlagged()) {
        j->step = 3;
        j->timer = 0;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 7); /* a scripted pose while the question is up */
        OUR_ACTOR->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        j->timer = 0;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        request_bank2_sound_remapped(&at.x, 0x75);
        j->timer = 20;
        on = 1;
    case 3:
        j->step = 4;
        PlayerFlag_Put(j->args[0], on, j->player);
    case 4:
        if (--j->timer < 0) {
            Actor_QueueReaction(OUR_ACTOR, 0); /* let go: it may move again */
            Job_Clear(j);
        }
        break;
    }
}
