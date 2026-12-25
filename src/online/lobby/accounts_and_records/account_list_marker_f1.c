/* FILE 1 JP/US ONLY | online > lobby > accounts and records > account_list_marker_f1.c */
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
   runs every frame for the marker. In: m, the marker. The first frame (step 0, in unk4) switches the marker on (unk1)
   and runs on into step 1 at once. Step 1 then chooses its picture (unk22) each frame: picture 31 (0x1F) when the
   chosen account is in the account menu's first column (its entry in the menu's list, D_006A7CD0, says column 0; see
   AccountMenu_Start), else picture 30 (0x1E) for the second column. What the two columns stand for is not known yet.
   The marker's bytes are still named by their place (unk1, unk4, unk22).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void switch_account_marker(ObMark *m) {
    NetLobbySel *sel = gLobbySelection;

    switch (m->unk4) {
    case 0:
        m->unk4++;
        m->unk1 = 1;
        /* fallthrough: on into step 1 */
    case 1:
        if (D_006A7CD0[sel->unk6][0] == 0) {
            m->unk22 = 0x1F;
        } else {
            m->unk22 = 0x1E;
        }
        break;
    }
}
