// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > alga.c */
/* NETDNAS.BIN and NETHTTP.BIN: picking an implementation, from RSA's scrambling library (BSAFE). The library may have
   more than one implementation (way of doing the sums) of each scrambler; when a job starts it picks one from the
   caller's list (the chooser). The inner routines (the "algae") have their own error numbers, which the outer library
   turns into its own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/alga.c
#include "rcom/ah.h"

/* Picks the implementation a job will use. It goes through the caller's list in order; for each entry that is for this
   scrambler and this direction (scramble or unscramble), it fetches the key in the form that entry wants (when it wants
   one) and tries to bring it to life. The first that starts is kept. Out-of-memory, hardware and cancel errors stop the
   search at once; other errors move on to the next entry. Out: 0; the stopping error; the last error met; or the
   not-in-chooser error when no entry fits.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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

/* Turns an error number from the inner scrambling routines (0 to 20) into the outer library's numbering: for example 1
   cancelled, 2 wrong data, 5 wrong input data, 6 input too short, 10 no room for output, 16 out of memory, 18 hardware
   error; 19 and 20 become 550 and 551. Numbers it does not know become the general wrong-data error. Out: the outer
   number (0 stays 0).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ConvertAlgaeError(int status)
{
    /* One inner number to one outer number. */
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
