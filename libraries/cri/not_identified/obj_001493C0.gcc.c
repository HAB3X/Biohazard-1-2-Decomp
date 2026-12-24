// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493C0.gcc.c */
/* CRI ADXRNA (the ADX renderer): the transfer switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493C0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001493F8 ADXRNA_SetTransSw
#define func_0015DCA8 PS2RNA_SetTransSw

void func_0015DCA8(void *rna, int sw);

/* Switches the sending of sound values to the second processor on or off, by passing straight on to func_0015DCA8.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493C0.gcc.c func_001493F8
void func_001493F8(void *rna, int sw) {
    func_0015DCA8(rna, sw);
}
