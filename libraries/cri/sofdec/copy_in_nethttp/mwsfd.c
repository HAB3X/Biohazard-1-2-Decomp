// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > cri > sofdec > copy in nethttp > mwsfd.c */
/* NETHTTP.BIN: two setters of the DSA hooks RCOM keeps in its global data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/common_global.h"

/* Registers the function the security library uses to copy signature settings (DSA parameters). This belongs to the
   RSA security library, not the movie library; it is filed here by mistake.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr (the same bytes as this function, under the donor's name)
void DSA_set_default_method_p_dup_cb(int (*cb)()) {
    get_common_global()->dsa_params_dup = cb;
}

/* Registers the function the security library uses to check a digital signature (DSA). This belongs to the RSA
   security library, not the movie library; it is filed here by mistake.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg (the same bytes as this function, under the donor's name)
void DSA_set_default_method_verify_cb(int (*cb)()) {
    get_common_global()->dsa_verify = cb;
}
