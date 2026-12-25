// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_addDevName.c */
/* CRI file system (CVFS): putting the device name in front of a file name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/stdio_2.h"
#include "cri/string_2.h"

extern char percent_s_colon_percent_s[];

/* Puts a device name in front of a file name ("device:file") when that device wants its name there. With no device
   given, the usual device is used. In: `devname`; `fname`, the file name, rewritten in place. cvFsLoadDirInfo and
   variousProc call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c addDevName
void addDevName(char *devname, char *fname) {
    if (devname == 0) {
        devname = cvFsGetDefDev();
    }
    if (isNeedDevName(devname) == 1) {
        strcpy(cvfs_path_work, fname);
        sprintf(fname, percent_s_colon_percent_s, devname, cvfs_path_work);
    }
}
