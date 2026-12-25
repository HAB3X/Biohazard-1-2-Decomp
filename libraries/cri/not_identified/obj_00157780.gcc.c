// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc.c */
/* CRI's disc device (DVCI): its debug level; Sofdec: the memory start-up and the demultiplexer's error function.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int dvg_ci_dbg_out_lv;

int SFLIB_SetErr(void *sfd, int err);

/* Sets how much the game disc device prints for developers.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8 (the same bytes as this function, under the donor's name)
void dvCiSetOutputDebugLevel(int level) {
    dvg_ci_dbg_out_lv = level;
}

/* The create step of the part that takes a movie straight from memory (SFMEM). The movie decoder (Sofdec) gives each
   of its parts a table of 14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie handle
   is made. This part has no work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A10 (the same bytes as this function, under the donor's name)
int SFMEM_Create() {
    return 0;
}

/* Passes an error from the movie library's stream splitter on as an error of the movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18 (the same bytes as this function, under the donor's name)
void sfmps_ErrFn(void *sfd, int err) {
    SFLIB_SetErr(sfd, err);
}
