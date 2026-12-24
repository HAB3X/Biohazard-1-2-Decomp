// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_5_f2.c */
/* CRI DVCI disc files: the disc layer.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int dvci_layer;

/* Gives which disc layer files are looked up on.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390 (the same bytes as this function, under the donor's name)
int dvCiGetDvdLayer(void) {
    return dvci_layer;
}
