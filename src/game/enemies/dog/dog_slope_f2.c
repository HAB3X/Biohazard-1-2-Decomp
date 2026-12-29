// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_slope_f2.c */
/* How File 2's dogs stand on a slope. */

#include "common.h"
#include "enums/floor_kind.h"
#include "enums/scenario.h"
#include "dog_slope_f2.h"

/* Pitches the dog to the floor under its front, by the height there; level when the step is too high or too low.
   Not in the scenario Desperate Times, where dogs stay level.
   Runs when Dog_Update calls it. */
void Dog_PitchToSlope(SlopeActor *t) {
    u8 kindAhead;
    u8 kindHere;
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs;
    u8 kind;
    f32 here;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    ClearBytes(&ofs, sizeof(ofs));
    if (gOptionsScenario[0] == SCENARIO_DESPERATE_TIMES) {
        return;
    }
    if (t->noFloor == 1 && t->act[0] != 2) {
        return;
    }
    Coll_GetFloorHeight((Vec3 *)t->pos, &kindHere, 1);
    if (kindHere == 1) {
        t->floorKind = kindHere;
    }
    here = t->floorY;
    kind = t->floorKind;
    ofs.z = t->length - 10.0f;
    flvecRotY(&ofs, D_0024928C * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&ahead, &ofs, t->prevPos);
    ahead.y = Coll_GetFloorHeight(&ahead, &kindAhead, 0xFF);
    if (kind == FLOOR_KIND_NONE || kindAhead == FLOOR_KIND_NONE) {
        return;
    }
    diff = flAbs(ahead.y - here);
    if (kind == 1 || kindAhead == 1) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = here;
        base.z = t->pos[2];
    } else if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = here;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base, &flat);
    hyp = flvecCalcDistance(&base, &pt);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    /* match: the extra casts before the minus; without them three instructions are missing. */
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / D_0024928C);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / D_0024928C);
    }
}
