// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > rofs_state_8a80_1_f2.c */
/* CRI ADX stream decoder: calling a function that can be set from outside.
   From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission):
   src/sce/rofs_state_8a80.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern unsigned int D_001FED4C[];
extern unsigned int D_001FED50[];

/* Calls a registered function with its stored value and one more. Part of the ADX sound library's key handling. Out:
   0.
   Games: File 2 only.
   Versions: Japanese. */
// src: P4 src/sce/rofs_state_8a80.c func_004f8aa0
unsigned int func_0012D748(unsigned int value) {
    void (*callback)(unsigned int, unsigned int) = (void (*)(unsigned int, unsigned int))D_001FED4C[0];
    if (callback != 0) {
        callback(D_001FED50[0], value);
    }
    return 0;
}
