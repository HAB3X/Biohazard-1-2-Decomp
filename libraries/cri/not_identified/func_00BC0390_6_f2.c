// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_6_f2.c */
/* CRI HTCI host files: the open mode.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int htci_open_mode;

/* Gives the mode files on the developer's computer are opened in (htci_open_mode): 0x8001 at the start; SCE_RDONLY (1)
   is the "wait" mode, in which each read is run to its end at once (see htci.c). Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390 (the same bytes as this function, under the donor's name)
int func_0013C7E0(void) {
    return htci_open_mode;
}
