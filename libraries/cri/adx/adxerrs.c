// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxerrs.c */
/* CRI ADXERR: the error reports of the ADX libraries.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxerrs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/adxerrs.h"

extern AdxErrFunc adxerr_func;
extern void *adxerr_obj;
char adxerr_msg[256] = {0};
extern char adxerr_digits[32];
extern char D_0021B8A8[];

/* Starts the sound library's error path: no message, no error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_Init
void ADXERR_Init(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Shuts the sound library's error path down: no message, no error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_Finish
void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Registers the game's function for sound library errors, and a value handed to it. The round-and-lock part's errors
   go to the same function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_EntryErrFunc
void ADXERR_EntryErrFunc(AdxErrFunc func, void *obj) {
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}

/* Reports a sound library error: keeps the message (up to 255 characters) and hands it to the game's registered
   function and to the round-and-lock part's error path.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc1
void ADXERR_CallErrFunc1(const char *msg) {
    strncpy(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* Reports a sound library error whose message is two texts joined.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc2
void ADXERR_CallErrFunc2(const char *code, const char *msg) {
    strncpy(adxerr_msg, code, 0xFF);
    strncat(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* Is meant to write a number as decimal text for an error message. Because of the bug noted inside, the text comes
   out empty.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA
void ADXERR_ItoA(int value, char *dst, int size) {
    int i;
    int len;

    /* @bug: the digits go into dst, as values 0 to 9, but the text is copied from adxerr_digits, which nothing fills:
       dst ends up empty. */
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

/* Is meant to write two numbers with a space between, for an error message. See the bug notes inside and in
   ADXERR_ItoA.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA2
void ADXERR_ItoA2(int value, int extra, char *text, int size) {
    ADXERR_ItoA(value, text, size);
    strncat(text, D_0021B8A8 /* " " */, (size - strlen(text)) - 1);
    /* @bug: the room for the second number is counted from 4, not from size. */
    ADXERR_ItoA(extra, text + strlen(text), 4 - strlen(text));
}
