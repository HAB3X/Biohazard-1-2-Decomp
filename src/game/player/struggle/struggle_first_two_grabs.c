/* BOTH GAMES | game > player > struggle > struggle_first_two_grabs.c */
/* A character held by an enemy (action 5, the "struggle"): File 2's runner of the held steps' control checks, and the
   check of held steps 1 and 2 (step 1 is the zombie's hold), which both games use. Frames: 30 a second.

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
/* File 2's control check for action 5 (being held): runs the check of the held step. The character struggles in the
   enemy's grip; which struggle depends on the enemy that holds it.
   When the game runs it: once a frame while the character is in action 5.
   In: o, the character. Out: what the step's function returns; or, when an animation change was ordered from outside,
   that order's number (mark 4 in its flags is set so the step starts afresh).

   The steps (o->act[1]): 1 and 2 are Struggle_StepGrab1And2 below; the others have their own checks, most still named
   by their code's address (struggle_f2.c, struggle_mash_steps.c): each loads, lowers and tests the button-press count
   of its own hold. Steps 3, 9, 10, 12 and any number not listed share the empty func_00567830.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does.

   How the games differ: File 1's is Player_StepStruggle (struggle.c). File 2's also runs the code at 0x00631CE0 every
   frame (for this machine's own player it sends the count of shots used, update kind 6, when there is one), and has a
   step 22 check but none for steps 16 and 21 (those take func_00567830).

   Games: File 2 only.
   Versions: Japanese. */
s32 Struggle_RunStepF2(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4; /* mark 4 in its flags: the animation change waits for the step to take it */
        return r;
    }
    if (is_locally_controlled_actor(o) == 1) {
        Camera_ToggleOverride(); /* the camera's override is switched for the character played on this machine */
    }
    func_00631CE0(o); /* File 2's extra part of every struggle frame: send our player's count of shots used */
    if (o->act[2] == 0) {
        /* on the first frame: set mark 0x800000 in its flags (always, or for an offline computer partner by chance) */
        choose_actor_gauge_flag(o);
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

/* Action 5, steps 1 and 2's control check (Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2; step 1 is the
   zombie's hold, held_by_zombie.c; which enemy holds in step 2 is not worked out here): the character strains against
   the enemy, and pressing buttons fast wears the hold down. It breaks free,
   is hurt, or at its last health is killed. Runs once a frame while the character is held in step 1 or 2; the
   animation moves the pieces (o->act[2]) on, and this check only makes the jumps. Each jump is sent to the other
   players' machines.
   In: o, the character. Out: 1 when the hold ended and normal moving started this frame, else 0.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does.

   Pieces:
   - 0: loads the button-mash count for this grab and character (D_006E7840, the table of counts, eight bytes a row:
     row 1 for grab 1, row 2 for grab 2) and notes (mark 0x200 of its flags) whether the character has only 1 health
     left.
   - 2: lowers the count as the player mashes (Player_ReduceMashCount).
   - 3: when mark 1 of its hit marks is on (hitFlags, byte 0x143; what sets that mark is not worked out yet), jumps to
     piece 0xA; else runs on into the count below.
   - 3 to 6: lower the count. When it is used up: in grab 1, to piece 0x14 when the count's mark 0x80 is on, else
     from piece 5 or 6 to piece 0xA with more than 1 health; in grab 2, from piece 5 to piece 0xA.
   - 0x1E: loads the count again (a second round of the hold).
   - 0x1F and 0x20: lower the count.
   - 0x21 and 0x22: unless mark 0x200 is on, once the count is used up: to piece 0x25 when its mark 0x80 is on, else to
     piece 0x23 while it has any health.
   - 0x34: the character dies (health 0).
   - 0xB, 0x15, 0x24, 0x26: the recovery pieces. Once the animation passes its two end marks (unkCE2, the animation's
     passed marks at byte 0xCE2: 0x80 and 0x40), the character cannot be hit for 1 second (30 frames at 30 a second)
     and moves normally again (action 1, step 0).

   Games: Both games.
   Versions: Japanese. */
s32 Struggle_StepGrab1And2(DrawObjFull *o) {
    u8 row;

    switch (o->act[2]) {
    case 0:
        row = (o->act[1] == 1) ? 1 : 2;
        /* the presses needed to break free: this hold's count for this character */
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
        /* the presses needed to break free: this hold's count for this character */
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
            /* its no-hit timer (byte 0x32): one second, 30 frames at 30 a second (60 at 60) */
            o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20; /* mark 0x20: the animation was cut short */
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
