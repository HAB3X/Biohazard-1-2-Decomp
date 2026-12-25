/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > search_cursor.c */
/* NETWK.BIN: the room making screen's cursor (the screen where the player sets a new room's name, password and
   rules; the code first called it a search screen).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "netwk_arealist.h"
#include "search_cursor_decls.h"

/* RoomSearch_SettleCursor: on the room making screen, moves the cursor past the lines that cannot be chosen.

   The screen's lines are: 0 the name box, 1 the password box, 2 to 7 the room's rules (each rule and its choice;
   the code's tables call them "areas"). The rules data the server sent says which lines are on: its first byte turns
   the name box on (1), the password-box mark turns the password box on, and each rule has its own switch; a count
   says how many rules there are. In: at, the line the cursor has just moved to; prev, the line it came from. Moving
   up, it steps further up until a line that can be chosen; if there is none, it stays on prev. Moving down, it steps
   further down; 8 (the line after the rules) comes out when no rule below can be chosen. Out: the line the cursor
   ends on. Runs whenever the cursor moves on that screen (RoomEntryScreen_Run).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 RoomSearch_SettleCursor(u8 at, u8 prev) {
    s32 i;

    /* Moving up. */
    if (at < prev) {
        /* On a rule line: not past the last rule there is, then up to the first rule that is on. */
        if (at >= 2) {
            if (at < 8) {
                if (gNetAreaCount[0] < at - 1) {
                    at = gNetAreaCount[0] + 1;
                }
                if (at >= 2) {
                    do {
                        if (gNetAreaList[at - 2].enabled == 1) {
                            return at;
                        }
                        at--;
                    } while (at >= 2);
                }
            }
        }
        /* The password box, if it is on; else on up to the name box. */
        if (at == 1) {
            if (gNetPasswordBoxOn[0] == 1) {
                return at;
            }
            at = 0;
        }
        /* The name box, if it is on (the rules data's first byte); else stay where the cursor was. */
        if (at == 0) {
            if (gNetAreaList[0].unk0[0] == 1) {
                return 0;
            }
            return prev;
        }
    } else if (prev < at) {
        /* Moving down: the password box if it is on, else on to the rules. */
        if (at == 1) {
            if (gNetPasswordBoxOn[0] == 1) {
                return at;
            }
            at = 2;
        }
        /* The first rule at or below that is on; 8 when there is none. */
        if (at >= 2 && at < 8) {
            for (i = at - 2; i < gNetAreaCount[0]; i++, at++) {
                if (gNetAreaList[i].enabled == 1) {
                    return at;
                }
            }
            return 8;
        }
    }
    return at;
}
