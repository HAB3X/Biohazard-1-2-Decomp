// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > htci_0_htci_conv_fname.c */
/* CRI host file system (HTCI): turning a file name into the path to open.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/htci.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"

char htci_root_dir[264] = {0};
char htci_prefix[40] = {0};
int htci_is_inc_colon(const char *path);
extern char D_0021EDC8[];

/* Says whether a name starts with "host", the name of the developer's computer's disk. Out: 1 when it does.
   Games: Both games.
   Versions: Japanese. */
// src: DECOMPME NDaCW.c htci_is_bgn_host
int htci_is_bgn_host(const char *str) {
    char copy[6];

    memset(copy, 0, 6);
    memcpy(copy, str, 4);
    copy[5] = '\0';
    return strcmp(copy, D_0021EDC8 /* "host" */) == 0;
}

/* Makes the full path to open for a file name on the developer's computer: the device name ("host:") in front unless
   the name already has one; then, for a "host" path only, the starting folder; then the name, with slashes in place of
   backslashes. In: `name`, the file name; `out`, where to write the path. htCiOpen, htCiIsExistFile and the
   list-loading functions call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_conv_fname
void htci_conv_fname(const char *name, char *out) {
    char c;
    int len;
    int i;
    /* The device name, unless the name has its own. */
    out[0] = 0;
    if (htci_is_inc_colon(name) == 0) {
        strcpy(out, htci_prefix);
    }
    /* On "host", the starting folder, and a slash after it unless the folder or the name already has one there. */
    if (htci_is_bgn_host(out) == 1) {
        strcat(out, htci_root_dir);
        c = htci_root_dir[strlen(htci_root_dir) - 1];
        if (c != '\\' && c != '/' && c != 0 && name[0] != '\\' && name[0] != '/') {
            strcat(out, "/");
        }
    }
    /* The name, then every backslash made a slash. */
    strcat(out, name);
    len = strlen(out);
    for (i = 0; i < len; i++) {
        if (out[i] == '\\') {
            out[i] = '/';
        }
    }
}
