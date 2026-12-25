/* BOTH GAMES | online > connection > cnlbsh.c */
/* The 10-byte length header of the lobby's message blocks, written as two columns of decimal digits.
   read_col_numeric from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67
   and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c; write_col_numeric from
   Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_codes.c.
   match: the helpers are static: the original keeps values in a1-a3/t-registers across their calls.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "common.h"
#pragma readonly_strings on

#pragma push
#pragma optimization_level 4
/* write_col_numeric: writes a number as text with a fixed count of digits, filling with zeros in front (5 digits:
   "00042"). In: out, where to write; value, the number; width, how many digits. No end mark is written. Out: always
   0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   mmbbc_encode uses it when the game builds a lobby message (the answer to the lobby server's challenge, and a
   connection pair message).
   Games: Both games.
   Versions: Japanese. */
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

/* read_col_numeric: reads a number written as digits in text. In: str, the text; n, how many characters to look at.
   Characters that are not digits are skipped: only '0' to '9' (letter codes 0x30 to 0x39) count. Out: the number.
   mmbbc_encode uses it when the game builds a lobby message.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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

/* mmbbc_encode: writes the 10-character front part of a block of lobby messages.

   The front part is two numbers of 5 digits each, written as text. Each is a 4-digit number read from the input,
   plus an amount the caller gives (add, the same for both). In: out, where to write (10 characters and an end mark);
   in, the text holding the two 4-digit numbers; add, the amount. Out: 0; -1 when either text is missing. What the
   two numbers stand for in the lobby's messages is not known yet ("mmbbc" is Capcom's name, not explained). The game
   calls it when it answers the lobby server's challenge as it logs in, and when it sends a connection pair message.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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
