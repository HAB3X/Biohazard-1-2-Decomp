// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_following_effects.c */
/* Making following effects (Effect_StepFollowing runs them), and the seven of one room.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "effect_pool.h"
#include "game_player_decls.h"
#include "player_following_effects_decls.h"
#include "enums/scenario.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
#define D_00341EB0 Actor_DrawByKind
#endif

/* Makes a following effect: a short-lived picture drawn by the game's effect code that moves with something (target,
   or nothing for the room ones), with its own number `b` (Effect_StepFollowing picks its once-a-frame update by that
   number). It is shown at once, drawn like the game's other things, and takes the game's shared drawing settings
   (D_0036397C). Answers the effect, or nothing (NULL, an empty pointer) when no effect slot is free.
   effect_and_shot_tasks_f1.c makes number 0; Effect_SpawnRoom14Followers makes numbers 1 to 7. What they look like
   is not shown here.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
Obj250L *Effect_NewFollowing(void *target, s32 b) {
    Obj250L *e = Effect_Alloc(NULL, 1, 0);

    if (e == NULL) {
        return NULL;
    }
    e->active = 1;
    e->unk4 = b;
    e->unk30 = b;
    FIELD(e, u8, 0x1FE) = 1;
    e->target = target;
    /* its once-a-frame update and how it is drawn */
    e->update = Effect_StepFollowing;
    e->draw = D_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

/* In the scenario Outbreak, room 0x14 (20), when at least 8 effect slots are free (the count of free slots,
   D_0023BDC0): makes the seven following effects 1 to 7 of that room (stopping when one cannot be made). Runs when the
   room's effects start (effects_pools_and_room_camera.c). What they look like in the game is not shown here: their
   updates are in Effect_StepFollowing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_SpawnRoom14Followers(void) {
    s32 i;

    if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x14 && D_0023BDC0 >= 8) {
        for (i = 1; i < 8; i++) {
            if (Effect_NewFollowing(NULL, i) == NULL) {
                break;
            }
        }
    }
}
