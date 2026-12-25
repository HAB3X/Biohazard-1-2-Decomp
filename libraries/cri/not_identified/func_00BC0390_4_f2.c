// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_4_f2.c */
/* CRI DVCI disc files: the debug level.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int dvg_ci_dbg_out_lv;

/* Gives the game disc device's message setting (dvg_ci_dbg_out_lv): a number that says how much it prints on the debug
   console, a developer's screen no player sees. The disc device leaves out its "file not found" messages when the
   number is 2 and prints them otherwise. Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390 (the same bytes as this function, under the donor's name)
int func_00139D08(void) {
    return dvg_ci_dbg_out_lv;
}
