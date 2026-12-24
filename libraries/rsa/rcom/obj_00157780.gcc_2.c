// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00157780.gcc_2.c */
/* NETHTTP.BIN: RCOM's R_time_set_cmp_func.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

extern int (*D_007186BC)();

// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void R_time_set_cmp_func(int (*cb)()) {
    D_007186BC = cb;
}
