// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpstr.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   The HTTP library's string helpers: allocating copies and concatenation, case-blind comparison and decimal parsing.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include "http/scehttp_2.h"

/* newlib's character table, at the address the code reads it (the lower-case bit is _L) */
#define _ctype_ D_002193E8

extern char _ctype_[];

/* Gives the capital of a small letter; any other character comes back unchanged. Used for comparing texts without
   regard to capitals.
   It looks the character up in a table of character kinds that comes with the C library (the standard helpers every
   C program has): the table's mark for a small letter is set, and taking 32 off turns a small letter into its
   capital ("a" is 97, "A" is 65). sceHTTPLibStrcasecmp and sceHTTPLibStrcasesub use it.
   match: (for programmers) written as a small function of its own, not a macro: only that rebuilds the game's code.
   Name: worked out from what it does (open-bn's source reads glibc's __ctype_toupper table here).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int to_upper(int c) {
    return ((_ctype_ + 1)[c] & _L) ? c - 0x20 : c;
}

/* Makes a copy of a text in newly got memory. Out: the copy (the caller frees it), or 0 when no text was given or
   memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrsave
char *sceHTTPLibStrsave(const char *s) {
    char *buf;

    if (s == 0) {
        return 0;
    }
    buf = xmalloc(strlen(s) + 1);
    if (buf == 0) {
        return 0;
    }
    strcpy(buf, s);
    return buf;
}

/* Makes a copy of the first `n` characters of a text (or all of it when it is shorter) in newly got memory, with an
   end mark. Out: the copy, or 0 when no text was given or memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrnsave
char *sceHTTPLibStrnsave(const char *s, unsigned int n) {
    unsigned int len;
    char *buf;

    if (s == 0) {
        return 0;
    }

    len = strlen(s);
    if (len < n) {
        n = len;
    }

    buf = xmalloc(n + 1);
    if (buf == 0) {
        return 0;
    }

    if (n != 0) {
        strncpy(buf, s, n);
    }

    buf[n] = 0;
    return buf;
}

/* Adds one text onto the end of another, growing the first one's memory to fit. In: `s0`, the first text (0 to start
   with a copy of the second); `s1`, the text to add. Out: the joined text, which may have moved; `s0` unchanged when
   there is nothing to add; 0 when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrcatsave
char *sceHTTPLibStrcatsave(char *s0, const char *s1) {
    if (s1 == 0 || *s1 == 0 || s1 == s0) {
        return s0;
    }

    if (s0 != 0) {
        unsigned int len0 = strlen(s0);
        unsigned int len1 = strlen(s1);
        char *buf = xrealloc(s0, len0 + len1 + 1);

        if (buf == 0) {
            return 0;
        }
        strcpy(buf + len0, s1);
        s0 = buf;
    } else {
        s0 = xmalloc(strlen(s1) + 1);
        if (s0 == 0) {
            return 0;
        }
        strcpy(s0, s1);
    }
    return s0;
}

/* Joins any number of texts into one new text. In: `s`, the first text (may be 0; it is freed), then the others, ended
   by 0. Out: the new text, or 0 when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibVStrcat
char *sceHTTPLibVStrcat(char *s, ...) {
    va_list ap;
    char *first;
    char *acc;
    char *r;
    char *q;

    /* Step 1. Start with a copy of the first text. */
    r = s;
    va_start(ap, s);
    first = r;
    if (s == 0) {
        acc = 0;
    } else {
        acc = sceHTTPLibStrsave(s);
        if (acc == 0) {
            return 0;
        }
    }
    /* Step 2. Add each further text in turn. A failure frees what was built. */
    while ((q = va_arg(ap, char *)) != 0) {
        r = sceHTTPLibStrcatsave(acc, q);
        if (r == 0) {
            xfree(acc);
            break;
        }
        acc = r;
    }
    va_end(ap);
    /* Step 3. Free the first text, now that it has been copied. */
    if (r != 0 && first != 0) {
        /* @bug: when no texts follow the first, `r` is the first text itself, so this frees it and the caller gets
           back memory that was just handed back. */
        xfree(first);
    }
    return r;
}

/* Compares two texts ignoring capitals. Out: 0 when equal, otherwise the difference between the first two characters
   that differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrcasecmp
int sceHTTPLibStrcasecmp(const char *s1, const char *s2) {
    const char *p1 = s1;
    const char *p2 = s2;
    char c1, c2;
    int diff;

    for (;;) {
        c1 = *p1;
        c2 = *p2;
        diff = to_upper(c1) - to_upper(c2);
        if (diff != 0) {
            return diff;
        }
        if (c1 == 0) {
            return 0;
        }
        p1++;
        p2++;
    }
}

/* Says whether one text starts with another, ignoring capitals. In: `s1`, the text; `s2`, the start to look for. Out:
   0 when it does, otherwise the difference at the first place they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrcasesub
int sceHTTPLibStrcasesub(const char *s1, const char *s2) {
    unsigned int len;
    int diff;

    if (s2 == 0) {
        return 0;
    }
    len = strlen(s2);
    while (len != 0) {
        diff = to_upper(*s1) - to_upper(*s2);
        if (diff != 0) {
            return diff;
        }
        s1++;
        len--;
        s2++;
    }
    return 0;
}

/* Says whether one text starts with another, capitals counting. In: `s1`, the text; `s2`, the start to look for. Out:
   0 when it does, otherwise the difference at the first place they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrsub
int sceHTTPLibStrsub(const char *s1, const char *s2) {
    unsigned int len;
    int diff;

    if (s2 == 0) {
        return 0;
    }
    len = strlen(s2);
    while (len != 0) {
        diff = *s1 - *s2;
        if (diff != 0) {
            return diff;
        }
        s1++;
        len--;
        s2++;
    }
    return 0;
}

/* Reads a number written in ordinary digits, as large as about nine million million million (the most 8 bytes hold).
   In: `p`, the text; `end`, where to put the place the digits stopped. Out: the number, 0 when there are no digits.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpstr.c sceHTTPLibStrtodi
long long sceHTTPLibStrtodi(const char *p, const char **end) {
    long long val = 0;

    if (p == 0) {
        goto out;
    }
    while (isdigit(*p)) {
        val = val * 10 + (*p - '0');
        p++;
    }
out:
    *end = p;
    return val;
}
