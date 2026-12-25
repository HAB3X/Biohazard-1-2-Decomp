/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > netcnfif_glue.c */
/* NETWK.BIN: the small functions between libnetcnfif's own, built with the game's compiler.

   libnetcnfif (Sony's library that reads and writes the network settings files) asks the game for three
   memory card callbacks, my_open, my_read and my_close; my_close is here, the other two are in their own files.
   The rest stop the library's callback thread and wait for its requests to the IOP.
   Comes from Sony's PlayStation 2 SDK (libnetcnfif and its sample callbacks); written here from the game's code, not
   copied from Sony's source.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

int delete_mc2_socket(void);
int sceNetcnfifDeleteCallbackThread(void);
int sce_sync(int mode);

/* The "close a file" step the network settings driver uses for memory cards: drops the library's use of the card
   connection. Out: 0.
   No C code calls it by name: the card service runs it through its step record (sce_callback, callE).
   Name: from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 my_close(void) {
    delete_mc2_socket();
    return 0;
}

/* Stops the card service, the job that serves the network settings driver's memory card requests
   (sceNetcnfifCreateMc2Thread starts it). Out: 0.
   yn_netcnf_exit calls it when the game leaves the network settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 delete_netcnf_cb_worker(void) {
    sceNetcnfifDeleteCallbackThread();
    return 0;
}

/* Collects the network settings driver's answer to the last request. In: `mode`, 0 to wait for it, 1 to check. Out: 0
   when the answer is in, 1 when not yet, -1 when no request is out, -101 for any other mode (sce_sync).
   Called by sceNetcnfifLoadEntryAuto.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceNetcnfifSync(int mode) {
    return sce_sync(mode);
}

/* Says whether the network settings driver is still working on the last request. Out: 1 while it is, 0 when the answer
   is in, -1 when no request is out.
   Called by load_netcnf_modules, yn_netcnf_get_num, yn_netcnf_get_list, yn_netcnf_net_allload and others.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceNetcnfifCheck(void) {
    return sce_sync(1);
}
