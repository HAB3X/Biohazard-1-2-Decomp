/* BOTH GAMES | game > effects > pool > pool_free_part_and_update.c */
/* The effect pool: freeing a part's record, and running every effect each frame. */

#include "common.h"
#include "gamedecl.h"
#include "effect_pool.h"
#include "engine_sound_decls.h"
#include "game_effects_pool_decls.h"


/* Gives an effect part's record back to the pool and counts it free; past 256 free it prints "Illegal Matrix Work!!"
   (the program's debug text). Effect_ReleaseParts calls it as an effect ends. */
void Effect_FreePart(s8 *part) {
    if (part != NULL && *part != 0) {
        *part = 0;
        gFreeEffectPartCount++;
        if (gFreeEffectPartCount > 0x100) {
            cScriptBase_sm_printf(D_0070B570);
        }
    }
}

/* Runs every effect for this frame: both effect lists (0 and 1). The play loop calls it every frame
   (Game_UpdateFrame), and so does a message (cutscene) while it plays (GamePhase_PlayMessage). */
void Effect_UpdateAll(void) {
    Effect_UpdateList(0);
    Effect_UpdateList(1);
}
