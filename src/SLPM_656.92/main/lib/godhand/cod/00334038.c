// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00334038.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_003D9FE0 htg_ci_obj

extern signed char D_003D9FE0[];


// src: GODHAND src/cod/00334038.c htci_is_exec_hn
int htci_is_exec_hn(void) {
    signed char *p = D_003D9FE0;
    int i;
    for (i = 0; i < 13; i++) {
        if (p[0] == 1 && p[2] == 2) return 1;
        p += 0x30;
    }
    return 0;
}
