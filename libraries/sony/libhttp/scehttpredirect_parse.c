// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

extern char D_0071A970[];

/* Collects the new addresses a server gave in "Location" headers when it answered "this page has moved". In: `resp`,
   the reply. Out: a list of copies of the addresses, ended by a 0 entry (free it with sceHTTPFreeLocations), or 0 when
   there are none. A copy that fails for want of memory leaves a 0 entry, which ends the list early. Only a test
   routine (cp_http.c's http_test_07) calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPParseLocations
char **sceHTTPParseLocations(struct sceHTTPResponse *resp) {
    struct sceHTTPHeaderList *node;
    int count;
    char **arr;

    if (resp == 0) {
        goto err;
    }
    /* Step 1. Count the Location headers. */
    count = 0;
    for (node = resp->headers; node != 0; node = node->next) {
        if (sceHTTPLibStrcasecmp(node->name, D_0071A970 /* "Location" */) == 0) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    /* Step 2. Get a list one entry longer, for the end mark (4 bytes for each entry, an address). */
    arr = xmalloc((count + 1) * 4);
    if (arr == 0) {
    err:
        return 0;
    }
    arr[count] = 0;
    /* Step 3. Copy each address into it. */
    count = 0;
    for (node = resp->headers; node != 0; node = node->next) {
        if (sceHTTPLibStrcasecmp(node->name, D_0071A970 /* "Location" */) == 0) {
            arr[count] = sceHTTPLibStrsave(node->value);
            count++;
        }
    }
    return arr;
}
