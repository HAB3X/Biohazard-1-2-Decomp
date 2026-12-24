// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc.c */
/* CRI PS2RNA and SFX: reading back a rate, an offset and a volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the sampling rate (sound values a second) set on a sound-output record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_sampling_frequency
int get_PS2RNA_sampling_frequency(char *rna) {
    return *(int *)(rna + 40);
}

/* Gives the number at byte 44 of a record. In the copy for the picture-conversion worker it is an offset used in its
   output.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c func_0013ED88 (the same bytes as this function, under the donor's name)
int SFX_GetOutZoffset(char *sfx) {
    return *(int *)(sfx + 44);
}

/* Gives the volume set on a sound-output record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_volume
int get_PS2RNA_volume(char *rna) {
    return *(int *)(rna + 48);
}
