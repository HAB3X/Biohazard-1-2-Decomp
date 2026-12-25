// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > svm_2_SVM_ItoA.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/svm.c.
   The function below compiles to the same bytes as Outbreak's.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define svm_itoa_work D_00246D00

#include "cri/string_2.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"

#define SVM_ITOA_DIGITS 32
extern char svm_itoa_work[SVM_ITOA_DIGITS];

/* Meant to write a number as decimal text, for CRI's error messages. In: `value`; `buf`, `size`, where to write and
   the room there. SVM_ItoA2 calls it when CRI's libraries build an error message with numbers in it; the game shows
   such messages only to developers.
   @bug The first part (the loop) stores each digit's value (0 to 9, not the letters "0" to "9") into `buf` itself, and
   puts a 0 over the last digit; the second part then copies, reversed, from svm_itoa_work (a scratch area of 32 bytes),
   which this function never fills. So the text written is whatever that area held (empty when it is all zeros). The
   game's own code does this; it is kept as it is.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ItoA
void SVM_ItoA(long value, char *buf, long size)
{
    long i;
    long len;

    /* Take the number apart, lowest digit first (see the @bug note above). */
    for (i = 0; i < SVM_ITOA_DIGITS; i++) {
        buf[i] = value % 10;
        value /= 10;
        if (value == 0) {
            buf[i] = 0;
            break;
        }
    }
    /* Copy the scratch area back to front into the caller's room, cut to fit, and end the text. */
    len = strlen(svm_itoa_work);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        buf[i] = svm_itoa_work[len - 1 - i];
    }
    buf[i] = 0;
}
