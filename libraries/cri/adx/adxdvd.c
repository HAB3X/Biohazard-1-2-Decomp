// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxdvd.c */
/* CRI ADX on the PS2: setting up the DVD file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXPS2_IsExistFileDvd ADXPS2_IsExistFcacheDvd
#define ADXPS2_LoadFcacheDvd ADXPS2_LoadFileListDvd
#include "cri/adx_ps2.h"
#include "cri/adxerrs.h"
#include "cri/dvci.h"

extern int adxt_vsync_svr_flag;

/* CRI's version strings; reading them as volatile keeps them in the program. */
extern volatile char adxps2_rt_ver0[12];
extern volatile char adxps2_rt_ver1;
extern volatile char adxps2_rt_ver2;
extern volatile char adxps2_rt_ver3;
extern volatile char adxps2_rt_ver4;
extern volatile char adxps2_rt_ver5[29];
extern char D_0021CAC0[]; /* "CDV" */

/* Passes an error from the file layer on to the sound library's error path.
   ADXPS2_SetupDvdFs hands it to the file layer, which calls it with each error it finds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c adxps2_err_dvd
void adxps2_err_dvd(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

/* Sets the sound library up to read its files from the game disc: adds the disc device to the file layer, makes it
   the usual device, and applies the caller's read settings and starting folder (or the defaults). The game calls it
   at start-up (set_up_file_systems), and again when the files' source changes between the disc and the hard disk
   (reset_host_file_system).
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sudv.c ADXPS2_SetupDvdFs
void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm) {
    /* Step 1. Read CRI's six version texts once; reading them keeps them in the program. Nothing uses what is
       read. */
    adxps2_rt_ver0;
    adxps2_rt_ver1;
    adxps2_rt_ver2;
    adxps2_rt_ver3;
    adxps2_rt_ver4;
    adxps2_rt_ver5;

    /* Step 2. Send the file layer's errors to the library's error path; add the disc device under the name "CDV"
       (D_0021CAC0 is the place in the program's data where that text sits) and make it the usual device. */
    cvFsEntryErrFunc(adxps2_err_dvd, 0);
    cvFsAddDev(D_0021CAC0, dvCiGetInterface, 0);
    cvFsSetDefDev(D_0021CAC0);

    /* Step 3. Apply the caller's read settings and starting folder, or the defaults when none are given. */
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
    } else {
        dvCiSetRdMode(0, 0, 0, 0);
        dvCiSetRootDir(0);
    }
}

/* Loads the list of disc files ahead of time, so sounds open without a search of the disc. In: `prm`, the list
   file's name and the memory for the table; giving no settings drops the table. Out: the bytes of the table used.
   The game loads its lists of disc files with it (load_numbered_file_list) and drops them with it
   (unload_dvd_file_list).
   Name: from Digimon World 4's decomp (CRI's own name); the symbol lists call it ADXPS2_LoadFileListDvd, the name the
   game's code uses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_LoadFcacheDvd
int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm) {
    int size = 0;

    if (prm != 0) {
        size = dvCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* Builds the table of disc files from a list already in memory. In: `prm`, the memory for the table; `list`,
   `listlen`, the list. Out: the bytes of the table used.
   No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetFcacheDvd
int ADXPS2_SetFcacheDvd(AdxFcachePrm *prm, char *list, int listlen) {
    int size = 0;

    if (prm != 0) {
        size = dvCiSetFcache(list, listlen, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* Sets how the disc is read and the starting folder; with nothing given, the defaults.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetRdModeDvd
void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm) {
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}

/* Says whether a file is in the loaded table of disc files.
   No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name); the symbol lists call it ADXPS2_IsExistFcacheDvd (Monster
   Hunter's symbol table).
   How the games differ: File 2 also has its own copy in adxdvd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}

/* Chooses the layer of a two-layer disc that files are looked up on.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxdvd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}

/* Gives the layer of a two-layer disc that files are looked up on.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxdvd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

/* Moves the disc drive's head to a block ahead of time.
   No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   How the games differ: File 2 also has its own copy in adxdvd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}

/* Sets the switch ADXT_Init reads when the sound library starts. On (1), with the library's background jobs set up,
   the playing work, the file work and the main work run as three separate rounds; off, one round does all three.
   The source tag below names a different function: the donor's function whose code is the same as this one's.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXT_SetSrdRmodeSw (the same bytes as this function, under the donor's name)
void ADXT_ConfigVsyncSvr(int sw) {
    adxt_vsync_svr_flag = sw;
}
