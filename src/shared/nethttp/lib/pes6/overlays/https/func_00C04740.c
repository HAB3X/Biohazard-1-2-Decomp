// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPDestroy.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04740.c. */

/* the donor headers' and sources' names for these */
#define func_00C07798 sceHTTPFreeURI
#define func_00C07CB8 sceHTTPFreeHeaderList
#define func_00C0A5B0 sceHTTPLibCleanUp
#define func_00C0B7D0 xfree
#include "pes6/https/client_state.h"

extern s32 sceHTTPCleanUpResponse(HttpClient *client);

// src: PES6 src/overlays/https/func_00C04740.c func_00C04740
s32 sceHTTPDestroy(HttpClient *client) {
    func_00C0A5B0(client);
    client->active = 0;
    client->state = 0;
    func_00C07798(client->addresses);
    client->addresses = 0;
    func_00C07798(client->proxyAddresses);
    client->proxyAddresses = 0;
    func_00C07CB8(client->headers);
    client->headers = 0;
    if (client->buffer && !(client->flags & 2)) {
        func_00C0B7D0(client->buffer);
    }
    client->buffer = 0;
    client->bufferSize = 0;
    sceHTTPCleanUpResponse(client);
    if (client->allocation) {
        func_00C0B7D0(client->allocation);
    }
    func_00C0B7D0(client);
    return 0;
}
