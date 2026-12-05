// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

// src: DW4 src/cri/cvfs.c toUpperStr
void toUpperStr(char *str)  {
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

// src: DW4 src/cri/cvfs.c getDevName
void getDevName(char *devname, char *fname, const char *path)
{
    int i;
    int j;

    if (path == 0) {
        return;
    }
    for (i = 0; i < CVFS_PATH_SIZE - 7 && path[i] != ':' && path[i] != 0; i++) {
        devname[i] = path[i];
    }
    if (path[i] == 0) {
        devname[i] = 0;
        memcpy(fname, devname, strlen(devname) + 1);
        devname[0] = 0;
        return;
    }
    devname[i] = 0;
    i++;
    if (i == 2) {
        devname[0] = 0;
        i = 0;
    }
    for (j = i; j < CVFS_PATH_SIZE - 7 && path[j] != 0; j++) {
        fname[j - i] = path[j];
    }
    fname[j - i] = 0;
    toUpperStr(devname);
}
