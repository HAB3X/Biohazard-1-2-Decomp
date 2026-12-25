// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc_scan.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libdbc/ee_kernel_types.h"
#include "sdk/libdbc/sif_rpc_types.h"
#include "sdk/libdbc/libdbc_rpc.h"

extern int dbc_started;

extern SifRpcClientData cd_base;

extern SifRpcClientData cd_send_data2;

extern SifRpcClientData cd_send_data3;

extern DbcLinkState sif_dma_buf;

extern DbcLinkState link_state_table;

extern int sema_id;

extern void sceSifInitRpc(int);

extern int sceSifBindRpc(SifRpcClientData *, unsigned int, int);

extern int scePrintf(const char *, ...);

int sceDbcGetModVersion(void);

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);

int sceDbcGetModVersion(void);

const char D_002234F8[] = "libdbc: bind failed\n";

const char D_00223510[] = "libdbc: Module version mismatch ";

const char D_00223538[] = "[libdbc.a = %d.%d, dbcman.irx = %d.%d]\n";

const char D_00223560[] = "libdbc: SifDmaAddr %08x\n";

/* Starts libdbc, the layer under the controller, rumble and memory card libraries. The game's controller code calls it
   once at start-up (PADDeviceInit).
   Out: 1 when started (or already started), 0 on failure.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games; File 2 also has its own copy in libdbc_2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInit
int sceDbcInit(void)  {
    SemaParam sp;
    int i;
    int ver;

    /* Step 1. Already started: nothing to do. */
    if (dbc_started == 1) return 1;
    sema_id = 0;
    /* Step 2. Connect to the driver's three services. The driver is dbcman.irx, a program on the console's second
       processor (the smaller chip that runs the controller ports). A refused connection gives up at once; a service
       not up yet is asked again after a short pause (counting down from 65,536). */
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&cd_base, DBC_SERVER, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (cd_base.server) break;
        i = 0x10000;
        while (i--) {}
    }
    for (;;) {
        if (sceSifBindRpc(&cd_send_data2, DBC_SERVER_SEND2, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (cd_send_data2.server) break;
        i = 0x10000;
        while (i--) {}
    }
    for (;;) {
        if (sceSifBindRpc(&cd_send_data3, DBC_SERVER_SEND3, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (cd_send_data3.server) break;
        i = 0x10000;
        while (i--) {}
    }
    /* Step 3. The driver must be version 3. If not, print the two versions for developers and give up. */
    ver = sceDbcGetModVersion();
    if ((ver >> 8) != 3) {
        scePrintf(D_00223510 /* "libdbc: Module version mismatch " */);
        scePrintf(D_00223538 /* "[libdbc.a = %d.%d, dbcman.irx = %d.%d]\n" */, 3, 0, ver >> 8, ver & 0xFF);
        return 0;
    }
    /* Step 4. Make the lock that keeps sends one at a time (a semaphore: free at the start, counting up to 127). */
    sp.initCount = 1;
    sp.maxCount = 0x7F;
    sema_id = CreateSema(&sp);
    if (sema_id < 0) return 0;
    /* Step 5. Clear the "what is plugged in" state and tell the driver where it is kept. */
    for (i = 15; i >= 0; i--) link_state_table.linked[i] = 0;
    DPRINT(D_00223560 /* "libdbc: SifDmaAddr %08x\n" */, &sif_dma_buf);
    sceDbcSetWorkAddr((int)&sif_dma_buf);
    dbc_started = 1;
    return 1;
}

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);
