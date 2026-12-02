// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EC90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3BE30 D_00754A30
#define D_00C3BE50 D_00754A50

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;


// src: PES6 src/overlays/https/func_00B9EC90.c func_00B9EC90
int func_006CF628(ASN1_STRING *d) {
    /* min is initialized to {0, 1, 1, 0, 0, 0, 0, 0}. */
    extern int D_00C3BE30[8];
    /* max is initialized to {99, 12, 31, 23, 59, 59, 12, 59}. */
    extern int D_00C3BE50[8];
    char *a;
    int n;
    int i;
    int l;
    int o;
    if (d->type != 23)
        return 0;
    l = d->length;
    a = (char *)d->data;
    o = 0;
    if (l < 11)
        goto err;
    for (i = 0; i < 6; i++) {
        if ((i == 5) && (((a[o] == 'Z') || (a[o] == '+')) || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9'))
            goto err;
        n = a[o] - '0';
        if ((++o) > l)
            goto err;
        if ((a[o] < '0') || (a[o] > '9'))
            goto err;
        n = ((n * 10) + a[o]) - '0';
        if ((++o) > l)
            goto err;
        if ((n < D_00C3BE30[i]) || (n > D_00C3BE50[i]))
            goto err;
    }

    if (a[o] == 'Z')
        o++;
    else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if ((o + 4) > l)
            goto err;
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9'))
                goto err;
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9'))
                goto err;
            n = ((n * 10) + a[o]) - '0';
            if ((n < D_00C3BE30[i]) || (n > D_00C3BE50[i]))
                goto err;
            o++;
        }
    }
    return o == l;
err:
    return 0;
}
