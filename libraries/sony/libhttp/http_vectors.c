// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_vectors.c */
/* Source: decompiled for this project from the game's code; no donor. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): two helpers. */

void xfree(void *p);

signed char enlen[256] = {
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  1,  3,  3,  1,  1,  3,
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  3,  3,  3,
     3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  3,  1,
     3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
     3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
};

/* the length of each byte once encoded in a URL */

/* The length n bytes at s take once encoded.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int url_encoded_lenN(const unsigned char *s, unsigned int n) {
    int len = 0;

    while (n--) {
        len += enlen[*s++];
    }
    return len;
}

/* Frees a null-ended vector of pointers, and the vector.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void freevec(void **v) {
    int i;

    for (i = 0; v[i] != 0; i++) {
        xfree(v[i]);
    }
    xfree(v);
}
