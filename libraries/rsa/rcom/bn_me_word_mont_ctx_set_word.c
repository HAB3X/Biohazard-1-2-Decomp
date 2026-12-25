// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_me_word_mont_ctx_set_word.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_word.c).
   bn_mont_ctx_set_word: the word method's set function: sets the Montgomery context for a modulus, or stores an
   exponent's program.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"
#include "rcom/bn_me.h"

void bn_zexpand(BIGNUM *a, int words);

#include "rcom/r_com.h"
#include <string.h>

/* The built-in method's "set a value" function. Mode 1 sets the modulus (the number the remainder is taken by) and
   prepares the Montgomery speed-up for it; mode 3 stores the power as a square-and-multiply program. Out: 0 when done
   (in this library 0 is success); 1 on failure (mode 1: BN_MONT_CTX_set_word failed; mode 3: no program, or no
   memory) and for any other mode.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The method table calls it
   through a stored function, while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_word.c bn_mont_ctx_set_word
#line 65

int bn_mont_ctx_set_word(BN_ME_WORD *ctxArg, BIGNUM *mod, int mode, int flags, BN_CTX *bnctx) {
    int r;
    BN_MONT_CTX *mont;
    int nwords;
    unsigned char *prog;
    int i;

    /* Mode 1: the modulus. BN_MONT_CTX_set_word gives 1 on success, so `r == 0` turns that into 0 for success. */
    if (mode == 1) {
        mont = ctxArg->mont;
        r = BN_MONT_CTX_set_word(mont, mod, bnctx);
        nwords = ctxArg->base.meth->nwords;

        /* match: Outbreak calls bn_zexpand */
        if (mod->top < nwords) {
            bn_zexpand(&(mont->RR), nwords);
            bn_zexpand(&(mont->N), nwords);
        }

        return r == 0;
    /* Mode 3: the power. Make its program and keep a copy in the record, freeing any older one. */
    } else if (mode == 3) {
        i = BN_gen_exp_bits(mod, &prog, flags, bnctx);
        if (i < 2) {
            return 1;
        }

        if (ctxArg->prog != 0) {
            R_free(ctxArg->prog);
        }

        if ((ctxArg->prog = R_malloc(i)) == 0) {
            return 1;
        }

        memcpy(ctxArg->prog, prog, i);

        return 0;
    } else {
        return 1;
    }
}
