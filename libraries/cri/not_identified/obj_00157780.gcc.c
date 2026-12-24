// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc.c */
/* CRI's disc device (DVCI): its debug level; Sofdec: the memory start-up and the demultiplexer's error function.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_0052BCB8 dvg_ci_dbg_out_lv
#define func_001578F8 dvCiSetOutputDebugLevel
#define func_00157948 SFLIB_SetErr
#define func_00157A10 SFMEM_Create
#define func_00157A18 sfmps_ErrFn

extern int D_0052BCB8;

int func_00157948(void *sfd, int err);

/* Sets how much the game disc device prints for developers.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void func_001578F8(int level) {
    D_0052BCB8 = level;
}

/* Does nothing. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A10
int func_00157A10() {
    return 0;
}

/* Passes an error from the movie library's stream splitter on as an error of the movie player.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void func_00157A18(void *sfd, int err) {
    func_00157948(sfd, err);
}
