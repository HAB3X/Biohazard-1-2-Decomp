/* BOTH GAMES | engine > files and disc > debug_file_write.c */
/* Writing a file to the disc path (debug output).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/screen_tex.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define File_Write flFileWrite
#define gCdromPrefix gFlDiscDevice
#define gCdromSuffix gFlDiscFileVersion

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/render_state.h"
#include "capcom/hw_regs.h"
#include "capcom/prim.h"
#include "capcom/padio.h"
#include "capcom/packet_tim2.h"
#include "netwk_lobby_screens.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "cri/sifdev_2.h"

char *strcat(char *dst, const char *src);
char *strupr(char *s);

#define IO_WRITE 2
#define IO_CREATE 0x200
#define IO_TRUNCATE 0x400

extern char gCdromPrefix[];     /* "cdrom0:" */
extern char gCdromSuffix[];     /* ";1" */

/* File_Write: writes a block of memory out as a file, for the developers. The finished game has no use for it; only
   the log (flLogOut) calls it, by its name in the symbol list, flFileWrite (the #define above makes the two one).

   In: name, the file's name; buf and size, the bytes and how many. The name is put in capitals between the disc's
   prefix and suffix ("cdrom0:" ... ";1"). The file is made, or emptied if it exists, and the bytes written. The two
   calls to the sound streamer (adxm, CRI's ADX sound code) keep its disc reading out of the way meanwhile. Out: 1 when
   written; 0 when the file could not be opened.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017FBA0
// src: MH1 0x0016F370
s32 File_Write(const char *name, const void *buf, s32 size) {
    char path[2048];
    char *nameStart;
    s32 fileDesc;

    strcpy(path, gCdromPrefix);
    nameStart = path + strlen(path);
    strcat(path, name);
    strupr(nameStart);
    strcat(path, gCdromSuffix);
    adxm_lock_counted();
    if ((fileDesc = sceOpen(path, IO_WRITE | IO_CREATE | IO_TRUNCATE)) < 0) {
        adxm_unlock_counted();
        return 0;
    }
    sceWrite(fileDesc, buf, size);
    sceClose(fileDesc);
    adxm_unlock_counted();
    return 1;
}
