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

/* Copies an attack's reply number into the character or enemy making the attack (what the number is used for is not
   known yet), and sets four bytes after it to 0xFF (none). The attack record keeps the number at byte 0x1B; the
   attacker keeps it at byte 0x116, the four bytes are 0x117 to 0x11A. When the attacker belongs to another (byte 0x28,
   as a shot belongs to whoever fired it), that owner gets the number first and the attacker then gets the same.
   Attacks_UpdateInProgress calls it every frame for each attack still going on. What the player sees is not shown by
   this code.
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

/* Answers 1 when a character may stop the item action it is doing, else 0. Yes when its byte 2 is 0 (not known yet) and
   it is standing idle in a zone (Char_CheckZonesAndIdle), or when its motion has passed the point where it may be cut
   (bit 0x80 of byte 0xCE2), the player presses either aim control (CTRL_AIM_ANY, 0x440) and the weapon-ready step
   (Char_StepReadyWeapon) agrees. Char_RunItemActionStep asks it every frame while an item action runs, so the player
   can cut an item use short to aim.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_MayBreakOffActionNarrow(u8 *o) {
    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o[CHR(0xCE2)] & 0x80) != 0) {
        if ((FIELD(o, u32, CHR(0xF80)) & 0x440) == 0) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}
