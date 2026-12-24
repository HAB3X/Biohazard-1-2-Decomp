// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > cri > sofdec > copy in nethttp > mwsfd.c */
/* NETHTTP.BIN: two setters of the DSA hooks RCOM keeps in its global data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "nethttp/sslc/common_global.h"

// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr
void DSA_set_default_method_p_dup_cb(int (*cb)()) {
    get_common_global()->dsa_params_dup = cb;
}

// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg
void DSA_set_default_method_verify_cb(int (*cb)()) {
    get_common_global()->dsa_verify = cb;
}
