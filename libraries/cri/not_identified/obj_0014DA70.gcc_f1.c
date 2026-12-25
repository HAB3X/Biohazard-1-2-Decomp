// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0014DA70.gcc_f1.c */
/* CRI ADX streams: registering an error function.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014DA70.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* Would register a function for the ADX stream reader (the part that reads sound files in from the disc) to call when
   it meets an error. This version of CRI's library keeps no such function, so it is empty: a function handed to it is
   never called. Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014DA70.gcc.c func_0014E168 (the same bytes as this function, under the donor's name)
void ADXSTM_EntryErrFunc() {
}
