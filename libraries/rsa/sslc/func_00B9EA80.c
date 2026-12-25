// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EA80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_PRINTABLE_type.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EA80.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Picks the narrowest text kind that can hold a text (`len` characters, or up to its end mark when 0 or less): 19
   ("printable") for plain letters, digits, spaces and the signs ' ( ) + , - . / : = ?; 22 when other characters of
   the basic 128 (7-bit) set appear; 20 when any character uses the top bit (a value of 128 or more). Out: the kind.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EA80.c func_00B9EA80
int ASN1_PRINTABLE_type(unsigned char *s, int len) {
    int c;
    int ia5 = 0;
    int t61 = 0;
    if (len <= 0) {
        len = -1;
    }
    if (s == 0) {
        return 19;
    }
    while ((*s) && ((len--) != 0)) {
        c = *(s++);
        if (!(((((((((((((((((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z'))) || (c == ' ')) ||
                          ((c >= '0') && (c <= '9'))) ||
                         (c == ' ')) ||
                        (c == '\'')) ||
                       (c == '(')) ||
                      (c == ')')) ||
                     (c == '+')) ||
                    (c == ',')) ||
                   (c == '-')) ||
                  (c == '.')) ||
                 (c == '/')) ||
                (c == ':')) ||
               (c == '=')) ||
              (c == '?'))) {
            ia5 = 1;
        }
        if (c & 0x80) {
            t61 = 1;
        }
    }

    if (t61) {
        return 20;
    }
    if (ia5) {
        return 22;
    }
    return 19;
}
