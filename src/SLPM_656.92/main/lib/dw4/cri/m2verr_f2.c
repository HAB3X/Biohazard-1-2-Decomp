// cc: ee-gcc2.96 -O2 -G0
/* CRI MPEG decoder error handling. */
#include "dw4/cri/m2v.h"

void M2VERR_InitErrInf(M2vErrInf *inf);
int m2verr_SetCodeSub(M2vErrInf *inf, int code);

void M2VERR_InitErrInf(M2vErrInf *inf);

// src: DW4 src/cri/m2verr.c M2V_SetErrFunc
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

// src: DW4 src/cri/m2verr.c M2V_GetErrInf
void m2v_GetErrInf(M2vObj *hn, M2vErrInf *inf) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *inf = hn->err;
}

int m2verr_SetCodeSub(M2vErrInf *inf, int code);
