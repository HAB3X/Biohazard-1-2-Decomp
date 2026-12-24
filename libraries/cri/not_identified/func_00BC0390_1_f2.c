// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_1_f2.c */
/* CRI SRD sector reads: the disc reader's error code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int D_002021BC;

/* Gives the disc reader's last error code (the error member of CRI's SRD record, srd_obj, at D_002021BC; SRD is the
   part that reads sectors, 2,048-byte blocks, from the disc). 0 is no error. DW4's copy of CRI's srd.c has the same
   function at the same place.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390 (the same bytes as this function, under the donor's name)
int func_00137B40(void) {
    return D_002021BC;
}
