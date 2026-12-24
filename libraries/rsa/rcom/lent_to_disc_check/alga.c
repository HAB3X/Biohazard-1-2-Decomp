// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > alga.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (alga.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/alga.c
/*
 * The algae choice of BSAFE: AlgaChoiceChoose picks the implementation of an algorithm, and
 * ConvertAlgaeError translates its return codes into BE_* codes.
 */
#include "rcom/ah.h"

/* Picks the implementation an algorithm will use. It goes through the list of candidates the caller allows; for each
   one that fits the algorithm and the direction (scramble or unscramble) it fetches the key in the form that
   candidate wants and tries to start it. The first that starts is installed. Out: 0, or the last error when none
   fits.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AlgaChoiceChoose(void *this_, void *methodsSlot, int mode, void *key, int initArg,
                     AlgaEntry **chooser, void *surrender)
{
    AlgaChoice *slot = methodsSlot;
    int status = BE_METHOD_NOT_IN_CHOOSER;

    for (; *chooser != 0; chooser++) {
        void *info;
        int rc;

        if ((*chooser)->tag == slot->tag && (*chooser)->mode == mode) {
            if ((*chooser)->infoType != 0) {
                rc = B_KeyGetInfo(key, &info, (*chooser)->infoType);
                if (rc != 0) {
                    if (rc == BE_ALLOC || rc == BE_HARDWARE || rc == BE_CANCEL)
                        return rc;
                    status = rc;
                    continue;
                }
            } else {
                info = 0;
            }
            rc = slot->instantiate(slot, info, initArg, *chooser,
                                   ((void **)this_)[1], surrender);
            if (rc != 0) {
                if (rc == BE_ALLOC || rc == BE_HARDWARE || rc == BE_CANCEL)
                    return rc;
                status = rc;
                continue;
            }
            slot->methods = (*chooser)->methods;
            return 0;
        }
    }
    return status;
}

/* Turns an error number from the inner scrambling routines into the outer library's numbering (cancelled, wrong
   data, wrong key size, out of memory and so on); numbers it does not know become 550.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ConvertAlgaeError(int status)
{
    switch (status) {
    case 0:
        return 0;
    case 1:
        return BE_CANCEL;
    case 2:
        return BE_DATA;
    case 3:
        return BE_EXPONENT_EVEN;
    case 17:
        return BE_EXPONENT_ONE;
    case 4:
        return BE_EXPONENT_LEN;
    case 18:
        return BE_HARDWARE;
    case 5:
        return BE_INPUT_DATA;
    case 6:
        return BE_INPUT_LEN;
    case 13:
        return BE_KEY_INFO;
    case 12:
        return BE_KEY_LEN;
    case 7:
        return BE_MODULUS_LEN;
    case 11:
        return BE_NOT_INITIALIZED;
    case 9:
        return BE_NOT_SUPPORTED;
    case 10:
        return BE_OUTPUT_LEN;
    case 15:
        return BE_ALGORITHM_INFO;
    case 16:
        return BE_ALLOC;
    case 19:
        return 550;
    case 20:
        return 551;
    }
    return BE_DATA;
}
