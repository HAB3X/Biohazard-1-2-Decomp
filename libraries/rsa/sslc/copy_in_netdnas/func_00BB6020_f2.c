// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB6020_f2.c */
/* netdnas (File 2): creates an empty hash table with sixteen bucket slots, eight in use; the string hash and strcmp are
   the defaults. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6020.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - look-up table (hash table): a table that finds an entry fast through a number worked out from the entry (its
     look-up number).
   Longer explanations: libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "http/ssleay_091b_types.h"

extern int strcmp(const char *a, const char *b);
extern unsigned long D_006D5F40(char *text); /* likely lh_strhash */
extern void *func_006E0128(size_t size); /* likely Malloc */
extern void func_006E0178(void *memory); /* likely Free */

/* Makes an empty look-up table, with the caller's two functions: one that works out an entry's look-up number and one
   that compares two entries (with none given, it compares them as text and uses the library's default look-up
   function).
   The table starts with 16 slots, 8 in use; it grows when there are more than 2 entries a slot on average and shrinks
   below 1 (the 512 and 256 are those averages in 256ths). Out: the table, or 0 when memory runs out.
   Likely library name: lh_new (SSLeay's lhash.c function sets every member in the same order).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BB6020.c func_00BB6020
LHASH *func_006E6010(unsigned long (*h)(), int (*c)()) {
    LHASH *ret;
    int i;
    if ((ret = (LHASH *)func_006E0128(sizeof(LHASH))) == 0) {
        goto err0;
    }
    if ((ret->b = (LHASH_NODE **)func_006E0128((sizeof(LHASH_NODE *)) * 16)) == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->b[i] = 0;
    }

    ret->comp = (c == 0) ? ((int (*)())strcmp) : (c);
    ret->hash = (h == 0) ? ((unsigned long (*)())D_006D5F40) : (h);
    ret->num_nodes = 16 / 2;
    ret->num_alloc_nodes = 16;
    ret->p = 0;
    ret->pmax = 16 / 2;
    ret->up_load = 2 * 256;
    ret->down_load = 256;
    ret->num_items = 0;
    ret->num_expands = 0;
    ret->num_expand_reallocs = 0;
    ret->num_contracts = 0;
    ret->num_contract_reallocs = 0;
    ret->num_hash_calls = 0;
    ret->num_comp_calls = 0;
    ret->num_insert = 0;
    ret->num_replace = 0;
    ret->num_delete = 0;
    ret->num_no_delete = 0;
    ret->num_retrieve = 0;
    ret->num_retrieve_miss = 0;
    ret->num_hash_comps = 0;
    ret->error = 0;
    return ret;
err1:
    func_006E0178(ret);

err0:
    return 0;
}
