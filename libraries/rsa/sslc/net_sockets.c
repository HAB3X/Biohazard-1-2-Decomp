/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > net_sockets.c */
/* NETHTTP.BIN: SSL-C's passwd_read_pw_string, which always fails here: built byte for byte like an unused socket stub of
   Monster Hunter 2.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Asking the user for a password: not available on this console. Out: -1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by EVP_read_pw_string.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00308F30
// src: MH1-SYM dnas_net 0x00A25798
int passwd_read_pw_string(void) {
    return -1;
}
