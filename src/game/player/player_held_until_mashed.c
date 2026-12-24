/* BOTH GAMES | game > player > player_held_until_mashed.c */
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
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "movement_2_decls.h"
#include "game_effects_pool_decls.h"
#include "game_setup.h"
#include "player_held_until_mashed_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"


void Effect_RampAndStepSheet(Obj250L *p, f32 *v);
void update_ramp_follow_effect(Obj250L *p, f32 *v);
#ifdef VERSION_F2
#define func_00829830 Partner_TakeWayToRoom
#endif
void func_00829830(DrawObjFull *o, s32 a);

/* Held until the player works the 20 units of unkCDD down (step 0xC6) or another character helps from step 0xC3
   (step 0xC4).
   File 1 only. */
s32 Player_HeldUntilMashedOrHelped20(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 0x14;
        break;
    case 1:
    case 2:
        old = o->struggle;
        Player_ReduceMashCount(o);
        if ((s8)o->struggle <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else if ((s8)o->struggle != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* As Player_HeldUntilMashedOrHelped20 with 60 units and 1200 frames (600 at
   double speed), after which step 0xCA follows.
   File 1 only. */
s32 Player_HeldUntilMashedOrHelped60(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 0x3C;
        o->timer3 = gOptions.halfRate ? 0x258 : 0x4B0;
        break;
    case 1:
    case 2:
        old = o->struggle;
        Player_ReduceMashCount(o);
        if ((s8)o->struggle <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        if ((s8)o->struggle != old) {
            o->act[2] = 1;
        }
        if (o->timer3-- == 0) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    }
    return 0;
}

/* In sub-step 2: goes on and tells the others when a character is in step 0xC4, waits while one is in 0xC5, 0xC8 or
   0xC9, and with none of these ends (sub-step 0xFF).
   File 1 only. */
s32 Player_WaitForHelpers(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++; /* on to the next piece */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* Reads the controls in a waiting step: the action button and zones first, then step 0xD0 or 0xD1 by direction, or
   action 3 step 0x14 on controls 0x440.
   Both games. */
s32 Player_ReadControlsWhileWaiting(DrawObjFull *o) {
    u32 f;

    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->ctrl.pressed & CTRL_AIM_ANY) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Whether a character cannot be disturbed now: hidden, out of action, or in one of thirteen motions of action 1.
   File 1 only. */
s32 Char_CannotBeDisturbed(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->status & 0x178) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->motionKind) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
        return 1;
    }
    return 0;
}

/* Offline, takes a partner through the door it is at; out of our room it is hidden and its colour fade ended. Then
   it stands.
   Both games. */
void Npc_TakePartnerThroughDoor(DrawObjFull *o) {
    if (is_session_offline() != 0 && o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER && o->kind != 0) {
        o->unkBD0 = 0;
        func_00829830(o, 1);
        if (o->room != gOptions.room) {
            o->visible = 0; /* not drawn */
            o->flags &= ~0xC000;
            o->fadeStep = 0;
            o->fadeTime = 0;
            o->fadeColor = -1;
        }
        o->status &= ~VER(0x10000, 0x2000000);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Whether a poisoned character gives off its effect: not in flag 0x10000, and only in some motions.
   File 1 only. */
s32 Char_PoisonGivesOffEffect(DrawObjFull *o) {
    if (!(o->status & 2)) {
        return 0;
    }
    if (o->flags & 0x10000) {
        return 0;
    }
    switch (o->motionKind) {
    case 0x1A:
        if (o->act[1] == 0x34) {
            break;
        }
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

/* Update of a following effect, by its number (0 to 7); any other ends it.
   Both games. */
void Effect_StepFollowing(Obj250L *p) {
    switch (p->unk4) {
    case 0:
        Eff_StepParentDelayedUvGrid(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        Effect_RampAndStepSheet(p, &p->unkF0);
        break;
    case 5:
        update_ramp_follow_effect(p, &p->unkF0);
        break;
    case 6:
        Eff_StepFollowCurveSix(p, &p->unkF0);
        break;
    case 7:
        Eff_StepFollowCurveSeven(p, &p->unkF0);
        break;
    default:
        Effect_Free(p);
        break;
    }
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 9
   and 11 to 13), less than 500 away. Keeps the way there, the turn and whether it is more than 200 away.
   File 1 only. */
s32 Target_UpdateSavedOffset(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0, 1 and
   3 to 14), less than 500 away. Keeps the way there, the turn and whether it is more than 200 away.
   File 1 only. */
s32 Target_UpdateSavedOffsetB(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (1 to 7),
   less than 500 away. Keeps the way there, the turn and whether it is more than 200 away.
   File 1 only. */
s32 Target_UpdateSavedOffsetC(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Caches a follow effect's parent position and steps its 2x4 UV grid every two frames after a 22-frame delay.
   Both games. */
void Eff_StepParentDelayedUvGrid(Obj250L *p) {
    UvGridEffect *e = (UvGridEffect *)p;
    Obj250L *parent = e->parent;

    if (parent == NULL) {
        e->step = 3;
    }
    switch (e->step) {
    case 0:
        e->flags = 0x2C2C3;
        e->pos = parent->pos;
        e->scaleZ = 1.0f;
        e->scaleY = 1.0f;
        e->scaleX = 1.0f;
        e->colB = 1.0f;
        e->colG = 1.0f;
        e->colR = 1.0f;
        e->colA = 0.75f;
        e->visible = 1; /* drawn */
        e->step++;
        e->stepU = 0.5f;
        e->stepV = 0.25f;
        e->row = 0;
        e->col = 0;
        e->wait = 2;
        e->delay = 22;
        e->uvZero1 = 0.0f;
        e->uvZero0 = 0.0f;
        e->uvScaleU = 1.0f;
        e->uvScaleV = 1.0f;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        if (e->wait <= 0) {
            e->wait = 2;
            if (++e->col >= 2) {
                e->u = 0.0f;
                e->col = 0;
                if (++e->row >= 4) {
                    e->v = 0.0f;
                    e->row = 0;
                } else {
                    e->v += e->stepV;
                }
            } else {
                e->u += e->stepU;
            }
        }
        e->wait--;
        break;
    case 2:
        e->step++;
        e->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}
