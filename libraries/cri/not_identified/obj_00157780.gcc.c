// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc.c */
/* CRI's disc device (DVCI): its debug level; Sofdec: the memory start-up and the demultiplexer's error function.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int dvg_ci_dbg_out_lv;

int SFLIB_SetErr(void *sfd, int err);

/* Sets the game disc device's message setting: a number that says how much it prints on the debug console, a
   developer's screen no player sees (at 2 it leaves out its "file not found" messages). Runs when CRI's movie-file
   reader sets the message setting of both file devices (set_htci_and_dvci_debug_level).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8 (the same bytes as this function, under the donor's name)
void dvCiSetOutputDebugLevel(int level) {
    dvg_ci_dbg_out_lv = level;
}

/* The create step of SFMEM, the part of the movie decoder (Sofdec) that takes a movie straight from memory. The movie
   decoder gives each of its parts a table of 14 steps (cri_sdk_tables_f1.c for File 1, cri_sdk_tables_f2.c for File 2)
   and runs the matching step of every part when the game makes its movie player. This part has no work to do then, so
   its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A10 (the same bytes as this function, under the donor's name)
int SFMEM_Create() {
    return 0;
}

/* Passes an error from the movie library's stream splitter (MPS) on as an error of the movie player. The movie decoder
   hands it to the splitter as its error function when the game makes its movie player (SFMPS_Create, through
   MPS_SetErrFn); the splitter calls it when one of its jobs fails while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18 (the same bytes as this function, under the donor's name)
void sfmps_ErrFn(void *sfd, int err) {
    SFLIB_SetErr(sfd, err);
}
