// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_mem_ctrl.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mem.c).
   R_mem_ctrl: reads and changes the memory debugging mode bits.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define mh_mode D_00718680
#include "rcom/r_com.h"
#include <stdlib.h>

extern int mh_mode;

/* Changes or reads the developers' memory-check setting: 1 turns it on, 0 off; 2 turns its second mark on (only when it
   is on), 3 off; 8 only reads. Out: the setting as it was. Nothing in the tree calls it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_mem_ctrl
int R_mem_ctrl(int mode) {
    int ret;

    ret = mh_mode;

    switch (mode) {
    case 1:
        mh_mode = mh_mode | 1;
        break;
    case 0:
        mh_mode = mh_mode & ~1;
        break;
    case 3:
        mh_mode = mh_mode & ~2;
        break;
    case 2:
        if (mh_mode & 1) {
            mh_mode = mh_mode | 2;
        }
        break;
    case 8:
        ret = mh_mode;
        break;
    default:
        break;
    }
    return ret;
}
