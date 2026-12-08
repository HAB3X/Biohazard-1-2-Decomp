#include "common.h"
#include "object.h"
#include "game.h"
s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 leave_walk_state(DrawObjFull *o);

s32 func_00620E30(DrawObjFull *o);

s32 func_00620E30(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && leave_walk_state(o)) {
        return 1;
    }
    return 0;
}
