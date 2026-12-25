// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_get_rbio.c */
/* NETHTTP.BIN: SSL-C's getters of a connection's two BIOs.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/convjobs.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *rbio;
    /* 0x10 */ void *wbio;
} SSL;

/* Gives the data channel a secure connection reads from.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/convjobs.c ADXPD_GetStat
void *SSL_get_rbio(const SSL *s) {
    return s->rbio;
}

/* Gives the data channel a secure connection writes to.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/convjobs.c ADXPD_GetNumBlk
void *SSL_get_wbio(const SSL *s) {
    return s->wbio;
}
