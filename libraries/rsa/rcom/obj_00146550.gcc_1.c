// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00146550.gcc_1.c */
/* NETHTTP.BIN: sets the callback RSA signs an ASN.1 octet string with.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00146550.gcc.c.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

extern int (*D_00718724)();

// src: DMC3 src/lib/cri/adx/obj_00146550.gcc.c func_001467C0
void RSA_set_ASN1_OCTET_sign_cb(int (*cb)()) {
    D_00718724 = cb;
}
