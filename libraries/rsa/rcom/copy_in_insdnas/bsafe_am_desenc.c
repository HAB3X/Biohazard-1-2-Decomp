// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desenc.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of DES
   (a block scrambler with 8-byte blocks and an 8-byte key) for scrambling. The DNAS check (Sony's disc and network
   check, run before File 2 goes online) uses this library to scramble, unscramble and check its data; the player
   sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of
   Sony's BB Navigator). Words such as function table, block scrambler and round keys are explained in
   libraries/README.md. A block scrambler's function table has a place for scrambling one block and a place for
   unscrambling one; a table made for one direction puts a "not supported" stand-in in the other place.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
#include "rcom/descore.h"

/* Says how much working memory DES scrambling needs: 128 bytes (its round keys). Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
static int DESEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

/* Works out the round keys for scrambling from the 8-byte key. Out: 0. Runs during the DNAS check, when a DES
   scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    return 0;
}

/* Scrambles one 8-byte block with DES. Out: 0. Runs during the DNAS check, once for each block it scrambles.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

/* Fills the table's unscrambling place, which a scrambling table cannot do (RSA named this stand-in Restart). Out:
   9, "not supported".
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptRestart(void)
{
    return 9;
}

/* Gives DES's block size, 8 bytes. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
