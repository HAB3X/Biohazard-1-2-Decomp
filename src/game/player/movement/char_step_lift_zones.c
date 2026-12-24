/* BOTH GAMES | game > player > movement > char_step_lift_zones.c */
/* Steps 0xF, 0x10 and 0x34 on lift floors: checks forward and back against Zone_CheckLiftFloor to move between steps
   0xF, 0x10, 0x34, 0x35 and 0x63 or run a touched zone action. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "shot.h"
#include "player_movement.h"
#include "char_step_lift_zones_decls.h"


/* Steps 0xF, 0x10 and 0x34 on lift floors: checks forward and back against Zone_CheckLiftFloor to move between steps
   0xF, 0x10, 0x34, 0x35 and 0x63 or run a touched zone action. Returns 1 when step 0xF or 0x10 switches directly from
   held directions.
   Both games. */
s32 Char_StepLiftZones(DrawObjFull *o) {
    u32 f;

    switch (o->act[1]) {
    case 0x34:
        if (o->ctrl.cur & CTRL_FORWARD) {
            switch ((u8)Zone_CheckLiftFloor(0, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 1:
                Char_StartAction(o, 1, 0xF);
                break;
            case 2:
                Char_StartAction(o, 1, 0x35);
                break;
            case 3:
                Char_StartAction(o, 1, 0x63);
                break;
            }
        }
        if (o->ctrl.cur & CTRL_BACK) {
            switch ((u8)Zone_CheckLiftFloor(1, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 1:
                Char_StartAction(o, 1, 0x10);
                break;
            case 2:
                Char_TouchZonesAndAct(o);
                break;
            }
        }
        break;
    case 0xF:
        if (o->act[2] == 3) {
            f = o->ctrl.cur;
            if (f & CTRL_BACK) {
                Char_StartAction(o, 1, 0x10);
                return 1;
            }
            if (!(f & CTRL_FORWARD)) {
                Char_StartAction(o, 1, 0x34);
                return 1;
            }
            switch ((u8)Zone_CheckLiftFloor(0, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 2:
                Char_StartAction(o, 1, 0x35);
                break;
            case 3:
                Char_StartAction(o, 1, 0x63);
                break;
            }
        }
        break;
    case 0x10:
        if (o->act[2] == 3) {
            f = o->ctrl.cur;
            if (f & CTRL_FORWARD) {
                Char_StartAction(o, 1, 0xF);
                return 1;
            }
            if (!(f & CTRL_BACK)) {
                Char_StartAction(o, 1, 0x34);
                return 1;
            }
            switch ((u8)Zone_CheckLiftFloor(1, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 2:
                Char_TouchZonesAndAct(o);
                break;
            }
        }
        break;
    }
    return 0;
}
