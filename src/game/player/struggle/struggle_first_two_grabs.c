/* BOTH GAMES | game > player > struggle > struggle_first_two_grabs.c */
/* A character held by an enemy (action 5, the "struggle"): File 2's list of struggle steps, and the step for the first
   two kinds of grab.

   Games: Both games.
   Versions: Japanese. */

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
/* Runs a held character's struggle (action 5) for one frame, by its step.

   What the player sees: the character struggles in the enemy's grip; which struggle depends on the enemy that holds it.
   When the game runs it: once a frame while the character is in action 5.
   In: o, the character. Out: what the step's function returns; or, when an animation change was ordered from outside,
   that order's number (flag 4 is set so the step starts afresh).

   The steps (o->act[1]): 1 and 2 are Struggle_StepGrab1And2 below; the others have their own functions, most still
   under address names. Steps 3, 9, 10, 12 and any number not listed share func_00567830.

   Games: File 2 only.
   Versions: Japanese. */
s32 Struggle_RunStepF2(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
        return r;
    }
    if (is_locally_controlled_actor(o) == 1) {
        Camera_ToggleOverride(); /* the camera's override is switched for the character played on this machine */
    }
    func_00631CE0(o); /* File 2's extra part of every struggle frame */
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o); /* on the first frame: pick which bar the struggle shows */
    }
    /* The steps. */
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
}
#endif

/* Struggle steps 1 and 2: the character is held by the first or second kind of grab.

   What the player sees: the character strains against the enemy; pressing buttons fast wears the hold down. It breaks
   free, is hurt, or, at the last health point, is killed.
   When the game runs it: once a frame while the character is in action 5, step 1 or 2 (the pieces themselves are moved
   on by the animation code; this function only decides the jumps).
   In: o, the character. Out: 1 when the struggle ended and the normal action was started this frame; 0 otherwise.

   By the piece (o->act[2]):
        0          set how many presses the hold takes, from the table D_006E7840 (by grab and by character); note
                   whether the character is at its last health point (flag 0x200)
        2          count the presses
        3          hit flag 1 set: jump to piece 0xA
        3 to 6     count the presses; when none are left: grab 1 jumps to piece 0x14 (if the count's top bit is set)
                   or, in pieces 5 and 6 with more than 1 health, to 0xA; grab 2 jumps to 0xA from piece 5
        0x1E       set the count again
        0x1F to 0x22  count the presses; from 0x21, when none are left (and not at the last health point): jump to 0x25
        if the count's top bit is set, else to 0x23 if it has health 0x34       the character dies: health 0 0xB, 0x15,
        0x24, 0x26  the recovery pieces: once the animation's two end marks are both set, one second safe from hits (30
        frames at 30 a second, 60 at 60), and back to the normal action
   Each jump is sent to the other players.

   Games: Both games.
   Versions: Japanese. */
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
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        }
        /* No "break": the count below runs for piece 3 too. */
    case 4:
    case 5:
    case 6:
        if (Player_ReduceMashCount(o) <= 0) {
            switch (o->act[1]) {
            case 1:
                if (o->struggle & 0x80) {
                    o->act[2] = 0x14;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                } else {
                    switch (o->act[2]) {
                    case 5:
                    case 6:
                        if (o->hp > 1) {
                            o->act[2] = 0xA;
                            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                        }
                        break;
                    }
                }
                break;
            case 2:
                if (o->act[2] == 5) {
                    o->act[2] = 0xA;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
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
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            } else if (o->hp > 0) {
                o->act[2] = 0x23;
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
        }
        break;
    case 0x34:
        o->hp = 0; /* no health left */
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
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
