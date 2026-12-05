// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: two of RCOM's time functions that call an installed hook, 0 without one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhook.c. */

extern int (*mpvhook_fn_IsDecodable)(char *buf, int size); /* R_time_import's hook, under CRI's name */
extern int (*time_func)(void);

/* likely: R_time_import (high; open-bn's r_time.c matches it exactly, and it lies between R_time_set_cmp_func and
   R_time_get_import_func as in that file). The symbol list calls it by the CRI function with the same bytes. */
// src: DW4 src/cri/mpvhook.c mpvhook_IsDecodable
int mpvhook_IsDecodable(char *buf, int size) {
    if (mpvhook_fn_IsDecodable != 0) {
        return mpvhook_fn_IsDecodable(buf, size);
    }
    return 0;
}

// src: DW4 src/cri/mpvhook.c mpvhook_Create
int R_time(void) {
    if (time_func != 0) {
        return time_func();
    }
    return 0;
}
