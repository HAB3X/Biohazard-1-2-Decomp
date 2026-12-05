/* Writing a file to the disc path (debug output).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/screen_tex.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define File_Write flFileWrite
#define gCdromPrefix lit_269_0035BE00
#define gCdromSuffix lit_270_0035BE08

#include "mh2/common.h"
#include "mh2/dma.h"
#include "mh2/texture.h"
#include "mh2/render_state.h"
#include "mh2/hw_regs.h"
#include "mh2/prim.h"
#include "mh2/padio.h"
#include "mh2/packet_tim2.h"

extern char gCdromPrefix[];

extern char gCdromSuffix[];

char *strcpy(char *dst, const char *src);

char *strcat(char *dst, const char *src);

u32 strlen(const char *s);

char *strupr(char *s);

void MWSFD_GetCcirFx(void);

void MWSFD_CnvFrmUpHalfARGB8888(void);

s32 sceOpen(const char *path, s32 flags);

s32 sceClose(s32 fd);

s32 sceWrite(s32 fd, const void *buf, s32 size);

#define IO_WRITE 2
#define IO_CREATE 0x200
#define IO_TRUNCATE 0x400

/*
 * Creates or truncates cdrom0:NAME;1 (NAME upper-cased) and writes size
 * bytes of buf to it. Returns 1, or 0 when the file cannot be opened.
 * Debug_Printf uses it to start the debug log.
 */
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
    MWSFD_GetCcirFx();
    if ((fileDesc = sceOpen(path, IO_WRITE | IO_CREATE | IO_TRUNCATE)) < 0) {
        MWSFD_CnvFrmUpHalfARGB8888();
        return 0;
    }
    sceWrite(fileDesc, buf, size);
    sceClose(fileDesc);
    MWSFD_CnvFrmUpHalfARGB8888();
    return 1;
}

#pragma rodata on

extern char gCdromPrefix[8];

extern char gCdromSuffix[16];

#pragma explicit_zero_data on
#pragma explicit_zero_data reset
#pragma rodata off
