// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDECA0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F528 ASN1_STRING_set
#define func_00BDECA0 X509_EXTENSION_set_data

#include "pes6/https/ssleay_091b_types.h"

extern int func_00B9F528(ASN1_STRING *str, unsigned char *data, int len);


// src: PES6 src/overlays/https/func_00BDECA0.c func_00BDECA0
int func_00BDECA0(X509_EXTENSION *ex, ASN1_STRING *data) {
    int i;
    if (ex == 0)
        return 0;
    i = func_00B9F528((ASN1_STRING *)ex->value, data->data, data->length);
    if (!i)
        return 0;
    return 1;
}
