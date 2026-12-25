// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpheader_delete.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpheader.c). Doubly linked lists of HTTP header (name, value) pairs.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

/* Takes one header (one "name: value" line of a web request) out of its list, by linking its neighbours to each
   other, and frees it. In: `node`, the header. sceHTTPLibDelHeaderByName calls it.
   Name: Sony's, from Monster Hunter's symbol list (Sony's short name: delete one header).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpheader.c delete
void delete (struct sceHTTPHeaderList *node) {
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    sceHTTPFreeHeaderList(node);
}

/* Removes every header with the given name from a list of web headers, ignoring capitals. In: `list`; `name`. Out: the
   list's new first entry. sceHTTPSetOption and delete_auto_headers call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpheader.c sceHTTPLibDelHeaderByName
struct sceHTTPHeaderList *sceHTTPLibDelHeaderByName(struct sceHTTPHeaderList *list, const char *name) {
    struct sceHTTPHeaderList *head = list;
    struct sceHTTPHeaderList *next;

    for (; list != 0; list = next) {
        next = list->next;
        if (sceHTTPLibStrcasecmp(list->name, name) == 0) {
            if (head == list) {
                head = head->next;
            }
            delete (list);
        }
    }
    return head;
}
