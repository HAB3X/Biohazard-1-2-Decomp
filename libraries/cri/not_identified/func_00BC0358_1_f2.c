// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0358_1_f2.c */
/* CRI M2V movie decoder hooks: making a handle.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct M2vObj M2vObj;

extern M2vObj *(*m2vapi_Create)(void);

/* Makes a movie picture decoder through the decoder's registered "create" function. Out: the decoder, or 0 when no
   decoder is installed.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BC0358.c func_00BC0358 (the same bytes as this function, under the donor's name)
M2vObj *func_0014FF80(void) {
    if (m2vapi_Create) {
        return m2vapi_Create();
    }
    return 0;
}
