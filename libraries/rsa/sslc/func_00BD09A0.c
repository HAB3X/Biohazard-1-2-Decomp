// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD09A0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_mt_error: the library reason code for an SSL 2 protocol error number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD09A0.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Turns an SSL 2 error number from the other side into the library's own reason number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl2_part_read.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD09A0.c func_00BD09A0
int ssl_mt_error(int n) {
    int ret;
    /* SSL 2 error codes from the server, turned into SSL faults: 1 (no common cipher) is 203, 2 (no certificate) 202, 4
       (bad certificate) 201, 6 (unsupported certificate kind) 204; anything else is 253 (an unknown error). */
    switch (n) {
    case 0x0001:
        ret = 203;
        break;

    case 0x0002:
        ret = 202;
        break;

    case 0x0004:
        ret = 201;
        break;

    case 0x0006:
        ret = 204;
        break;

    default:
        ret = 253;
        break;
    }

    return ret;
}
