// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto_bridge.c */
/* NETHTTP.BIN: RSA's SSL-C, the layer that runs the RCOM crypto component's digests, ciphers and public keys behind
   one context type. Names from the game's symbol lists. Structs and members are named by what the code does with
   them; no header of this layer exists in any source this decomp may use.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - keyed fingerprint (HMAC): a fingerprint mixed with a secret key, so only key holders can make it.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - starting value (IV): extra bytes mixed into the first block, so the same message scrambles differently each time.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#define ERR_FAILED 0x2711
#define ERR_NO_MEMORY 0x2715
#define ERR_NO_ITEM 0x2718
#define ERR_BAD_ITEM 0x271B
#define ERR_NO_PARAMS 0x2721
#define ERR_NO_CTX 0x2722
#define ERR_BAD_KEY_LENGTH 0x2726

typedef struct {
    unsigned int len;           /* 0x00 */
    unsigned char *data;        /* 0x04 */
} KeyItem;

typedef struct {
    char unk00[0x10];
    int unk10;                  /* 0x10 must be 1 for an RSA key */
} ParamValue;

typedef struct {
    char unk00[0x20];
    void *(*get)(void);         /* 0x20 returns the algorithm (an EVP_MD or an EVP_CIPHER) */
} CryptoMethod;

typedef struct {
    int nid;                    /* 0x00 */
    int block_size;             /* 0x04 */
    int key_len;                /* 0x08 */
    int iv_len;                 /* 0x0C */
} Cipher;

typedef struct {
    Cipher *cipher;             /* 0x00 */
    char unk04[0x7C];
    int key_len;                /* 0x80 */
    char unk84[4];
    char unk88[8];              /* 0x88 */
} CipherCtx;

/* An HMAC context, whose first two words also serve a plain digest. */
typedef struct {
    void *md;                   /* 0x00 */
    void *md_ctx;               /* 0x04 */
} DigestCtx;

typedef struct {
    char unk00[4];
    CryptoMethod *method;       /* 0x04 */
    char unk08[0xC];
    int type;                   /* 0x14 3: HMAC */
    char unk18[4];
    void *data;                 /* 0x1C a DigestCtx, a CipherCtx or a public key context */
} CryptoCtx;

int EVP_DigestInit(void *md_ctx, void *md);

int HMAC_Init(void *ctx, void *key, int len, void *md);

void *HMAC_new(void);

void HMAC_free(void *ctx);

CipherCtx *EVP_CIPHER_CTX_new(void);

void EVP_CIPHER_CTX_free(void *ctx);

int EVP_CIPHER_CTX_init(void *ctx);

void *R_rand_get_default(void);

int R_EITEMS_add(void *items, int a, int b, int c, void *value, int d, int e);

int R_EITEMS_find_item(void *items, int a, int b, void **c, ParamValue **value, int d);

void *PK_METH_rsa_pkcs1(void);

int PK_CTX_set(void *ctx, void *method, void *items, int a, int b);

int PK_phase1(void *ctx, int a);

int PK_phase2(void *ctx, unsigned char *out, unsigned int *out_len, unsigned int max, unsigned char *peer,
              unsigned int peer_len, int a);

int PK_get_info(void *ctx, int what, int a, unsigned int *value);

int PK_get_pubkey(void *ctx, unsigned char *out, unsigned int *out_len, unsigned int max, int a);

/* Starts a fingerprint sum on a working record. When the record's kind is 3 (a keyed fingerprint, HMAC) it starts the
   keyed sum too: with the key when one is given, else with no key; a key over 64 bytes is refused. A key given for
   any other kind is not used. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_digest_init(CryptoCtx *ctx, KeyItem *key) {
    int ret = 0;
    int len;
    void *data;

    if (EVP_DigestInit(((DigestCtx *)ctx->data)->md_ctx, ((DigestCtx *)ctx->data)->md) == 0) {
        ret = ERR_FAILED;
    } else if (ctx->type == 3) {
        data = 0;
        len = 0;
        if (key != 0) {
            len = key->len;
            if (key->len > 0x40) {
                ret = ERR_BAD_KEY_LENGTH;
                goto end;
            }
            data = key->data;
        }
        ret = 0;
        if (HMAC_Init(ctx->data, data, len, ((DigestCtx *)ctx->data)->md) == 0) {
            ret = ERR_FAILED;
        }
    }
end:
    return ret;
}

/* First half of a Diffie-Hellman key agreement: makes this side's secret and writes out the public number to send.
   The full length is the key work area's answer to question 0x103 (the length in bytes of the key's prime); a
   shorter number is moved to the end and the front filled with zeros up to that length. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_dh_key_exch_phase_1(CryptoCtx *ctx, unsigned char *out, unsigned int *out_len) {
    unsigned int need;
    int ret;
    int i;
    int j;
    int pad;

    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
    } else {
        ret = PK_phase1(ctx->data, 0);
        if (ret == 0) {
            ret = PK_get_info(ctx->data, 0x103, 0, &need);
            if (ret == 0) {
                ret = PK_get_pubkey(ctx->data, out, out_len, need, 0);
                if (ret == 0) {
                    if (*out_len < need) {
                        /* pad the key with leading zeros up to the full length */
                        pad = need - *out_len;
                        for (i = need - 1, j = *out_len - 1; i >= pad; i--, j--) {
                            out[i] = out[j];
                        }
                        for (; i >= 0; i--) {
                            out[i] = 0;
                        }
                        *out_len = need;
                    } else {
                        ret = need < *out_len ? ERR_FAILED : 0;
                    }
                }
            }
        }
    }
    return ret;
}

/* Second half of a Diffie-Hellman key agreement: works out the shared secret from the other side's public number
   (`peer`, `len` bytes). A public number that is not exactly the full length (question 0x103, as in phase 1) is
   refused. A shorter secret is filled with leading zeros up to the full length. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_dh_key_exch_phase_2(CryptoCtx *ctx, unsigned char *peer, unsigned int len, unsigned char *out,
                                    unsigned int *out_len) {
    unsigned int need;
    int ret;
    int i;
    int j;
    int pad;

    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
    } else {
        ret = PK_get_info(ctx->data, 0x103, 0, &need);
        if (ret == 0) {
            if (need != len) {
                ret = ERR_FAILED;
            } else {
                ret = PK_phase2(ctx->data, out, out_len, len, peer, len, 0);
                if (ret != 0) {
                    ret = ERR_FAILED;
                } else if (*out_len < need) {
                    pad = len - *out_len;
                    for (i = len - 1, j = *out_len - 1; i >= pad; i--, j--) {
                        out[i] = out[j];
                    }
                    for (; i >= 0; i--) {
                        out[i] = 0;
                    }
                    *out_len = len;
                } else {
                    ret = need < *out_len ? ERR_FAILED : 0;
                }
            }
        }
    }
    return ret;
}

/* Gets RSA public-key scrambling ready on a working record. It adds the library's default random-number source to
   the given settings (`params`), finds the key among them (setting 0x1001), refuses a key whose kind mark (unk10) is
   not 1, and hands the settings to the RSA method that uses the standard filling (PKCS #1, the RSA rules' way of
   padding a short block to the key's length). Out: 0, or an error number when the settings, the record or the key
   are missing or wrong.
   The four RSA set-up functions here (public scrambling, public unscrambling, private scrambling, private
   unscrambling) are the same code; which step the record then does is decided by which of them the library calls.
   Code: failures leave through one `end` label while success returns at once; written any other way the code comes
   out two instructions shorter than the game's.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_rsa_public_encrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

/* Gets RSA public-key unscrambling ready on a working record (the step that checks a signature): the same code as
   crypto_sslc_rsa_public_encrypt_init above, which says each step.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_rsa_public_decrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

/* Gets RSA private-key scrambling ready on a working record (the step that signs): the same code as
   crypto_sslc_rsa_public_encrypt_init above, which says each step.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_rsa_private_encrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

/* Gets RSA private-key unscrambling ready on a working record (the step that reads what was scrambled with the public
   key): the same code as crypto_sslc_rsa_public_encrypt_init above, which says each step.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_rsa_private_decrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

int crypto_sslc_cipher_ctx_init(CryptoCtx *ctx);

/* Makes the scrambling working record for triple DES (DES three times, with three keys): a 24-byte key and an 8-byte
   starting value. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_3des_ctx_init(CryptoCtx *ctx) {
    int ret = crypto_sslc_cipher_ctx_init(ctx);

    if (ret == 0) {
        ((CipherCtx *)ctx->data)->cipher->key_len = 0x18;
        ((CipherCtx *)ctx->data)->key_len = 0x18;
        ((CipherCtx *)ctx->data)->cipher->iv_len = 8;
    }
    return ret;
}

/* Makes a fresh scrambling working record, freeing any older one, and ties it to the method its owner names. Out: 0,
   or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_cipher_ctx_init(CryptoCtx *ctx) {
    if (ctx->data != 0) {
        EVP_CIPHER_CTX_free(ctx->data);
        ctx->data = 0;
    }
    ctx->data = EVP_CIPHER_CTX_new();
    if (ctx->data == 0) {
        return ERR_NO_MEMORY;
    }
    if ((((CipherCtx *)ctx->data)->cipher = ctx->method->get()) == 0) {
        return ERR_FAILED;
    }
    return EVP_CIPHER_CTX_init(ctx->data) ? 0 : ERR_FAILED;
}

/* Answers a question about a scrambling working record: 1, the method's key length; 5, the record's own key length;
   6, the starting value's length; 0xA (10), the block size (lengths in bytes); 8, the record's 8 stored bytes (copied
   out). Out: 0, or an error number for any other question.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_cipher_get_info(CryptoCtx *ctx, int id, void *out) {
    int ret = 0;

    if (id == 1) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->key_len;
    } else if (id == 5) {
        *(int *)out = ((CipherCtx *)ctx->data)->key_len;
    } else if (id == 6) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->iv_len;
    } else if (id == 0xA) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->block_size;
    } else if (id == 8) {
        memcpy(out, ((CipherCtx *)ctx->data)->unk88, 8);
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

/* Changes a setting of a scrambling working record, by the same numbers as crypto_sslc_cipher_get_info: 1 the
   method's key length, 5 the record's own key length, 6 the starting value's length, 0xA (10) the block size, 8 the
   record's 8 stored bytes. Out: 0, or an error number for any other setting.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_cipher_set_info(CryptoCtx *ctx, int id, void *in) {
    int ret = 0;

    if (id == 1) {
        ((CipherCtx *)ctx->data)->cipher->key_len = *(int *)in;
    } else if (id == 5) {
        ((CipherCtx *)ctx->data)->key_len = *(int *)in;
    } else if (id == 6) {
        ((CipherCtx *)ctx->data)->cipher->iv_len = *(int *)in;
    } else if (id == 0xA) {
        ((CipherCtx *)ctx->data)->cipher->block_size = *(int *)in;
    } else if (id == 8) {
        memcpy(((CipherCtx *)ctx->data)->unk88, in, 8);
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

/* Makes the scrambling working record for single DES: an 8-byte key and an 8-byte starting value. Out: 0, or an error
   number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_des_ctx_init(CryptoCtx *ctx) {
    int ret = crypto_sslc_cipher_ctx_init(ctx);

    if (ret == 0) {
        ((CipherCtx *)ctx->data)->cipher->key_len = 8;
        ((CipherCtx *)ctx->data)->key_len = 8;
        ((CipherCtx *)ctx->data)->cipher->iv_len = 8;
    }
    return ret;
}

/* Makes a fresh fingerprint working record, freeing any older one, and ties it to the method its owner names. The
   record is a keyed-fingerprint (HMAC) one, so it serves plain and keyed sums alike. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_digest_ctx_init(CryptoCtx *ctx) {
    int ret;

    if (ctx->data != 0) {
        HMAC_free(ctx->data);
        ctx->data = 0;
    }
    ctx->data = HMAC_new();
    if (ctx->data == 0) {
        ret = ERR_NO_MEMORY;
    } else {
        ret = (((DigestCtx *)ctx->data)->md = ctx->method->get()) ? 0 : ERR_FAILED;
    }
    return ret;
}

/* Answers questions about the "no scrambling" method, by the numbers of crypto_sslc_cipher_get_info: 1, 5, 6, 7 and
   8 (key lengths, starting value, stored bytes) are all answered 0. Out: 0, or an error number for an unknown
   question.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_null_cipher_get_info(CryptoCtx *ctx, int id, int *out) {
    int ret = 0;

    if (id == 1 || id == 5 || id == 6 || id == 8 || id == 7) {
        *out = 0;
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

/* Accepts settings 1, 5, 6, 7 and 8 (see crypto_sslc_cipher_set_info) for the "no scrambling" method and does nothing
   with them. Out: 0, or an error number for any other.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_null_cipher_set_info(CryptoCtx *ctx, int id) {
    int ret = 0;

    if (id != 1 && id != 5 && id != 6 && id != 8 && id != 7) {
        ret = ERR_NO_CTX;
    }
    return ret;
}

/* Answers question 1 about the "no key agreement" method with 0. Out: 0, or an error number for any other
   question.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_null_key_exch_get_info(CryptoCtx *ctx, int id, int *out) {
    int ret = 0;

    if (id == 1) {
        *out = 0;
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}
