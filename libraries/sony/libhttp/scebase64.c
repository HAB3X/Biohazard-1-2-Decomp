// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scebase64.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): the base64 coder and decoder.
   From open-bn (MatteoTurri/open-bn, MIT; its licence is in the LICENSE of this library's folder): src/http/scebase64.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scebase64.h"

extern const char *b64str;

/* Turns bytes into base64 text: a way of writing any data with only letters, digits, "+" and "/", four characters for
   every three bytes. Web logins send the user name and password this way. In: `src`, `len`, the bytes; `dst`, where to
   write the text. Out: the text's length.
   sceHTTPSetBasicAuth calls it for a "basic" login.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scebase64.c sceBASE64Encoder
int sceBASE64Encoder(unsigned char *src, char *dst, int len) {
    char *dstStart = dst;
    int chunk = 0;
    int one;

    /* Step 1. Each full group of three bytes (24 on-off values, bits) becomes four characters, six bits to a
       character: 64 possible characters. */
    while (len >= 3) {
        chunk = (src[0] << 16) | (src[1] << 8) | src[2];

        dst[0] = b64str[(unsigned int)chunk >> 18];
        dst[1] = b64str[(chunk >> 12) & 0x3f];
        dst[2] = b64str[(chunk >> 6) & 0x3f];
        src += 3;
        len -= 3;
        dst[3] = b64str[chunk & 0x3f];
        dst += 4;
    }

    /* Step 2. One or two bytes left over also become four characters, with "=" filling the places that have no data. */
    one = len < 2;
    if (len > 0) {
        chunk = src[0] << 16;
    }
    if (!one) {
        chunk |= src[1] << 8;
    }
    if (len > 0) {
        dst[0] = b64str[(chunk >> 18) & 0x3f];
        dst[1] = b64str[(chunk >> 12) & 0x3f];
        if (!one) {
            dst[2] = b64str[(chunk >> 6) & 0x3f];
        } else {
            dst[2] = '=';
        }
        dst[3] = '=';
        dst += 4;
    }

    return dst - dstStart;
}

signed char char2index[256] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1,
    -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

/* Turns one line of base64 text (at most 76 characters) back into bytes. In: `src`, `len`, the text; `dst`, where to
   put the bytes. Out: how many bytes; -1 when the text holds a character that is not base64, or does not end in a full
   group of four.
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scebase64.c sceBASE64LineDecoder
int sceBASE64LineDecoder(const char *src, char *dst, int len) {
    const unsigned char *p = (const unsigned char *)src;
    int outLen;
    int chunk;
    int b;

    outLen = 0;
    if (len > 76) {
        len = 76;
    }

    /* Step 1. Each group of four characters, but the last, becomes three bytes. Each character is looked up for its
       six bits (one of 64 values); a character not in the table is an error. */
    while (len >= 5) {
        b = char2index[p[0]];
        if (b == -1) {
            return -1;
        }
        chunk = b << 18;
        b = char2index[p[1]];
        if (b == -1) {
            return -1;
        }
        chunk |= b << 12;
        b = char2index[p[2]];
        if (b == -1) {
            return -1;
        }
        chunk |= b << 6;
        b = char2index[p[3]];
        if (b == -1) {
            return -1;
        }
        chunk |= b;

        p += 4;
        len -= 4;

        dst[0] = (char)(chunk >> 16);
        dst[1] = (char)(chunk >> 8);
        dst[2] = (char)chunk;
        dst += 3;

        outLen += 3;
    }

    /* Step 2. The last group must be four characters. It may end in one or two "=", which stand for missing bytes:
       then only two bytes or one byte come out. */
    if (len != 4) {
        return -1;
    }

    b = char2index[p[0]];
    if (b == -1) {
        return -1;
    }
    chunk = b << 18;
    b = char2index[p[1]];
    if (b == -1) {
        return -1;
    }
    chunk |= b << 12;

    if (p[2] == '=') {
        if (p[3] != '=') {
            return -1;
        }
        outLen += 1;
    } else {
        b = char2index[p[2]];
        if (b == -1) {
            return -1;
        }
        chunk |= b << 6;
        if (p[3] != '=') {
            b = char2index[p[3]];
            if (b == -1) {
                return -1;
            }
            chunk |= b;
            outLen += 3;
        } else {
            outLen += 2;
        }
    }

    dst[0] = (char)(chunk >> 16);
    dst[1] = (char)(chunk >> 8);
    dst[2] = (char)chunk;

    return outLen;
}
