// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_cmp_tag.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_cmp_tag.c). BER_ITEM_cmp_tag: checks the tag, the
   class and the constructed bit of a BER item (7 on a mismatch).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Checks that a packed item is of the wanted kind. (Certificates and keys travel in a standard packing called BER or
   DER: a tree of items, each with a kind number, a length and contents.) Out: 0 when it is; 7 when the kind number
   differs, the item is not of the universal class, or it is a container when it should not be (or the reverse).
   The numbers: flags 0xc0 are the class bits (0: universal, the standard kinds); flag 0x20 marks a container; kinds
   16 (a sequence) and 17 (a set) are the containers.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_ITEM_get_long calls it,
   while the online security code reads certificates and keys as the game connects online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_cmp_tag.c BER_ITEM_cmp_tag
int BER_ITEM_cmp_tag(BER_ITEM *item, int wantedTag) {
    int constructedExpected;
    int constructedActual;

    if (item->tag != wantedTag) {
        return 7;
    }
    if (item->flags & 0xc0) {
        return 7;
    }
    constructedExpected = (item->tag == 16 || item->tag == 17) ? 1 : 0;
    constructedActual = ((item->flags & 0x20) != 0);
    return (constructedExpected != constructedActual) ? 7 : 0;
}
