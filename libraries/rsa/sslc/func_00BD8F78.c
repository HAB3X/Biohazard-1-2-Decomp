// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8F78.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8F78.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); session: the keys agreed with one server,
   kept so the next link can reuse them; stack (sk_): SSL-C's growable list of pointers. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/session.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memset_call(void *, M2C_UNK, M2C_UNK) __asm__("memset");

M2C_UNK SSLCERT_free(s32);

M2C_UNK CRYPTO_free_ex_data(s32, void *, s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

M2C_UNK R_time_free(s32);

M2C_UNK ssl_cert_free(s32);

M2C_UNK sk_free(s32);

extern s32 D_0071994C;

extern char D_0071F558[];

/* Lets go of a session: counts one user out and, when nobody is left, wipes its secrets and frees its certificates
   and the record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_free, SSL_CTX_add_session and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8F78.c func_00BD8F78
void SSL_SESSION_free(void *session) {
    s32 startTime;
    s32 sessCert;
    s32 peer;
    s32 ciphers;

    /* Count one user out (the count at byte 0x98, lock number 14); only when none is left is the session freed. */
    if (R_locked_add(session + 0x98, -1, 0xE, ((void *)D_0071F558), 0x172) <= 0) {
        /* Free the extra data hung on it (kept at byte 0xBC), then wipe its secrets: 8 bytes at 8, the 48-byte master
           key at 0x14 and the 32-byte session number at 0x48. */
        CRYPTO_free_ex_data(D_0071994C, session, session + 0xBC);
        memset_call(session + 8, 0, 8);
        memset_call(session + 0x14, 0, 0x30);
        memset_call(session + 0x48, 0, 0x20);
        /* Free its time record, its copy of the server's certificates, the server's certificate and its cipher list. */
        startTime = ((SslcSession *)session)->time;
        if (startTime != 0) {
            R_time_free(startTime);
        }
        sessCert = ((SslcSession *)session)->sess_cert;
        if (sessCert != 0) {
            ssl_cert_free(sessCert);
        }
        peer = ((SslcSession *)session)->peer;
        if (peer != 0) {
            SSLCERT_free(peer);
        }
        ciphers = ((SslcSession *)session)->ciphers;
        if (ciphers != 0) {
            sk_free(ciphers);
        }
        /* Wipe the whole 0xD0-byte (208-byte) record and free it. */
        memset_call(session, 0, 0xD0);
        R_free(session);
    }
}
