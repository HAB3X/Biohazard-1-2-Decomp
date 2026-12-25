// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdlib_1_f2.c */
/* CRI HTCI host files: the device name.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern char htci_prefix[];

/* Gives the device name used in front of file names on the developer's computer (HTCI: reading files from that
   computer while the game was being made). No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdlib.c fn_12_38DBC (the same bytes as this function, under the donor's name)
char *func_0013C7D0(void) {
    return htci_prefix;
}
