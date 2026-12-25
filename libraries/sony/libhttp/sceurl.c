// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > sceurl.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"
#include "http/sceurl.h"

int url_encoded_len(const unsigned char *s);

/* For each of the 256 byte values: 1 when the character may stand in a web address as it is, 3 when it must be
   written as "%" and two digits. */
extern char enlen[256];

/* Works out how long a text becomes once every character not allowed in a web address is written as "%" and two
   digits. In: `s`, the text. Out: the new length, adding each character's 1 or 3 from the enlen table. sceURLEscape
   calls it to know how much room the written-out text needs. Sony's name is url_encoded_len; open-bn's source calls
   it url_escaped_len.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c url_escaped_len
int url_encoded_len(const unsigned char *s) {
    int len = 0;

    if (*s != 0) {
        do {
            len += enlen[*s];
            s++;
        } while (*s != 0);
    }
    return len;
}
