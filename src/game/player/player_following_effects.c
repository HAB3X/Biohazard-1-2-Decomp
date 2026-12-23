// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_following_effects.c */
/* Making effects. */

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

/* A new effect in list 1 for target, updated by Effect_StepFollowing, with b.
   Both games. */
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
    e->update = Effect_StepFollowing;
    e->draw = D_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

/* In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of
   Effect_NewFollowing (stopping when one can't be made).
   Both games. */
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
