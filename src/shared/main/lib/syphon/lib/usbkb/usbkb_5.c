// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0048AB18 semaid_rpc
#define D_004F5780 USBKB
#define D_004F5820 cdUsbKeybd

extern int D_0048AB18;
extern char D_004F5820[];
extern void WaitSema(int);
extern void SignalSema(int);
extern int SetResult(void);
extern int sceSifCheckStatRpc(void *);

// src: SYPHON src/lib/usbkb/usbkb_5.c sceUsbKbSync
int sceUsbKbSync(int mode, int *out) {
    if (D_0048AB18 == -1) return -1;
    switch (mode) {
    case 0:
        WaitSema(D_0048AB18);
        *out = SetResult();
        SignalSema(D_0048AB18);
        return 0;
    case 1:
        if (sceSifCheckStatRpc(D_004F5820) == 0) {
            *out = SetResult();
            return 0;
        }
        return 1;
    }
    return -11;
}

#include "syphon/types.h"

void iSignalSema(int);


// src: SYPHON src/lib/usbkb/usbkb_5.c rpccall_end
void rpccall_end(void) {
    iSignalSema(D_0048AB18);
}

typedef int (*Fn223410)(void);
typedef struct { char pad[0x90]; int mode; int f94; int f98; } G223410;
extern G223410 D_004F5780;
extern void SetResult_GetInfo();
extern void SetResult_Read();
extern void SetResult_GetLocation();
extern void SetResult_SetLEDStatus();
extern void SetResult_SetLEDMode();
extern void * const dat_0048AB00[6];

// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult
int SetResult(void) {
    int r = 0;
    int m = D_004F5780.mode;
    if (m >= 1 && m <= 5) r = ((Fn223410*)dat_0048AB00)[m]();
    D_004F5780.mode = 0;
    D_004F5780.f98 = 0;
    return r;
}

