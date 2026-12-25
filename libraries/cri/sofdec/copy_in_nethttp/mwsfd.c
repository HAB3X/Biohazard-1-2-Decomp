// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > cri > sofdec > copy in nethttp > mwsfd.c */
/* NETHTTP.BIN: two setters of the DSA hooks RCOM keeps in its global data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/common_global.h"

/* Stores the function the security library uses to copy a set of signature settings. (DSA is a way of signing data
   so the other side of an online connection can check who sent it; its "parameters" are the numbers it works with.)
   This belongs to RSA's security library (RSA is the company that made it), not the movie library; it is filed here
   because Digimon World 4's decomp has the same bytes in its movie file. SSL_enable_DSA calls it when the online
   game's secure connection is set up.
   Name: from Monster Hunter's symbol table (the security library's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr (the same bytes as this function, under the donor's name)
void DSA_set_default_method_p_dup_cb(int (*cb)()) {
    get_common_global()->dsa_params_dup = cb;
}

/* Stores the function the security library uses to check a DSA signature (see the function above). It belongs to
   RSA's security library, not the movie library. SSL_enable_DSA calls it when the online game's secure connection is
   set up.
   Name: from Monster Hunter's symbol table (the security library's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg (the same bytes as this function, under the donor's name)
void DSA_set_default_method_verify_cb(int (*cb)()) {
    get_common_global()->dsa_verify = cb;
}
