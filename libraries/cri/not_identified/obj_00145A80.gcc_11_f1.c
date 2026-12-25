// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_11_f1.c */
/* Memory card library (libmc2): the card's layout.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int _sceMcCoreGetCardSpec(int dev, void *spec);

/* Reads a memory card's layout (its page and block sizes) through the card library's core. In: `dev`, the card's
   connection; `spec`, where to put the layout. Out: the core's answer.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_001865E0
int func_001865E0(int dev, void *spec) {
    return _sceMcCoreGetCardSpec(dev, spec);
}
