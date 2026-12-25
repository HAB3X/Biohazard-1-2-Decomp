// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9E9E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_create.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E9E0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o);

/* Makes a name record from a number, packed bytes, a short name and a long name: it builds a stand-in record from
   them and gives back a full copy (OBJ_dup), so the caller's own texts and bytes are not kept. Out: the copy, or
   nothing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9E9E0.c func_00B9E9E0
ASN1_OBJECT *ASN1_OBJECT_create(int nid, unsigned char *data, int len, char *sn, char *ln) {
    ASN1_OBJECT o;
    o.sn = sn;
    o.ln = ln;
    o.data = data;
    o.nid = nid;
    o.length = len;
    o.flags = (0x01 | 0x04) | 0x08;
    return OBJ_dup(&o);
}
