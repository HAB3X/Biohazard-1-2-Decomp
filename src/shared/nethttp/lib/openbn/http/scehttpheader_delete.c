// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpheader.c). */
/*
 * Doubly linked lists of HTTP header (name, value) pairs.
 */
/* Appends a new node with copies of name and value at the tail of list
   (list may be NULL). Returns the new node, not the head. */

#include "openbn/http/scehttp.h"

/* Removes and frees every node whose name matches (case-insensitive).
   Returns the new head. */
/* Takes a header out of its list and frees it. */
// src: OPENBN src/http/scehttpheader.c delete
void delete(struct sceHTTPHeaderList *node) {
    if (node->prev != 0)
        node->prev->next = node->next;
    if (node->next != 0)
        node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    sceHTTPFreeHeaderList(node);
}

// src: OPENBN src/http/scehttpheader.c sceHTTPLibDelHeaderByName
struct sceHTTPHeaderList *sceHTTPLibDelHeaderByName(struct sceHTTPHeaderList *list, const char *name) {
    struct sceHTTPHeaderList *head = list;
    struct sceHTTPHeaderList *next;

    for (; list != 0; list = next) {
        next = list->next;
        if (sceHTTPLibStrcasecmp(list->name, name) == 0) {
            if (head == list)
                head = head->next;
            delete(list);
        }
    }
    return head;
}
