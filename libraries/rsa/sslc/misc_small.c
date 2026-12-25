// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > misc_small.c */
/* NETHTTP.BIN: small functions of RSA SSL-C 2.1.0 and RCOM. Only the members used here are declared.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* A cipher suite of SSL-C. */
struct SslCipher {
    /* 0x00 */ int valid;
    /* 0x04 */ const char *name;
    /* 0x08 */ unsigned long id;
};

/* A public-key context of RCOM: its method comes first. */
struct PkCtx;

struct PkMeth {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ int (*decrypt)(struct PkCtx *, int op, void *, void *, void *, void *, void *, void *);
    /* 0x10 */ int (*get)(struct PkCtx *, int op, void *, void *, void *, void *);
};

struct PkCtx {
    /* 0x00 */ struct PkMeth *meth;
};

/* A BER item, as far as linking one under another goes. */
struct BerItem {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ unsigned long flags;
    /* 0x18 */ struct BerItem *parent;
    /* 0x1C */ struct BerItem *next;
    /* 0x20 */ struct BerItem *child;
};

/* Gives a cipher choice's code as sent on the line: its identity number with the top byte dropped (the last 24
   bits); -1 for no choice.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_get_id
long SSL_CIPHER_get_id(struct SslCipher *c) {
    if (c == 0) {
        return -1;
    }
    return c->id & 0xffffff;
}

/* Unscrambles data with a private key (the half of a key pair only its owner has), by calling the decrypt entry of
   the working record's set of methods with 2 as the first setting (what 2 picks is not shown here) and the six other
   values `a` to `f` passed on unchanged. Out: the method's answer.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by crypto_sslc_rsa_private_decrypt.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c PK_priv_dec
int PK_priv_dec(struct PkCtx *ctx, void *a, void *b, void *c, void *d, void *e, void *f) {
    return ctx->meth->decrypt(ctx, 2, a, b, c, d, e, f);
}

/* Fetches the public key from a working record, by calling the "get" entry of its set of methods with 8 as the first
   setting (what 8 picks is not shown here) and `a` to `d` passed on unchanged. Out: the method's answer.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by crypto_sslc_dh_key_exch_phase_1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int PK_get_pubkey(struct PkCtx *ctx, void *a, void *b, void *c, void *d) {
    return ctx->meth->get(ctx, 8, a, b, c, d);
}

/* Hangs one packed item under another as its first inner item. Only outer items with bit 34 or bit 37 of their flags
   set (0x2400000000, the kinds that hold items) can take one. Afterwards bit 51 of the outer item's flags is set
   (byte 6, value 8). Out: 0; 4 when the outer item is not of a kind that holds items.
   Name: from RSA's RCOM 1.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by op_asn1_encode.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_under.c BER_ITEMS_under
int BER_ITEMS_under(struct BerItem *item, struct BerItem *sub) {
    if (!(item->flags & 0x2400000000UL)) {
        return 4;
    }
    sub->parent = item;
    sub->next = item->child;
    item->child = sub;
    ((unsigned char *)&item->flags)[6] |= 8; /* match: a byte store into the flags */
    return 0;
}
