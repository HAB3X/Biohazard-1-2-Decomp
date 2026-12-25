// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C04740.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPDestroy: shuts the client down and frees its addresses, headers, buffer, response and itself.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04740.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00C07798 sceHTTPFreeURI
#define func_00C07CB8 sceHTTPFreeHeaderList
#define func_00C0A5B0 sceHTTPLibCleanUp
#define func_00C0B7D0 xfree
#include "http/client_state.h"

extern s32 sceHTTPCleanUpResponse(HttpClient *client);

/* Ends a web connection record and frees everything it holds. The lobby's web browser calls it when it has finished
   with a page (http_test_09) or after an error (http_test_11, cp_http.c). In: `client`, the record. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C04740.c func_00C04740
s32 sceHTTPDestroy(HttpClient *client) {
    /* Step 1. Stop its helper jobs and close its network connection. */
    sceHTTPLibCleanUp(client);
    client->active = 0;
    client->state = 0;
    /* Step 2. Free its addresses, its headers, its receive memory (unless the game supplied that), the server's reply
       and any other memory it got. */
    sceHTTPFreeURI(client->addresses);
    client->addresses = 0;
    sceHTTPFreeURI(client->proxyAddresses);
    client->proxyAddresses = 0;
    sceHTTPFreeHeaderList(client->headers);
    client->headers = 0;
    if (client->buffer && !(client->flags & 2)) {
        xfree(client->buffer);
    }
    client->buffer = 0;
    client->bufferSize = 0;
    sceHTTPCleanUpResponse(client);
    if (client->allocation) {
        xfree(client->allocation);
    }
    /* Step 3. Free the record itself. */
    xfree(client);
    return 0;
}
