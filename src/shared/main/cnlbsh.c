/* The 10-byte length header of the lobby's message blocks, written as two columns of decimal digits.
   read_col_numeric from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67
   and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c; write_col_numeric from
   Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_codes.c.
   match: the helpers are static: the original keeps values in a1-a3/t-registers across their calls. */
#include "mh1/lbnet_proto.h"
#include "common.h"
#pragma readonly_strings on

#pragma push
#pragma optimization_level 4
/* Writes the n lowest decimal digits of v at out (no terminator). */
// src: MH2 0x0030AB90
// src: MH1 0x005AE5C0
static int write_col_numeric(char *out, int value, int width) {
    int i;

    out += width - 1;
    for (i = 0; i < width; i++) {
        *out-- = value % 10 + '0';
        value /= 10;
    }
    return 0;
}
#pragma pop

// src: MH1 0x005AE7F0
static int read_col_numeric(str, n)
char *str;
int n;
{
    int v = 0;
    int i;
    int d;

    for (i = 0; i < n; i++) {
        char c = *str;
        if (c >= 0x30 && c < 0x3A) {
            d = c - 0x30;
            v = v * 10;
            v += d;
        }
        str++;
    }
    return v;
}

/* Writes the 10-byte message block header: the length in `in` plus `add`, in 5 digits, twice. */
int mmbbc_encode(out, in, add)
char *out;
char *in;
u16 add;
{
    int a;
    int b;

    if (out == 0 || in == 0) {
        return -1;
    }
    a = read_col_numeric(in, 4) + add;
    b = add + read_col_numeric(in + 4, 4);
    write_col_numeric(out, a, 5);
    write_col_numeric(out + 5, b, 5);
    out[10] = 0;
    return 0;
}
