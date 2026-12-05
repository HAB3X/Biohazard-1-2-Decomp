/* Pack files (areas, models, textures): the part count.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Pack_Count CngSessionStatGet

#include "mh2/common.h"
#include "mh2/area.h"
#include "mh2/packs.h"

/*
 * A pack file (areas, models, textures): an s32 count of parts, then per
 * part its offset from the pack's start and its size, s32 each.
 */

/* The pack's part count. */
// src: MH2 0x003362E0
// src: MH1-SYM 0x0022E850
s32 Pack_Count(s32 *pack) {
    return *pack;
}
