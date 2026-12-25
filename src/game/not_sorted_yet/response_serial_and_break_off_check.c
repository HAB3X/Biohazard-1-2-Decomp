/* BOTH GAMES | game > not sorted yet > response_serial_and_break_off_check.c */
/* Two small helpers: the copy of an attack packet's reply number into an actor and its linked partner, and (File 1)
   whether a character may break off its item action.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "actor_steps_f2.h"
s32 Char_StepReadyWeapon(void *o);

/* Copies the response serial of a packet into the actor (and its linked partner) and clears four related bytes.
   Attacks_UpdateInProgress calls it every frame for an attack in progress.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void restore_packet_response_serial(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    u8 *b = NULL;
    u8 *linked = *(u8 **)(a + 0x28);

    if (linked != NULL) {
        b = a;
        a = linked;
    }
    a[0x116] = p[0x1B];
    a[0x11A] = a[0x119] = a[0x118] = a[0x117] = 0xFF;
    if (b != NULL) {
        b[0x116] = a[0x116];
        b[0x11A] = b[0x119] = b[0x118] = b[0x117] = 0xFF;
    }
}

#include "talkcond.h"

/* Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is pressed
   and its policy allows it. Char_RunItemActionStep asks it every frame while an item action runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_MayBreakOffActionNarrow(u8 *o) {
    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o[0xCE2] & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0x440) == 0) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}
