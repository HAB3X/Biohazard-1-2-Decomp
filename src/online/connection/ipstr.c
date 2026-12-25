/* BOTH GAMES | online > connection > ipstr.c */
/* Dotted IPv4 address text to a number.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "netwk_lobby_screens.h"
#include "ipstr_decls.h"

/* parse_ipv4_string: turns an internet address written as text, such as "192.168.0.1", into one four-byte number.

   In: s, the text. First it checks the shape: only digits and dots, at most three digits in a row, at most three
   dots; anything else gives 0. Then it reads the four numbers one after the other, skipping to just past each dot;
   each keeps only its last 8 bits (0 to 255). Out: the four numbers packed into one, the first in the lowest of its
   four bytes (a byte holds 0 to 255). A text with fewer parts passes the check: "1.2" gives 1 and 2 with 0 for the
   two missing parts, not 0.
   Name: worked out from what it does (first given by the PAL server project's labels).

   match: the first of the four numbers is kept in a 16-bit variable; a 32-bit one gives the other numbers other
   registers (the processor's working places).

   The game uses it when it looks up a server (an address typed as numbers needs no look-up) and when it fills in
   the network settings screens.
   Games: Both games.
   Versions: Japanese. */
u32 parse_ipv4_string(char *s) {
    s32 dots = 0;
    s32 digits = 0;
    char *p;
    u32 i;
    u16 a;
    u32 b;
    u32 c;
    u32 d;

    p = s;
    while (*p != 0) {
        if (*p >= '0' && *p <= '9') {
            digits++;
            if (digits == 4) {
                return 0;
            }
        } else if (*p == '.') {
            dots++;
            digits = 0;
            if (dots == 4) {
                return 0;
            }
            p++;
            continue;
        } else {
            return 0;
        }
        p++;
    }
    i = 0;
    a = atoi(s) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    b = atoi(s + i) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    c = atoi(s + i) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    d = atoi(s + i) & 0xFF;
    return (((d & 0xFF) << 24) & 0xFF000000) | ((((c & 0xFF) << 16) & 0xFF0000) | ((a & 0xFF) | (((b & 0xFF)
            << 8) & 0xFF00)));
}
