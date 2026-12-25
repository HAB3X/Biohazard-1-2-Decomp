// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002D9E30.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9E30.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"

extern s32 sceNetcnfifInit(void);
extern void sce_delete_callback_thread(s32);
extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
#include "sdk/libnetcnfif.h"
extern char netcnfif_driver[]; /* the driver's connection record, filled in by sceNetcnfifSetup */
extern char buf[];        /* the request area (NetcnfifRequest) */


/* Stops the card service that sceNetcnfifCreateCallbackThread started: removes the job that read memory cards for
   the driver, then tells the driver the service is gone. In: `arg0`, the job's number. Out: 0, or the driver's error.
   Called by delete_netcnf_cb_worker.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifDeleteCallbackThread.c sceNetcnfifDeleteCallbackThread
s32 sceNetcnfifDeleteCallbackThread(s32 arg0) {
    s32 temp_v0;

    sce_delete_callback_thread(arg0);
    sceNetcnfifInit();
    /* Send the request and wait for it (mode 0); 0x1000 (4,096) bytes go each way, from and into the request area. */
    temp_v0 = sceSifCallRpc(((void *)netcnfif_driver), NETCNFIF_REQ_STOP_CARD_SERVICE, 0U, ((void *)buf), 0x1000, ((void *)buf), 0x1000, NULL, NULL);
    if (temp_v0 < 0)
        return temp_v0;
    return 0;
}
