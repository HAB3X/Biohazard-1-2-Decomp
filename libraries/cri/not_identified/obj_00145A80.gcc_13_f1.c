// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_13_f1.c */
/* Memory card library (libmc2): a new card.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int _sceMcCoreCheckNewCard(int dev);

/* Asks the card library's core whether a new memory card has been put in. In: `dev`, the card's connection. Out: the
   core's answer.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
int delegate_libmc2_card_device_status_query(int dev) {
    return _sceMcCoreCheckNewCard(dev);
}
