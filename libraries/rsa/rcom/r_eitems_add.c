// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitems_add.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_add.c).
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* R_EITEMS_add: builds the item on the stack and adds it, bit 0x8 of the flags removed.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0/r_eitems_add.c R_EITEMS_add
int R_EITEMS_add(void *eitems, int key1, int key2, int type, int data, int length, int flags) {
    R_EITEM desc;

    desc.key1 = key1;
    desc.key2 = key2;
    desc.flags = flags & ~8;
    desc.length = length;
    desc.data = (unsigned char *)data;
    desc.type = type;

    return R_EITEMS_add_item(eitems, &desc, flags & ~8);
}
