// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0358_f2.c */
/* CRI M2V movie decoder hooks: the version text.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern char *(*mpvhook_fn_GetVersionStr)(void);

/* Gives the movie picture decoder's version text, or 0 when no decoder is installed.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0358.c func_00BC0358 (the same bytes as this function, under the donor's name)
char *func_0014FF00(void) {
    if (mpvhook_fn_GetVersionStr) {
        return mpvhook_fn_GetVersionStr();
    }
    return 0;
}
