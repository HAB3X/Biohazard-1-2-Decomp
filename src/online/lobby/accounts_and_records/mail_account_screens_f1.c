/* FILE 1 JP/US ONLY | online > lobby > accounts and records > mail_account_screens_f1.c */
/* The marker beside the chosen entry of the lobby's account lists. Part of NETWK.BIN, the program the disc loads for
   the online lobby.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

typedef struct { u8 unk0; u8 unk1; u8 unk2[2]; s8 unk4; u8 unk5[0x1D]; s16 unk22; } ObMark;

/* switch_account_marker: picks the picture for the marker beside the chosen account in the lobby's account lists. It
   runs every frame for the marker. In: m, the marker. The first frame (step 0) switches the marker on (unk1) and
   moves to step 1 at once. Step 1 then chooses picture 0x1F or 0x1E each frame, by whether the chosen account's
   entry in the table D_006A7CD0 is 0.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void switch_account_marker(ObMark *m) {
    NetLobbySel *sel = gLobbySelection;

    switch (m->unk4) {
    case 0:
        m->unk4++;
        m->unk1 = 1;
    case 1:
        if (D_006A7CD0[sel->unk6][0] == 0) {
            m->unk22 = 0x1F;
        } else {
            m->unk22 = 0x1E;
        }
        break;
    }
}
