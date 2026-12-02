// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2E68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3D480 D_00756058
#define func_00BB3090 func_006E3558

#include "pes6/https/ssleay_091b_types.h"

extern unsigned char D_00C3D480[128];
extern int func_00BB3090(unsigned char *t, unsigned char *f, int n);

// src: PES6 src/overlays/https/func_00BB2E68.c func_00BB2E68
int func_006E3330(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl, unsigned char *in, int inl) {
    int seof = -1;
    int eof = 0;
    int rv = -1;
    int ret = 0;
    int i;
    int v;
    int tmp;
    int n;
    int ln;
    int tmp2;
    int exp_nl;
    unsigned char *d;
    n = ctx->num;
    d = ctx->enc_data;
    ln = ctx->line_num;
    exp_nl = ctx->expect_nl;
    if ((inl == 0) || ((n == 0) && (D_00C3D480[in[0] & 0x7f] == 0xF2))) {
        rv = 0;
        goto end;
    }
    for (i = 0; i < inl; i++) {
        if (ln >= 80) {
            rv = -1;
            goto end;
        }
        tmp = *(in++);
        v = D_00C3D480[tmp & 0x7f];
        if (!((v | 0x13) == 0xF3)) {
            d[n++] = tmp;
            ln++;
        } else if (v == 0xFF) {
            rv = -1;
            goto end;
        }
        if (tmp == '=') {
            if (seof == (-1))
                seof = n;
            eof++;
        }
        if (v == 0xF0) {
            ln = 0;
            if (exp_nl) {
                exp_nl = 0;
                continue;
            }
        }
        exp_nl = 0;
        if (((i + 1) == inl) && (((n & 3) == 0) || eof))
            v = 0xF2;
        if ((v == 0xF2) || (n >= 64)) {
            if ((v != 0xF2) && (n >= 64))
                exp_nl = 1;
            tmp2 = v;
            if (n > 0) {
                v = func_00BB3090(out, d, n);
                if (v < 0) {
                    rv = 0;
                    goto end;
                }
                n = 0;
                ret += v - eof;
            } else {
                eof = 1;
                v = 0;
            }
            if ((v < ctx->length) && eof) {
                rv = 0;
                goto end;
            } else
                ctx->length = v;
            if (seof >= 0) {
                rv = 0;
                goto end;
            }
            out += v;
        }
    }

    rv = 1;
end:
    *outl = ret;

    ctx->num = n;
    ctx->line_num = ln;
    ctx->expect_nl = exp_nl;
    return rv;
}
