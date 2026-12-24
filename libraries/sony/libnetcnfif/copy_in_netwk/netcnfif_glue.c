/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > netcnfif_glue.c */
/* NETWK.BIN: the small functions between libnetcnfif's own, built with the game's compiler.

   libnetcnfif (Sony's library that reads and writes the network settings files) asks the game for three
   memory card callbacks, my_open, my_read and my_close; my_close is here, the other two are in their own files.
   The rest stop the library's callback thread and wait for its requests to the IOP.
   Comes from Sony's PlayStation 2 SDK (libnetcnfif and its sample callbacks); written here from the game's code, not
   copied from Sony's source.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
#include "common.h"

int delete_mc2_socket(void);
int sceNetcnfifDeleteCallbackThread(void);
int sce_sync(int mode);

/* Closes the memory card file libnetcnfif was reading: frees its socket.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
s32 my_close(void) {
    delete_mc2_socket();
    return 0;
}

/* Stops the thread that runs libnetcnfif's memory card callbacks.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
s32 delete_netcnf_cb_worker(void) {
    sceNetcnfifDeleteCallbackThread();
    return 0;
}

/* Waits for libnetcnfif's last request to end (mode 0), or checks it (mode 1: 1 while it runs, 0 once done).
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceNetcnfifSync(int mode) {
    return sce_sync(mode);
}

/* 1 while libnetcnfif's last request runs, 0 once it has ended.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceNetcnfifCheck(void) {
    return sce_sync(1);
}
