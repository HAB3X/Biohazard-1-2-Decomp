/* Reading a column of decimal digits.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

// src: MH1 0x005AE7F0
int read_col_numeric(str, n)
char *str;
int n;  {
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
