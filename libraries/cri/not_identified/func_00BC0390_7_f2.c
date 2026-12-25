// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_7_f2.c */
/* CRI HTCI host files: the debug level.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int htg_ci_dbg_out_lv;

/* Gives the developer's-computer file device's message setting (htg_ci_dbg_out_lv): a number that says how much it
   prints on the debug console, a developer's screen no player sees. Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390 (the same bytes as this function, under the donor's name)
int func_0013C800(void) {
    return htg_ci_dbg_out_lv;
}
