// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxhst.c */
/* CRI ADX on the PS2: calls passed on to the host PC file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXPS2_LoadFcacheHost ADXPS2_LoadFileListHst
#include "cri/adx_ps2.h"
#include "cri/adxerrs.h"
#include "cri/htci.h"

/* Passes an error from the file layer on to the sound library's error path.
   The setup for files on the developer's computer (adx_suht.c) hands it to the file layer, which calls it with each
   error it finds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxhst.c adxps2_err_host
void adxps2_err_host(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

/* Loads a list of files on the developer's computer ahead of time, so they open at once. In: `prm`, the list file's
   name and memory for the table; giving no settings drops the table. Out: the bytes of the table used.
   The game loads its lists of files on the developer's computer with it (load_numbered_file_list) and drops them with
   it (unload_host_file_list).
   Name: from Digimon World 4's decomp (CRI's own name); the symbol lists call it ADXPS2_LoadFileListHst, the name the
   game's code uses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxhst.c ADXPS2_LoadFcacheHost
int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm) {
    int size;

    if (prm != 0) {
        size = htCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        size = htCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* Says whether the table of known files on the developer's computer has a file.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxhst_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}

/* Sets how files on the developer's computer are opened, and their starting folder; with nothing given, the
   defaults.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxhst.c ADXPS2_SetRdModeHost
void ADXPS2_SetRdModeHost(AdxHstFsPrm *prm) {
    if (prm != 0) {
        htCiSetOpenMode(prm->openmode);
        htCiSetRootDir(prm->rootdir);
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
