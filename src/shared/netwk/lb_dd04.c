/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dd04.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern BSSYS *bsSys;
void MoveAndTransSet();
s32 CheckHTMLSource();
s32 CheckAllImages();
void BsRequestCancelHtml();
void To_BodyMain_ActDsp();

// src: MH1 0x005F3920
void BsBody06_WaitCancel1() {
    MoveAndTransSet();
    switch (bsSys->x2E) {
    case 1:
    case 2:
        switch ((s8)CheckHTMLSource()) {
        case -1:
            To_BodyMain_ActDsp();
            break;
        case 0:
            break;
        case 1:
            To_BodyMain_ActDsp();
            break;
        }
        break;
    case 4:
        BsRequestCancelHtml();
        To_BodyMain_ActDsp();
        break;
    case 8:
    case 9:
        if ((s8)CheckAllImages() != 0) {
            To_BodyMain_ActDsp();
        }
        break;
    }
}
