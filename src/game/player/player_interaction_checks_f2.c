// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_interaction_checks_f2.c */
/* File 2's checks of who may do what: whether a monster notices a character, whether a character may start an item
   action, the scissortail's answer to its target, and starting bleeding or poison. Distances are in game units, angles
   0x10000 to a full turn, frames 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect.h"
#include "options.h"
#include "item.h"
#include "batch_gameplay_step.h"
#include "enemy_ai.h"
#include "player_movement.h"
#include "game_player_f2_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "player_interaction_checks_f2_decls.h"
#include "enums/actor_type.h"

void reroll_actor_step(Thing *t);
s32 choose_response_action(Thing *t);
void Scissortail_SetStepTimersF2();
u8 Enemy_IsHiddenFromPlayer(Actor *t, s8 p);

/* Whether monster t notices character p and may go for it. Monsters' choose-an-action steps call it (the dog, the
   Leechman, the Regis Licker, the tentacle tip and others), each with its own view angle and reach.
   In: t, the monster; p, the character; range, the view angle (0x10000 a full turn; callers pass 0x3FFC to 0x10000); a,
   not used here; far, the reach in game units. Out: 1 when it notices p, else 0.
   Steps: no for no monster or character, a monster in action 2, a character with any of status bits 0x8DC8 (down,
   dying, dead and others), in motion kind 0x90, 0xA0, 0xB0, 0xD or 0x2B, out of the game or in motion 0x41, or a view
   angle of 0. Then p must be within reach; and once the view test (Char_GetSideOfRange) passes, the monster notices p
   when p is within 300 game units and has status bit 0x800, or when nothing stands between them
   (Enemy_IsHiddenFromPlayer).
   Name: worked out from what it does (a monster is what calls it; a later rename can say so).
   How the games differ: File 1's is in not_sorted_yet/enemy_messages_knockback_and_motions.c and leaves the last tests
   to Enemy_Notices.

   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_MayInteractWith(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far) {
    f32 d;

    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x8DC8) {
        return 0;
    }
    switch (p->motionKind) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return 0;
    }
    if (Char2_IsInMotion41(p)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (p->type) {
    case ACTOR_TYPE_PLAYER:
        d = Enemy_MeasurePlayerDistance(t, p->kind);
        break;
    case ACTOR_TYPE_NPC:
        d = Enemy_MeasureNpcDistance(t, p->kind);
        break;
    default:
        d = flvecCalcDistance(t->pos, p->pos);
        break;
    }
    if (far < d) {
        return 0;
    }
    if (Char_GetSideOfRange(t, p, range) == 0) {
        if (!(300.0f < d) && (p->status & 0x800)) {
            return 1;
        }
        if (Enemy_IsHiddenFromPlayer(&t->actor, p->kind) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Whether the character cannot start item action what now (1, 3, 6, 7 or 9; 2 is allowed while status bit 8 is on). The
   item actions (item_actions.c) ask it first.
   Out: 1 when blocked: status bits 0x1C0 or 0x20 are on, it is not in action 1 (moving about), unkBD0 is set, bit 8 is
   on (except for what 2), it is in step 0xBA, or for 1, 3, 6, 7 and 9 it is too busy (Char_IsBusyForItem; 9 skips that
   while in step 0x98, and 7 is also refused on a floor of kind 1). Else 0.
   Name: worked out from what it does.
   How the games differ: File 1's is in not_sorted_yet/effects_pools_and_room_camera.c.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x1C0) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if ((f & 0x8) && what != 2) {
        return 1;
    }
    if (o->act[1] == 0xBA) {
        return 1;
    }
    switch (what) {
    case 9:
        if (o->act[0] == 1 && o->act[1] == 0x98) {
            break;
        }
    case 1:
    case 3:
    case 6:
        if (Char_IsBusyForItem(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (Char_IsBusyForItem(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* File 2's scissortail picks what to do about its target. Without one it goes on as it was. While its set is quiet
   (D_0071A069) or its interest in the target is under 250, it idles (reroll_actor_step). Otherwise it remembers its old
   action and lets choose_response_action pick: before an attack it first runs (action 1, step 5, piece 5); while
   running it turns (step 8) when the target is more than 0x800 (about 11 degrees; 0x10000 a full turn) to either side;
   leaving the run for another step it starts at piece 10. Then Scissortail_SetStepTimersF2 runs and the change is sent
   to the other players' machines (tellOthers 7).
   Name: worked out from what it does.
   How the games differ: File 1's is in enemies/scissortail/scissortail_set_action.c.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_ReactToTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        reroll_actor_step(t);
        return;
    }
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        reroll_actor_step(t);
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((s8)choose_response_action(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->prevAct[0] == 1 && t->prevAct[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    Scissortail_SetStepTimersF2(t);
    t->tellOthers = 7;
}

/* Gives the character a status: mode 1 bleeding (status bit 1), mode 4 status bit 4, mode 2 poisoned. Poison starts
   only once: it sets bit 2, the poison's hurt timer to 1 second (30 frames at 30 a second) and its length to a random
   40 to 150 seconds (2400 to 8999 sixtieths of a second, halved to frames at the game's 30 a second), starts the poison
   effect and tells the other players' machines (update kind 0xE). Runs when an enemy's hit poisons by chance
   (player.c), and with mode 1 when a character is grabbed (Player_StartGrabbed) or hurt by certain hits.
   Name: worked out from what it does.
   Code note: the default case comes first and the countdown is one ?: so the compare chain's delay slots match the
   original; written this way so it rebuilds the original exactly.

   Games: File 2 only.
   Versions: Japanese. */
void set_status_bit_or_start_poison(DrawObjFull *o, s32 mode) {
    switch (mode) {
    default:
        return;
    case 1:
        o->status |= 1;
        break;
    case 2:
        if (!(o->status & 2)) {
            o->status |= 2;
            o->poisonTick = gOptions.halfRate ? 0x1E : 0x3C;
            o->poisonTime = gOptions.halfRate ? ((u16)random_number(1) % 0x19C8 + 0x960) / 2
                    : (u16)random_number(1) % 0x19C8 + 0x960;
            Effect_NewPoisonEffect(o);
            Char_SendUpdate(o, 0xE); /* (online) tell the other players' machines (update kind 0xE) */
        }
        break;
    case 4:
        o->status |= 4;
        break;
    }
}
