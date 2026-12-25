// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ax_rna_f2.c */
/* CRI DVCI disc files: the size of a file.
   From fzero-gx-decomp (CC0): src/dol/adx/ax_rna.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

int dvci_getfilesize32(const char *fname);

/* Gives the size in bytes of a file on the disc, the lower half of the size: a size is stored in two parts, and this is
   the part that counts up to 4 gigabytes, enough for any file on the disc. It asks the disc device
   (dvci_getfilesize32). The disc device's dvCiOptFn1 and dvCiGetDvdLayer call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/ax_rna.c AXRNA_EntryErrFunc (a one-call function with the same bytes, not this function's source)
int dvci_filesize_lower(const char *fname) {
    return dvci_getfilesize32(fname);
}
