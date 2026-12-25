/* BOTH GAMES | game > player > movement > char_step_lift_zones.c */
/* Player movement: going up and down on a "lift floor" (steps 0xF, 0x10 and 0x34 of the normal action).

   Games: Both games.
   Versions: Japanese. */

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


/* Handles the forward and back buttons while a character is on a lift floor.

   What the player sees: holding forward moves the character one way along it, back the other way; letting go stops it;
   at the ends it steps off.
   When the game runs it: once a frame in steps 0x34 (stopped), 0xF (going forward) and 0x10 (going back).
   In: o, the character. Out: 1 when the buttons switched step 0xF or 0x10 straight to another step; 0 otherwise.

   Zone_CheckLiftFloor says what lies ahead that way: 0 nothing (stop: step 0x34, standing on the lift floor), 1 more of
   the lift floor (keep going: step 0xF moving forward along it, 0x10 moving back), 2 the end (forward: step 0x35,
   stepping off at the far end; back: act on the zone touched), 3 (forward only) step 0x63 (another way off; what the
   player sees there is not known yet). Steps 0xF and 0x10 look only when their piece 3 is reached.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
