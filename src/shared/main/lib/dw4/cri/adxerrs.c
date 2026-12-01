// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxerrs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adxerrs.h"

extern AdxErrFunc adxerr_func;
extern void *adxerr_obj;
extern char adxerr_msg[256];
extern char adxerr_digits[32];


// src: DW4 src/cri/adxerrs.c ADXERR_Init
void ADXERR_Init(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}


// src: DW4 src/cri/adxerrs.c ADXERR_Finish
void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}


// src: DW4 src/cri/adxerrs.c ADXERR_EntryErrFunc
void ADXERR_EntryErrFunc(AdxErrFunc func, void *obj) {
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}


// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc1
void ADXERR_CallErrFunc1(const char *msg) {
    strncpy(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}


// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc2
void ADXERR_CallErrFunc2(const char *code, const char *msg) {
    strncpy(adxerr_msg, code, 0xFF);
    strncat(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}


// src: DW4 src/cri/adxerrs.c ADXERR_ItoA
void ADXERR_ItoA(int value, char *dst, int size) {
    int i;
    int len;

    for (i = 0; i < 32; i++) {
        dst[i] = value % 10;
        value /= 10;
        if (value == 0) {
            dst[i] = 0;
            break;
        }
    }
    len = strlen(adxerr_digits);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        dst[i] = adxerr_digits[len - 1 - i];
    }
    dst[i] = 0;
}


extern char D_0021B8A8[];
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA2
void ADXERR_ItoA2(int value, int extra, char *text, int size) {
    ADXERR_ItoA(value, text, size);
    strncat(text, D_0021B8A8 /* " " */, (size - strlen(text)) - 1);
    ADXERR_ItoA(extra, text + strlen(text), 4 - strlen(text));
}
