// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > aim_and_strike_checks_f2.c */
/* What File 2's player can do from a weapon held ready: turn, step, let go, fire or strike again. */

#include "common.h"
#include "enums/actor_type.h"
#include "aim_and_strike_checks_f2.h"
#include "ctrl_bits.h"

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* From a weapon held ready: an automatic one (flag 8) is lowered when its button is let go or it is empty; else what
   the weapon does next. Returns 1 when a step started.
   File 2 only. */
s32 Char_CheckReadyWeapon(DrawObjFull *o) {
    u32 flags;
    u32 pad;
    u8 kept;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    flags = gWeapons[(u16)o->weaponKind].flags;
    if (flags & 8) {
        pad = o->ctrl.cur;
        if (!(pad & CTRL_CONFIRM)) {
            start_step(o, 2, 8);
            return 1;
        }
        if (!(pad & CTRL_AIM_ANY)) {
            start_step(o, 2, 8);
            return 1;
        }
        if (gRoomItemCount[o->handItem][0] == 0) {
            start_step(o, 2, 8);
            return 1;
        }
        if ((flags & 0x200000) && (pad & CTRL_USE_ITEM) && (pad & 0xF)) {
            kept = o->act[3];
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0x14;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = kept;
            func_00556720(o);
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) && (o->ctrl.cur & 0xB3F) && Char_StepReadyWeapon(o) != 0) {
        return 1;
    }
    return 0;
}

/* While aiming and turning left: fire, step, aim at another target, reload while moving, or stop turning. Returns 1
   when a step started.
   File 2 only. */
s32 Char_CheckAimTurnLeft(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 9);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && Char_StartOwnSpecialStep(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        if (!(o->ctrl.cur & CTRL_AIM)) {
            return 0;
        }
        o->target = (void *)Char_PickAimTarget(o);
        if (((ActorF2 *)o)->unkCE4 != 0xFF) {
            start_step(o, 2, 10);
            return 1;
        }
    }
    if (D_006E5945[(u16)o->weaponKind].kind != 0xC && (o->ctrl.cur & CTRL_USE_ITEM) && (o->ctrl.cur & 0xF)) {
        start_step(o, 2, 0x32);
        func_00556720(o);
        return 1;
    }
    ((ActorF2 *)o)->unkCE4 = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        start_step(o, 2, 9);
        return 1;
    }
    return 0;
}

/* Char_CheckAimTurnLeft for turning right.
   File 2 only. */
s32 Char_CheckAimTurnRight(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 9);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && Char_StartOwnSpecialStep(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        if (!(o->ctrl.cur & CTRL_AIM)) {
            return 0;
        }
        o->target = (void *)Char_PickAimTarget(o);
        if (((ActorF2 *)o)->unkCE4 != 0xFF) {
            start_step(o, 2, 10);
            return 1;
        }
    }
    if (D_006E5945[(u16)o->weaponKind].kind != 0xC && (o->ctrl.cur & CTRL_USE_ITEM) && (o->ctrl.cur & 0xF)) {
        start_step(o, 2, 0x32);
        func_00556720(o);
        return 1;
    }
    ((ActorF2 *)o)->unkCE4 = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        start_step(o, 2, 9);
        return 1;
    }
    return 0;
}

/* After a strike: the button pressed in time makes the next one follow, pressed at another time spoils it. Returns 1
   when a step started.
   File 2 only. */
s32 Char_CheckNextStrike(DrawObjFull *o) {
    ComboTimes *t = D_007293F8[o->unkBCA[3]];

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (((ActorF2 *)o)->motionTracks >= t->from && ((ActorF2 *)o)->motionTracks <= t->to) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 12;
            return 1;
        }
        break;
    case 5:
        if (o->unkBCA[3] == 1 && (o->ctrl.pressed & CTRL_CONFIRM)) {
            if (((ActorF2 *)o)->motionTracks >= t->from2 && ((ActorF2 *)o)->motionTracks <= t->to2) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 13;
            return 1;
        }
        break;
    case 8:
        if (o->unkBCA[3] == 1 && (o->ctrl.pressed & CTRL_CONFIRM)) {
            if (((ActorF2 *)o)->motionTracks >= t->from3 && ((ActorF2 *)o)->motionTracks <= t->to3) {
                o->act[2] = 9;
                return 1;
            }
            o->act[2] = 14;
            return 1;
        }
        break;
    }
    if (o->motionPassed & 0x80) {
        if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}
