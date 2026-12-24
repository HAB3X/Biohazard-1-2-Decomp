/* BOTH GAMES | game > player > struggle > struggle_first_two_grabs.c */
/* The struggle steps of grabs 1 and 2, and File 2's struggle dispatcher. */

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
#include "camera.h"
#include "zone.h"
#include "struggle_first_two_grabs_decls.h"


#ifdef VERSION_F2
/* Runs a character's action 5 by its step, unless a motion change is pending.
   File 2 also runs func_00631CE0 first and has its own steps, with nothing in 3, 9, 10, 12, 16 or 21.
   File 2 only. */
s32 Struggle_RunStepF2(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
        return r;
    }
    if (is_locally_controlled_actor(o) == 1) {
        Camera_ToggleOverride();
    }
#ifdef VERSION_F2
    func_00631CE0(o);
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o);
    }
    /* File 2's own steps; the ones File 1 has in 3, 9, 10 and 12 do nothing here. */
    switch (o->act[1]) {
    case 0:
        return func_00568080(o);
    case 1:
        return Struggle_StepGrab1And2(o);
    case 2:
        return Struggle_StepGrab1And2(o);
    case 3:
        return func_00567830(o);
    case 4:
        return func_005689B0(o);
    case 5:
        return func_00569130(o);
    case 6:
        return func_00568830(o);
    case 7:
        return service_struggle_table_006E7860(o);
    case 8:
        return service_struggle_table_006E78D0(o);
    case 9:
        return func_00567830(o);
    case 10:
        return func_00567830(o);
    case 11:
        return service_struggle_table_006E7858(o);
    case 12:
        return func_00567830(o);
    case 13:
        return func_00568B30(o);
    case 14:
        return func_00568C40(o);
    case 15:
        return func_00568D50(o);
    case 17:
        return func_00569530(o);
    case 18:
        return func_00568E70(o);
    case 19:
        return func_00568EF0(o);
    case 20:
        return func_00569010(o);
    case 22:
        return func_00569450(o);
    default:
        return func_00567830(o);
    }
#else
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o);
    }
    switch (o->act[1]) {
    case 0:
        return service_struggle_table_006E7840(o);
    case 1:
        return Struggle_StepGrab1And2(o);
    case 2:
        return Struggle_StepGrab1And2(o);
    case 3:
        return service_struggle_table_006E7888(o);
    case 4:
        return service_struggle_table_006E7870(o);
    case 5:
        return service_struggle_table_006E78C8(o);
    case 6:
        return service_struggle_table_006E7868(o);
    case 7:
        return service_struggle_table_006E7860(o);
    case 8:
        return service_struggle_table_006E78D0(o);
    case 9:
        return service_struggle_table_006E7890(o);
    case 10:
        return service_struggle_table_006E7898(o);
    case 11:
        return service_struggle_table_006E7858(o);
    case 12:
        return service_struggle_table_006E78E0(o);
    case 13:
        return init_action_five_metric_71b9c8(o);
    case 14:
        return init_action_five_metric_71b9d0(o);
    case 15:
        return service_struggle_table_006E78A0(o);
    case 16:
        return service_struggle_table_006E78C0(o);
    case 17:
        return service_struggle_table_006E78D8(o);
    case 18:
        return init_action_five_metric_71b9f8(o);
    case 19:
        return service_struggle_table_006E78B0(o);
    case 20:
        return service_struggle_table_006E78B8(o);
    case 21:
        return func_00564DC0(o);
    default:
        return actor_action_three_default_zero_stub(o);
    }
#endif
}
#endif

/* Runs grab steps 1 and 2 of action 5: loads the character's struggle count from D_006E7840 row 1 or 2, answers hits
   and button-mash exhaustion across sub-steps 2..6 and 0x1E..0x22, clears health in sub-step 0x34, and returns to
   action 1 idle from the recovery sub-steps once motion flags 0x80 and 0x40 are both set.
   Both games. */
s32 Struggle_StepGrab1And2(DrawObjFull *o) {
    u8 row;

    switch (o->act[2]) {
    case 0:
        row = (o->act[1] == 1) ? 1 : 2;
        o->struggle = ((s8 (*)[8])D_006E7840)[row][o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
        Player_ReduceMashCount(o);
        break;
    case 3:
        if (o->hitFlags & 1) {
            o->act[2] = 0xA;
            Char_SendUpdate(o, 1);
            break;
        }
        /* fallthrough */
    case 4:
    case 5:
    case 6:
        if (Player_ReduceMashCount(o) <= 0) {
            switch (o->act[1]) {
            case 1:
                if (o->struggle & 0x80) {
                    o->act[2] = 0x14;
                    Char_SendUpdate(o, 1);
                } else {
                    switch (o->act[2]) {
                    case 5:
                    case 6:
                        if (o->hp > 1) {
                            o->act[2] = 0xA;
                            Char_SendUpdate(o, 1);
                        }
                        break;
                    }
                }
                break;
            case 2:
                if (o->act[2] == 5) {
                    o->act[2] = 0xA;
                    Char_SendUpdate(o, 1);
                }
                break;
            }
        }
        break;
    case 0x1E:
        row = (o->act[1] == 1) ? 1 : 2;
        o->struggle = ((s8 (*)[8])D_006E7840)[row][o->character];
        break;
    case 0x1F:
    case 0x20:
        Player_ReduceMashCount(o);
        break;
    case 0x21:
    case 0x22:
        if (!(o->flags & 0x200) && Player_ReduceMashCount(o) <= 0 &&
            o->act[2] >= 0x20) {
            if (o->struggle & 0x80) {
                o->act[2] = 0x25;
                Char_SendUpdate(o, 1);
            } else if (o->hp > 0) {
                o->act[2] = 0x23;
                Char_SendUpdate(o, 1);
            }
        }
        break;
    case 0x34:
        o->hp = 0;
        break;
    case 0xB:
    case 0x15:
    case 0x24:
    case 0x26:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
