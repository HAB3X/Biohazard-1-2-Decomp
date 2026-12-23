/* BOTH GAMES | game > player > hurt > hurt_die_without_motion.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "hurt_terminal_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_player_hurt_decls.h"
#include "game_items_item_actions_decls.h"
#include "hurt_die_without_motion_decls.h"
#include "enums/actor_type.h"
void Player_DieWithoutMotion(DrawObjFull *o);

/* A player dying without a motion: health 0, leaves the room, and our own player makes sound 0.
   Both games. */
void Player_DieWithoutMotion(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x120, 0x140);
            o->unk_D10 = 1;
            o->hp = 0;
            Char_SaveStart(o);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            if (o->type == ACTOR_TYPE_PLAYER) {
                announce_own_player_left_room(o->kind);
            }
            if (is_locally_controlled_actor(o) == 1) {
                gGame.ownCharOut = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

/* Runs a character's action 4 (dying) by its step: puts the item in hand away and drops what it carries first.
   File 1 only. */
void Actor_RunDeadAction(DrawObjFull *o) {
    o->status |= 0x20000;
    if (o->handItem != 0) {
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    if (!(o->flags & 0x2000000)) {
        Char_DropHeldItems(o, 0);
    }
    if (o->act[1] != 7 && o->act[1] > 0 && o->act[2] == 0 && is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(o);
        break;
    case 1:
        Char_StepTerminalMotion(o);
        break;
    case 2:
        Player_DieWithoutMotion(o);
        break;
    case 3:
        Char_StepDeathFall(o);
        break;
    case 4:
        Char_StepDead(o);
        break;
    case 5:
        Actor_DieHiddenLoud(o);
        break;
    case 6:
        Actor_DieHiddenLoudB(o);
        break;
    case 7:
        Char_RemoveDeadFromGame(o);
        break;
    case 8:
        Actor_DieHiddenLoudC(o);
        break;
    case 9:
        Player_DieAsIfHitFromBehind(o);
        break;
    case 10:
        Actor_DieVisible(o);
        break;
    case 11:
        Actor_DieVisibleB(o);
        break;
    default:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Starts terminal death motion 0x1043 or 0x1044 from torso orientation (or sub-step 1..2) and ticks its tracks.
   Both games. */
void Char_StepTerminalMotion(Character *o) {
    o->moveFlags |= 0x1C;
    o->noHitTimer = 0xFF;
    if (o->flags & 4) {
        o->flags &= ~4;
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = 0.0f;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x160, 0x1C0);
            o->unk_D10 = 1;
            o->hp = 0;
            Char_SaveStart((DrawObjFull *)o);
        case 1:
            o->act[2]++;
            or_primary_motion_track_flags_82((DrawObjFull *)o);
            switch (o->act[3]) {
            case 1:
                Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                break;
            default:
                if ((u16)(Geom_HeadingTo(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) <
                    0x8000) {
                    Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                    o->act[3] = 1;
                } else {
                    Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                    o->act[3] = 2;
                }
                break;
            }
            Actor_SetTrackRestartMarks((DrawObjFull *)o);
            break;
        case 2:
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
            break;
        }
    }
}
