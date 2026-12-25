// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_toUpperStr.c */
/* CRI file system (CVFS): splitting a path into device and file name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Turns the small letters a to z of a text into capitals, in place.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c toUpperStr
void toUpperStr(char *str) {
    unsigned int len;
    unsigned int i;
    int c;

    len = strlen(str);
    for (i = 0; i < len + 1; i++) {
        c = ((unsigned char *)str)[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = c - ('a' - 'A');
        }
    }
}

/* Splits a path of the form "device:file" into its two parts, the device name in capitals. A path with no colon is all
   file name. A single letter before the colon (a PC drive letter) is not treated as a device: the whole path stays as
   the file name. A device name longer than the space for it is cut short. In: `devname`, `fname`, where to put the
   parts; `path`, the path. Every file-layer function that takes a path calls it first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c getDevName
void getDevName(char *devname, char *fname, const char *path) {
    int i;
    int j;

    if (path == 0) {
        return;
    }
    /* Copy characters up to the colon or the end. */
    for (i = 0; i < CVFS_PATH_SIZE - 7 && path[i] != ':' && path[i] != 0; i++) {
        devname[i] = path[i];
    }
    /* No colon: it was all file name. */
    if (path[i] == 0) {
        devname[i] = 0;
        memcpy(fname, devname, strlen(devname) + 1);
        devname[0] = 0;
        return;
    }
    devname[i] = 0;
    i++;
    /* A one-letter "device" is a drive letter: keep it in the file name. */
    if (i == 2) {
        devname[0] = 0;
        i = 0;
    }
    /* Copy the rest as the file name. */
    for (j = i; j < CVFS_PATH_SIZE - 7 && path[j] != 0; j++) {
        fname[j - i] = path[j];
    }
    fname[j - i] = 0;
    toUpperStr(devname);
}
