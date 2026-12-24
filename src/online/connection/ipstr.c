/* BOTH GAMES | online > connection > ipstr.c */
/* Dotted IPv4 address text to a number.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "netwk_lobby_screens.h"
#include "ipstr_decls.h"

/* parse_ipv4_string: turns an internet address written as text, such as "192.168.0.1", into one four-byte number.

   In: s, the text. First it checks the shape: only digits and dots, at most three digits in a row, at most three
   dots; anything else gives 0. Then it reads the four numbers one after the other, skipping to just past each dot.
   Out: the four numbers packed into one, the first in the lowest byte; 0 for a text that is not an address.

   match: the first octet is a u16 local (a u32 puts two of the octets in the other pair of temporaries).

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
