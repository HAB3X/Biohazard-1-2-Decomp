// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > obj_0015A2E0.gcc.c */
/* CRI's host device (HTCI): its debug level.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int htg_ci_dbg_out_lv;

/* Sets how much the "host" file device (reading from a developer's computer) prints on the debug console, a developer's
   screen: 0 everything, 2 nothing, other values errors only. The game's debug-level setting
   (set_htci_and_dvci_debug_level) calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368 (the same bytes as this function, under the donor's name)
void htCiSetOutputDebugLevel(int level) {
    htg_ci_dbg_out_lv = level;
}

/* Gives how much the "host" file device prints on the debug console: 0 everything, 2 nothing, other values errors only.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c htCiGetOutputDebugLevel
int htCiGetOutputDebugLevel(void) {
    return htg_ci_dbg_out_lv;
}
