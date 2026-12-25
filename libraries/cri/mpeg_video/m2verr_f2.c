// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > m2verr_f2.c */
/* CRI M2V movie decoder: its error function and error record.
   Words used here: the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format; error
   numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/m2v.h"

/* Sets the function an MPEG-2 decoder calls when it meets an error, and a value handed to it. A record that is not a
   decoder in use is itself reported, as error 0xFF030203. The picture decoder reaches it through its hook table (filled
   by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2V_SetErrFunc (the same bytes as this function, under the donor's name)
void m2v_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj) {
    M2vErrInf *inf;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    inf = &hn->err;
    inf->func = func;
    inf->obj = obj;
}

/* Copies out an MPEG-2 decoder's error record (its last error number and error function). A record that is not a
   decoder in use is itself reported, as error 0xFF030204. The picture decoder reaches it through its hook table (filled
   by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2V_GetErrInf (the same bytes as this function, under the donor's name)
void m2v_GetErrInf(M2vObj *hn, M2vErrInf *inf) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *inf = hn->err;
}
