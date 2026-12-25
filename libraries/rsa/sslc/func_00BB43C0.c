// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB43C0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_read_pw_string: asks for a passphrase, with the stored default prompt when none is given.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB43C0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BAF0D0 passwd_read_pw_string
#include "http/evp_prompt.h"

/* Asks the user for a password, with the stored prompt when none is given. On this console nothing is asked:
   passwd_read_pw_string (net_sockets.c) always gives -1, so that is the answer.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by pem_pwd_def_cb (2 calls).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB43C0.c func_00BB43C0
int EVP_read_pw_string(char *buffer, int size, char *prompt, int verify) {
    if (!prompt && D_007206A8[0]) {
        prompt = D_007206A8;
    }
    return passwd_read_pw_string(buffer, size, prompt, verify);
}
