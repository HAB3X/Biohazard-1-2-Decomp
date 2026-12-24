// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ax_rna_f2.c */
/* CRI DVCI disc files: the size of a file.
   From fzero-gx-decomp (CC0): src/dol/adx/ax_rna.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

int dvci_getfilesize32(const char *fname);

/* Gives the size of a file on the disc as a 32-bit number, by asking the disc device.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/ax_rna.c AXRNA_EntryErrFunc (a one-call function with the same bytes, not this function's source)
int dvci_filesize_lower(const char *fname) {
    return dvci_getfilesize32(fname);
}
