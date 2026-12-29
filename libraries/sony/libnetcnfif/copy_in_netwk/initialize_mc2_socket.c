// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > initialize_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC828.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
#include "sdk/libnetcnfif.h"
extern void* memset(void* s, int c, unsigned int n);

/* Clears the settings library's record of its memory card connection (include/sdk/libnetcnfif.h): no connection, no
   users. It runs when the card service starts and when the last user lets go.
   Name: from Syphon Filter's decomp. */
// src: SYPHON src/lib/func_002BC828.c initialize_mc2_socket
void initialize_mc2_socket(void) {
    NetcnfifCardLink* s = &netcnfif_card_link;
    /* Zero all 0x28 (40) bytes of the record, then mark "no users" and "no port of its own" (-1). */
    memset(s, 0, sizeof(NetcnfifCardLink));
    s->users = 0;
    s->port = -1;
}
