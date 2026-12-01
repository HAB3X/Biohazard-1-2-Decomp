// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EA80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EA80 ASN1_PRINTABLE_type


// src: PES6 src/overlays/https/func_00B9EA80.c func_00B9EA80
int func_00B9EA80(unsigned char *s, int len) {
    int c;
    int ia5 = 0;
    int t61 = 0;
    if (len <= 0)
        len = -1;
    if (s == 0)
        return 19;
    while ((*s) && ((len--) != 0)) {
        c = *(s++);
        if (!(((((((((((((((((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z'))) ||
                           (c == ' ')) ||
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
              (c == '?')))
            ia5 = 1;
        if (c & 0x80)
            t61 = 1;
    }

    if (t61)
        return 20;
    if (ia5)
        return 22;
    return 19;
}
