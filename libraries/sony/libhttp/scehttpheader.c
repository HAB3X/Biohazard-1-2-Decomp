// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpheader.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpheader.c). Doubly linked lists of HTTP header (name, value) pairs.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

/* Adds one "Name: value" header to the end of a list of web headers, keeping its own copies of both texts. In: `list`
   (0 to start a list); `name`; `value`. Out: the new entry, or 0 when a text is missing or memory ran out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpheader.c sceHTTPAddHeaderList
struct sceHTTPHeaderList *sceHTTPAddHeaderList(struct sceHTTPHeaderList *list, const char *name, const char *value) {
    char *name_dup;
    char *value_dup;
    struct sceHTTPHeaderList *node;

    if (name == 0 || value == 0) {
        return 0;
    }

    /* Step 1. Find the list's last entry. */
    while (list != 0 && list->next != 0) {
        list = list->next;
    }

    /* Step 2. Copy the name and the value. A failure frees what was copied. */
    name_dup = sceHTTPLibStrsave(name);
    if (name_dup == 0) {
        return 0;
    }
    value_dup = sceHTTPLibStrsave(value);
    if (value_dup == 0) {
        xfree(name_dup);
        return 0;
    }

    /* Step 3. Make the entry and link it after the last one. */
    node = xmalloc(sizeof(struct sceHTTPHeaderList));
    if (node == 0) {
        xfree(name_dup);
        xfree(value_dup);
        return 0;
    }
    node->name = name_dup;
    node->value = value_dup;
    node->prev = list;
    node->next = 0;
    if (list != 0) {
        list->next = node;
    }
    return node;
}

/* Makes a full, separate copy of a list of web headers. Out: the copy, or 0 when memory ran out (the part copied is
   freed) or the list is empty.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpheader.c sceHTTPLibCloneHeaderList
struct sceHTTPHeaderList *sceHTTPLibCloneHeaderList(struct sceHTTPHeaderList *list) {
    struct sceHTTPHeaderList *newlist = 0;
    void *r;

    while (list != 0) {
        r = sceHTTPAddHeaderList(newlist, list->name, list->value);
        if (r == 0) {
            sceHTTPFreeHeaderList(newlist);
            return 0;
        }
        list = list->next;
        if (newlist == 0) {
            newlist = (struct sceHTTPHeaderList *)r;
        }
    }
    return newlist;
}

/* Joins one list of web headers onto the end of another. In: `list1`, `list2`; either may be 0. Out: the first entry
   of the joined list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpheader.c sceHTTPLibCatHeaderList
struct sceHTTPHeaderList *sceHTTPLibCatHeaderList(struct sceHTTPHeaderList *list1, struct sceHTTPHeaderList *list2) {
    struct sceHTTPHeaderList *ret;

    if (list1 == 0) {
        return list2;
    }
    if (list2 == 0) {
        return list1;
    }
    ret = list1;
    while (list1 != 0 && list1->next != 0) {
        list1 = list1->next;
    }
    list1->next = list2;
    list2->prev = list1;
    return ret;
}
