// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EC90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_UTCTIME_check.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00B9EC90.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;

/* Checks that a text holds a well-formed short date and time (two-digit year, month 1 to 12, day 1 to 31 and so on,
   then "Z" or a time-zone offset). Out: 1 when it does, 0 when not.
   @bug: after each character the check for the end of the text tests "past the end" where it should test "at the
   end", so a text that ends early is read one byte past its end (SSLeay 0.9.1b does the same).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EC90.c func_00B9EC90
int ASN1_UTCTIME_check(ASN1_STRING *d) {
    /* The lowest value allowed for each field (year, month, day, hour, minute, second, zone hours, zone minutes):
       {0, 1, 1, 0, 0, 0, 0, 0}. */
    extern int D_00715330[8];
    /* The highest value allowed for each field: {99, 12, 31, 23, 59, 59, 12, 59}. */
    extern int D_00715350[8];
    char *a;
    int n;
    int i;
    int l;
    int o;
    if (d->type != 23) {
        return 0;
    }
    l = d->length;
    a = (char *)d->data;
    o = 0;
    if (l < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && (((a[o] == 'Z') || (a[o] == '+')) || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = a[o] - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = ((n * 10) + a[o]) - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((n < D_00715330[i]) || (n > D_00715350[i])) {
            goto err;
        }
    }

    if (a[o] == 'Z') {
        o++;
    } else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if ((o + 4) > l) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = ((n * 10) + a[o]) - '0';
            if ((n < D_00715330[i]) || (n > D_00715350[i])) {
                goto err;
            }
            o++;
        }
    }
    return o == l;
err:
    return 0;
}
