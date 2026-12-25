// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > helpers.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small helpers (method calls, null-checked getters, reference counts,
   feature flags). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

void R_locked_add(int *p, int amount, int type, const char *file, int line);
void ssl23_data_init(void);
void ssl2_data_init(void);
extern char D_0071F558[];       /* "./ssl/../ssl/ssl_sess.c" */
extern char SSLv23_data[];
extern char D_00718B60[];
extern int D_00719270;          /* SSL-C's feature word (named by its address for now): 1 Diffie-Hellman, 2 DSA,
                                   4 ciphers with no scrambling, 8 ciphers with no identity check */

typedef struct {
    unsigned char unk0[0x14];
    int (*fn14)();              /* 0x14 */
    int (*fn18)();              /* 0x18 */
} METHOD_TABLE;

typedef struct {
    METHOD_TABLE *meth;         /* 0x0 */
} METHOD_CTX;

typedef struct {
    unsigned char unk0[0x8];
    int count;                  /* 0x08 */
} CLEANUP_TARGET;

typedef struct {
    unsigned char unk0[0x98];
    int references;             /* 0x98 */
} SSL_SESSION;

/* what the name accessors below read */
typedef struct {
    void *unk0;
    void *entries;              /* 0x4 */
} X509_NAME;

typedef struct {
    void *unk0;
    void *object;               /* 0x4 */
    void *value;                /* 0x8 */
} X509_NAME_ENTRY;

/* Runs a working record's scrambling function on a piece of data.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_enc and tls1_enc.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int EVP_Cipher(METHOD_CTX *ctx, unsigned char *out, const unsigned char *in, unsigned int inl) {
    return ctx->meth->fn14(ctx, out, in, inl);
}

/* One step of OBJ_cleanup, which empties the table of names the program added to the library's list of object names
   (the numbers that name things in certificates). This middle pass counts, on each name, how many of the table's
   entries point at it, so the last pass frees each name only once.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); OBJ_cleanup passes it on to be
   called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void cleanup2(void **a) {
    ((CLEANUP_TARGET *)a[1])->count++;
}

/* Counts one more user of a session, with the library's lock held.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void SSL_SESSION_reference_inc(SSL_SESSION *s) {
    R_locked_add(&s->references, 1, 14, D_0071F558, 0x18F); /* lock 14: SSL_SESSION */
}

/* Gives the table of functions (see libraries/README.md) for "any version" connections (the link that tries SSL 3 or
   TLS and falls back to SSL 2), filled in on first use. The table is SSLv23_data.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSLv23_client_method.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *sslv23_base_method(void) {
    ssl23_data_init();
    return SSLv23_data;
}

/* Gives the table of functions (see libraries/README.md) for SSL 2 connections, filled in on first use. The table is
   still named by its address (D_00718B60).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSLv2_client_method.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *sslv2_base_method(void) {
    ssl2_data_init();
    return D_00718B60;
}

/* Switches optional parts of the library on, by their marks in the feature word: 1 Diffie-Hellman key agreement, 2
   DSA keys, 4 ciphers with no scrambling, 8 ciphers with no identity check (see libraries/README.md). Out: 1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_library_evp_setup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int SSL_feature_set(long f) {
    D_00719270 |= (int)f;
    return 1;
}

/* Switches optional parts of the library off, by their marks in the feature word (1 Diffie-Hellman, 2 DSA, 4 no
   scrambling, 8 no identity check). Out: 1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int SSL_feature_clear(long f) {
    D_00719270 &= ~(int)f;
    return 1;
}

/* Says whether optional parts of the library are on, from the feature word (1 Diffie-Hellman, 2 DSA, 4 no
   scrambling, 8 no identity check). Out: not 0 when any of the asked marks is set.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_CTX_new,
   SSL_EVP_PKEY_bits, SSL_EVP_PKEY_cmp_parameters and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int SSL_feature_test(long f) {
    return D_00719270 & (int)f;
}

/* Gives the list of parts of a certificate name; 0 for no name.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_NAME_get_entries(X509_NAME *name) {
    if (name == 0) {
        return 0;
    }
    return name->entries;
}

/* Gives which part of a name an entry is; 0 for no entry.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_NAME_ENTRY_get_object(X509_NAME_ENTRY *entry) {
    if (entry == 0) {
        return 0;
    }
    return entry->object;
}

/* Gives the text of one part of a name; 0 for no entry.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   X509_NAME_get_text_by_OBJ.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_NAME_ENTRY_get_data(X509_NAME_ENTRY *entry) {
    if (entry == 0) {
        return 0;
    }
    return entry->value;
}

/* Turns a byte that holds two decimal digits, one in each half (as the console's clock gives them), into the number.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link; called by
   verify_cert_expiration.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int bcd_to_int(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}

/* Turns a byte that holds two decimal digits, one in each half (0x25 is 25), into the number. A second copy of
   bcd_to_int, with the same machine code; it keeps its own name because bcd_to_int is already taken.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by sceGetTime.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int decode_packed_bcd_byte(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}
