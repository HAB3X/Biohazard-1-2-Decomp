// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdlib.c. */
#define fn_12_38DBC func_0013C758
#define lbl_12_bss_1BAAC htci_root_dir
#include "fzero/sofdec/mwply.h"

typedef struct SfdTransportInterface SfdTransportInterface;

extern MwsLibraryWork lbl_12_bss_1BAAC;

/* MWSFLIB_GetLibWorkPtr */
// src: FZERO src/rel/movie_module/mwsfdlib.c fn_12_38DBC
MwsLibraryWork *fn_12_38DBC(void) {
    return &lbl_12_bss_1BAAC;
}
