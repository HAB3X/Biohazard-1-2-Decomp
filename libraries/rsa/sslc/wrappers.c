// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > wrappers.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: one-call wrappers and small helpers (ASN.1, BIO, EVP, OBJ, X509,
   stacks). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these functions
   read.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

const char *OBJ_nid2sn(int n);
int OBJ_obj2nid(void *o);
long ASN1_INTEGER_get(void *a);
void *X509_get_pubkey(void *x);
int EVP_PKEY_bits(void *pkey);
int des_set_key(void *key, void *schedule);

typedef struct {
    int num;                    /* 0x0 */
    char **data;                /* 0x4 */
} STACK;

typedef struct {
    void *unk0;
    STACK *entries;             /* 0x4 */
} X509_NAME;

int X509v3_get_ext_count(STACK *sk);

typedef struct {
    unsigned char unk0[0x24];
    STACK *extensions;          /* 0x24 */
} X509_CINF;

typedef struct {
    void *unk0;
    X509_CINF *cert_info;       /* 0x4 */
} X509;

void *EVP_OBJ_get_cipherbyname(const char *name);
void *EVP_OBJ_get_digestbyname(const char *name);

/* Finds a fingerprint method by its number.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   EVP_OBJ_get_digestbyobj.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *EVP_OBJ_get_digestbynid(int n) {
    return EVP_OBJ_get_digestbyname(OBJ_nid2sn(n));
}

/* Finds a scrambling method by its number.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   EVP_OBJ_get_cipherbyobj.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *EVP_OBJ_get_cipherbynid(int n) {
    return EVP_OBJ_get_cipherbyname(OBJ_nid2sn(n));
}

/* Finds a fingerprint method from a packed method name.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ASN1_verify.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *EVP_OBJ_get_digestbyobj(void *o) {
    return EVP_OBJ_get_digestbynid(OBJ_obj2nid(o));
}

/* Finds a scrambling method from a packed method name.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *EVP_OBJ_get_cipherbyobj(void *o) {
    return EVP_OBJ_get_cipherbynid(OBJ_obj2nid(o));
}

/* Counts a certificate's extras.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by print_cert_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int X509_get_ext_count(X509 *x) {
    return X509v3_get_ext_count(x->cert_info->extensions);
}

/* Gives a certificate's format version number (0 for version 1, 2 for version 3).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by print_cert_info;
   SSLCERT_normal_setup passes it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long X509_get_version(X509 *x) {
    return ASN1_INTEGER_get(*(void **)x->cert_info);
}

/* Gives the strength in bits of a certificate's public key.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by print_cert_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int X509_get_pubkey_bits(X509 *x) {
    return EVP_PKEY_bits(X509_get_pubkey(x));
}

/* Prepares a DES key for use: turns the 8-byte key into the 16 round keys DES works with (DES scrambles data
   in 8-byte blocks; see libraries/README.md). Another name for des_set_key.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int des_key_sched(void *key, void *schedule) {
    return des_set_key(key, schedule);
}

/* Counts the parts of a certificate name; 0 for no name.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by print_name_info;
   SSLCERT_normal_setup passes it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int X509_NAME_get_entry_count(X509_NAME *name) {
    if (name == 0) {
        return 0;
    }
    return name->entries->num;
}
