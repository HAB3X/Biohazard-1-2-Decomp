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

/* Starts the sound library's error reporting: the last message is cleared (all 256 bytes) and no error function (the
   game's function that is told of each error) is stored. The sound player's start-up calls it (ADXT_Init).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_Init
void ADXERR_Init(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Shuts the sound library's error reporting down: the last message is cleared and the error function forgotten. The
   sound player's shut-down calls it (ADXT_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_Finish
void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Stores the game's function for sound library errors, and `obj`, a value of the game's own handed back with each call.
   The errors of CRI's round-and-lock part (SVM, see svm.c: it runs the library's regular rounds and holds its locks) go
   to the same function. The sound player passes it on (ADXT_EntryErrFunc).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_EntryErrFunc
void ADXERR_EntryErrFunc(AdxErrFunc func, void *obj) {
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}

/* Reports a sound library error: keeps the message (up to 255 characters) and hands it to the game's stored function,
   then to the round-and-lock part's own error report (SVM_CallErr). Every part of the sound library calls it for each
   error it finds.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Reports a sound library error whose message is two texts joined: the message, which starts with its error code (such
   as "E9081001"), then a detail such as a number or a file name. The sound player, the unpacker and the file reader
   call it for those messages.
   @bug (a mistake in CRI's code): the join is allowed 255 more characters whatever the first text already used, so a
   long pair would run past the end of the 256-byte message store.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Is written to turn a number into decimal text (the digits 0 to 9 as characters) for an error message. Because of the
   mistake noted inside, the text comes out empty. ADXERR_ItoA2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA
void ADXERR_ItoA(int value, char *dst, int size) {
    int i;
    int len;

    /* @bug (a mistake in CRI's code): the digits go into dst, as values 0 to 9 (not the characters '0' to '9'), but
       the text is then copied from adxerr_digits, a 32-byte store for the digits that nothing fills: dst ends up
       empty. */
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

/* Is written to turn two numbers into text with a space between, for an error message. See the mistakes noted inside
   and in ADXERR_ItoA. The sound player calls it to put numbers into its messages (ADXT_StartAfs, adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA2
void ADXERR_ItoA2(int value, int extra, char *text, int size) {
    ADXERR_ItoA(value, text, size);
    strncat(text, D_0021B8A8 /* " " */, (size - strlen(text)) - 1);
    /* @bug (a mistake in CRI's code): the room for the second number is counted as 4 minus the text so far, not from
       `size`, so it gets little or no room. */
    ADXERR_ItoA(extra, text + strlen(text), 4 - strlen(text));
}
