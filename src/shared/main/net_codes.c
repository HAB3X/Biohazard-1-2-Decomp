/* Writing a number as a fixed number of decimal digits.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_codes.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Str_FormatDigits write_col_numeric

#include "mh2/common.h"
#include "mh2/net_codes.h"
#pragma optimization_level 4

/* Writes the n lowest decimal digits of v at out (no terminator). */
// src: MH2 0x0030AB90
// src: MH1 0x005AE5C0
s32 Str_FormatDigits(char *out, s32 value, s32 width) {
    s32 i;

    out += width - 1;
    for (i = 0; i < width; i++) {
        *out-- = value % 10 + '0';
        value /= 10;
    }
    return 0;
}
