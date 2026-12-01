#include "sce.h"

/* The game's main(), called by crt0 (_start) after kernel setup.
   On PC, pc/src/main.c calls it once guest memory and the disc are ready. */

extern char cng_netAQ[];   /* boot path: argv[0] */
extern u16 D_0023BBA4;
extern s32 *CurDevice;
extern s8 D_0023BC38;

void func_001A85C0(void);   /* system init: graphics, IOP modules, ... */
void func_001B9070(void);   /* per-frame work */
s32 CpInetTcpConnected(void);
void CpInetInterfaceProblem(s32 a, s32 b);

// src: MH1-SYM 0x0022FDD0
s32 main(s32 argc, char **argv) {
    if (argc > 0) {
        strcpy(cng_netAQ, argv[0]);
    }
    func_001A85C0();
    while (1) {
        func_001B9070();
        if ((CpInetTcpConnected() != 0) ^ 1) {
            continue;
        }
        if (D_0023BBA4 & 0x1F) {
            continue;
        }
        CpInetInterfaceProblem(*CurDevice, D_0023BC38 == 1);
    }
}
