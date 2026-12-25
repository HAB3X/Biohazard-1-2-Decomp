// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00192CD0.gcc.c */
/* CRI SFX: the stream information of a tag.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00192CD0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would read a value out of a movie's tag information (named data a movie can carry, such as "COMPO"); this version
   reads nothing and always answers 17. The picture converter asks it for "COMPO" (what that tag holds is not known yet)
   the first time it converts a picture of a movie (SFX_CnvFrmARGB8888Mb and its partners), and keeps the 17.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00192CD0.gcc.c func_00192D48 (the same bytes as this function, under the donor's name)
int SFXINF_GetStmInf() {
    return 17;
}
