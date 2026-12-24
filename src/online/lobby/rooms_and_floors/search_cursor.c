/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > search_cursor.c */
/* NETWK.BIN: the room search screen's cursor.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "netwk_arealist.h"
#include "search_cursor_decls.h"

/* RoomSearch_SettleCursor: on the lobby's "search for a room" screen, moves the cursor past the lines that cannot be
   chosen.

   The screen's lines are: 0 the name box, 1 the password box, 2 to 7 the areas. Some may be switched off. In: at,
   the line the cursor has just moved to; prev, the line it came from. Moving up, it steps further up until a line
   that can be chosen; if there is none, it stays on prev. Moving down, it steps further down; 8 comes out when no
   area below can be chosen. Out: the line the cursor ends on.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 RoomSearch_SettleCursor(u8 at, u8 prev) {
    s32 i;

    if (at < prev) {
        if (at >= 2) {
            if (at < 8) {
                if (D_005FFF94[0] < at - 1) {
                    at = D_005FFF94[0] + 1;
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
        if (at == 1) {
            if (D_005FFF41[0] == 1) {
                return at;
            }
            at = 0;
        }
        if (at == 0) {
            if (gNetAreaList[0].unk0[0] == 1) {
                return 0;
            }
            return prev;
        }
    } else if (prev < at) {
        if (at == 1) {
            if (D_005FFF41[0] == 1) {
                return at;
            }
            at = 2;
        }
        if (at >= 2 && at < 8) {
            for (i = at - 2; i < D_005FFF94[0]; i++, at++) {
                if (gNetAreaList[i].enabled == 1) {
                    return at;
                }
            }
            return 8;
        }
    }
    return at;
}
