// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > sceurl_unescape.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding.
   A web address may hold only some characters; any other is written as "%" and two hexadecimal digits (counting in
   sixteens: 0-9, then A-F for 10 to 15), so a space becomes "%20".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"
#include "http/sceurl.h"

extern char enlen[256]; /* for each character, its length written the web-address way: 1 allowed as it is, 3 as "%xx" */

/* the donor's static `hex`, a pointer to "0123456789ABCDEF" that stays in the game's data */
extern const char *D_00715100;

int url_encoded_len(const unsigned char *s);

/* Says whether a character is a hexadecimal digit. Out: 1 when it is.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int url_ishex(int c) {
    int ok = 0;

    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
        ok = 1;
    }
    return ok;
}

/* Checks a text written the web-address way and says how much room to allow for its plain form. In: `s`, the text.
   Out: the room to allow, or -1 when a "%" is not followed by two hexadecimal digits or the text holds a character
   that should have been written as "%xx".
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c url_unescape_len
int url_decoded_len(const unsigned char *s) {
    int len = 0;

    while (*s != 0) {
        if (*s == '%') {
            if (s[1] == 0 || !url_ishex(s[1]) || s[2] == 0 || !url_ishex(s[2])) {
                return -1;
            }
            /* 3 for the "%"; the loop then counts its two digits again, one each, so the room allowed is more than
               needed (never less). */
            len += 3;
        } else {
            len++;
            if (*s != '+' && enlen[*s] != 1) {
                return -1;
            }
        }
        s++;
    }
    return len;
}

/* Gives the value, 0 to 15, of a hexadecimal digit, or -1 when the character is not one.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int url_hexval(unsigned char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

/* Turns a text written the web-address way back into plain text: each "%" and two hexadecimal digits becomes the one
   character they stand for. In: `escaped`, the text. Out: the plain text in newly got memory, or 0 when the text is
   not well formed or memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c sceURLUnescape
char *sceURLUnescape(const char *escaped) {
    const unsigned char *str = (const unsigned char *)escaped;
    int len;
    char *out;
    char *dst;
    unsigned char c;

    /* Step 1. Check the text and get room for the result. */
    len = url_decoded_len(str);
    if (len < 0) {
        return 0;
    }

    out = xmalloc(len + 1);
    if (out == 0) {
        return 0;
    }

    /* Step 2. Copy, turning each "%xx" into one character. */
    dst = out;
    c = *str;
    if (c != 0) {
        do {
            if (c == '%') {
                /* The first digit counts sixteens ("<< 4" multiplies by 16), the second ones. */
                *dst = (char)((url_hexval(str[1]) << 4) + url_hexval(str[2]));
                dst++;
                str += 3;
            } else {
                *dst++ = *str++;
            }
            c = *str;
        } while (c != 0);
    }
    *dst = 0;

    return out;
}

/* Copies a whole text, writing each character not allowed in a web address as "%" and two hexadecimal digits. In:
   `str`, the text. Out: the copy in newly got memory, or 0 when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c sceURLEscape
char *sceURLEscape(const char *str) {
    const unsigned char *s = (const unsigned char *)str;
    /* Step 1. Work out the new length and get room for it. */
    int len = url_encoded_len(s);
    char *buf = xmalloc(len + 1);
    char *out;

    if (!buf) {
        return 0;
    }
    out = buf;
    /* Step 2. Copy, writing the characters that are not allowed as "%xx". */
    if (*s != 0) {
        do {
            /* Not allowed (length 3): "%", the digit for the sixteens (">> 4"), the digit for the rest ("& 0xF"). */
            if (enlen[*s] == 3) {
                *out = '%';
                out[1] = D_00715100[*s >> 4];
                out[2] = D_00715100[*s & 0xF];
                out += 3;
            } else {
                *out = *s;
                out += 1;
            }
            s++;
        } while (*s != 0);
    }
    *out = 0;
    return buf;
}
