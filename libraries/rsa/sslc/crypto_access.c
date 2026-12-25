// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small crypto functions (EVP, HMAC, R_ time/thread hooks, method
   tables). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these functions
   read.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - keyed fingerprint (HMAC): a fingerprint mixed with a secret key, so only key holders can make it.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    int type;                   /* 0x0 */
    int block_size;             /* 0x4 */
    int size;                   /* 0x8 */
} EVP_METH;

typedef struct {
    EVP_METH *meth;             /* 0x00 */
    unsigned char unk4[0x2C - 0x4];
    unsigned char iv[0x74 - 0x2C];  /* 0x2C */
    int unk74;                  /* 0x74 */
    int unk78;                  /* 0x78 */
    unsigned char unk7C[0x80 - 0x7C];
    int key_len;                /* 0x80 */
    unsigned char unk84[0x88 - 0x84];
    long ex_long;               /* 0x88 */
} EVP_CTX;

typedef struct {
    unsigned char unk0[0xC8];
    int (*function)();          /* 0xC8 */
} OP_CTX;

typedef struct {
    void *head[144];
    unsigned long des_sptrans[8][64];
    unsigned int tail[6];
} CommonGlobalData;

extern CommonGlobalData D_00715528;

/* the common globals */
extern char D_00718528[];

/* DH's PK method */
extern void *time_func;

/* Gives where the library's shared settings block is (one area of settings every part of the library reads; its
   members are not yet named). Out: its address.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *get_common_global(void) {
    return &D_00715528;
}

/* A placeholder for a key-agreement method (a way for two sides to agree a shared secret; this one is the elliptic
   curve kind) that this build leaves out: does nothing. Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_ecdh_key_exch_init(void) {
    return 0;
}

/* Answers a request to change a setting of the Diffie-Hellman method: setting 1 is accepted and nothing else. Out:
   0, or 0x2722 (10018), the library's "not supported" error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_dh_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

/* Answers a request to change a setting of the "no key agreement" method: setting 1 is accepted and nothing else.
   Out: 0, or 0x2722 (10018), the library's "not supported" error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int crypto_sslc_null_key_exch_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

/* A placeholder for asking the user for a password: does nothing. Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int passwd_read_pw(void) {
    return 0;
}

/* Sets the key length in bytes a scrambling working record will use (for methods whose key length can vary).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void EVP_CIPHER_CTX_set_key_length(EVP_CTX *ctx, int len) {
    ctx->key_len = len;
}

/* Gives the spare number a scrambling working record keeps for its method (a value the method may use as it likes;
   RC2 keeps its key strength in bits there).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long EVP_CIPHER_CTX_ex_long(EVP_CTX *ctx) {
    return ctx->ex_long;
}

/* Sets the spare number a scrambling working record keeps for its method (see EVP_CIPHER_CTX_ex_long).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void EVP_CIPHER_CTX_set_ex_long(EVP_CTX *ctx, long v) {
    ctx->ex_long = v;
}

/* Sets the function a script-running record calls. (RSA's part of the library reads and checks packed items by
   running small built-in scripts, lists of numbered instructions; a script-running record runs one.) Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int OP_CTX_set_function(OP_CTX *ctx, int (*f)()) {
    ctx->function = f;
    return 0;
}

/* The step for an unknown script instruction (see OP_CTX_set_function). Out: 2, the "bad instruction" answer.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int op_undef(void) {
    return 2;
}

/* Gives the function table for Diffie-Hellman keys (the functions that do the key sums). Out: the table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *PK_METH_dh(void) {
    return D_00718528;
}

/* Gives the function the library reads the clock with.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *R_time_get_func(void) {
    return time_func;
}

#ifdef VERSION_F2
#define D_007154A0 D_007044A0
#define D_007154B0 D_007044B0
#define D_007154C0 D_007044C0
#define D_007154D0 D_007044D0
#define D_007154E0 D_007044E0
#define D_007154F0 D_007044F0
#define D_00715500 D_00704500
#define D_00715508 D_00704508
#define D_00715518 D_00704518
#endif
extern int D_007154A0[];
extern int D_007154B0[];
extern int D_007154C0[];
extern int D_007154D0[];
extern int D_007154E0[];
extern int D_007154F0[];
extern int D_00715500[];
extern int D_00715508[];
extern int D_00715518[];
extern int BN_ME_METH_word[];
int EVP_des_cbc();
int EVP_des_ede3_cbc();
int EVP_md5_digest();
int EVP_sha1_digest();
int crypto_sslc_3des_ctx_init();
int crypto_sslc_cipher_ctx_final();
int crypto_sslc_cipher_get_info();
int crypto_sslc_cipher_set_info();
int crypto_sslc_des_ctx_init();
int crypto_sslc_dh_ctx_final();
int crypto_sslc_dh_ctx_init();
int crypto_sslc_dh_get_info();
int crypto_sslc_digest_ctx_final();
int crypto_sslc_digest_ctx_init();
int crypto_sslc_digest_get_info();
int crypto_sslc_digest_set_info();
int crypto_sslc_ecdh_ctx_final();
int crypto_sslc_ecdh_ctx_init();
int crypto_sslc_ecdh_get_info();
int crypto_sslc_ecdh_set_info();
int crypto_sslc_null_cipher_ctx_final();
int crypto_sslc_null_cipher_ctx_init();
int crypto_sslc_null_cipher_get_info();
int crypto_sslc_null_cipher_set_info();
int crypto_sslc_null_key_exch_ctx_final();
int crypto_sslc_null_key_exch_ctx_init();
int crypto_sslc_null_key_exch_get_info();
int crypto_sslc_random_ctx_final();
int crypto_sslc_random_ctx_init();
int crypto_sslc_random_get_info();
int crypto_sslc_random_set_info();
int crypto_sslc_rsa_ctx_final();
int crypto_sslc_rsa_ctx_init();
int crypto_sslc_rsa_get_info();
int crypto_sslc_rsa_set_info();

CommonGlobalData D_00715528 = {
    {
        0, 0, 0, (void *)BN_ME_METH_word,
        0, 0, (void *)"0123456789ABCDEF", 0,
        0, 0, 0, 0,
        0, 0, 0, (void *)"DES_CBC",
        (void *)0x0000000C, (void *)crypto_sslc_des_ctx_init,
        (void *)crypto_sslc_cipher_ctx_final, (void *)crypto_sslc_cipher_get_info,
        (void *)crypto_sslc_cipher_set_info, (void *)D_007154A0, 0, (void *)EVP_des_cbc,
        (void *)"3DES_CBC_EDE", (void *)0x0000000D,
        (void *)crypto_sslc_3des_ctx_init, (void *)crypto_sslc_cipher_ctx_final,
        (void *)crypto_sslc_cipher_get_info, (void *)crypto_sslc_cipher_set_info, (void *)D_007154A0, 0,
        (void *)EVP_des_ede3_cbc, (void *)"MD5", (void *)0x00000016, (void *)crypto_sslc_digest_ctx_init,
        (void *)crypto_sslc_digest_ctx_final, (void *)crypto_sslc_digest_get_info,
        (void *)crypto_sslc_digest_set_info, (void *)D_007154B0,
        0, (void *)EVP_md5_digest, (void *)"SHA1", (void *)0x00000015,
        (void *)crypto_sslc_digest_ctx_init, (void *)crypto_sslc_digest_ctx_final,
        (void *)crypto_sslc_digest_get_info, (void *)crypto_sslc_digest_set_info,
        (void *)D_007154B0, 0, (void *)EVP_sha1_digest, (void *)"DH",
        (void *)0x00000001, (void *)crypto_sslc_dh_ctx_init,
        (void *)crypto_sslc_dh_ctx_final, (void *)crypto_sslc_dh_get_info,
        (void *)crypto_sslc_dh_set_info, (void *)D_007154C0, (void *)0x00000002, 0,
        (void *)"ECDH", (void *)0x00000002, (void *)crypto_sslc_ecdh_ctx_init, (void *)crypto_sslc_ecdh_ctx_final,
        (void *)crypto_sslc_ecdh_get_info, (void *)crypto_sslc_ecdh_set_info, (void *)D_007154D0, (void *)0x00000002,
        0, (void *)"RSA (PUBLIC)", (void *)0x00000003, (void *)crypto_sslc_rsa_ctx_init,
        (void *)crypto_sslc_rsa_ctx_final, (void *)crypto_sslc_rsa_get_info,
        (void *)crypto_sslc_rsa_set_info, (void *)D_00715508,
        (void *)0x00000001, 0, (void *)"RSA (PRIVATE)", (void *)0x00000004,
        (void *)crypto_sslc_rsa_ctx_init, (void *)crypto_sslc_rsa_ctx_final,
        (void *)crypto_sslc_rsa_get_info, (void *)crypto_sslc_rsa_set_info,
        (void *)D_00715518, (void *)0x00000001, 0, (void *)"NULL Cipher",
        (void *)0x0000000A, (void *)crypto_sslc_null_cipher_ctx_init,
        (void *)crypto_sslc_null_cipher_ctx_final, (void *)crypto_sslc_null_cipher_get_info,
        (void *)crypto_sslc_null_cipher_set_info, (void *)D_007154E0, 0, 0,
        (void *)"NULL Key Exchange", 0,
        (void *)crypto_sslc_null_key_exch_ctx_init, (void *)crypto_sslc_null_key_exch_ctx_final,
        (void *)crypto_sslc_null_key_exch_get_info, (void *)crypto_sslc_null_key_exch_set_info, (void *)D_007154F0, 0,
        0, (void *)"RANDOM MD", (void *)0x0000001F, (void *)crypto_sslc_random_ctx_init,
        (void *)crypto_sslc_random_ctx_final, (void *)crypto_sslc_random_get_info,
        (void *)crypto_sslc_random_set_info, (void *)D_00715500,
        0, 0, 0, (void *)0x0000001F,
        (void *)0x0000003B, (void *)0x0000005A, (void *)0x00000078, (void *)0x00000097,
        (void *)0x000000B5, (void *)0x000000D4, (void *)0x000000F3, (void *)0x00000111,
        (void *)0x00000130, (void *)0x0000014E, (void *)0x0000016D, 0,
        (void *)0x0000001F, (void *)0x0000003C, (void *)0x0000005B, (void *)0x00000079,
        (void *)0x00000098, (void *)0x000000B6, (void *)0x000000D5, (void *)0x000000F4,
        (void *)0x00000112, (void *)0x00000131, (void *)0x0000014F, (void *)0x0000016E,
        0, 0, 0, 0,
    },
    {
        {
            0x02080800UL, 0x00080000UL, 0x02000002UL, 0x02080802UL,
            0x02000000UL, 0x00080802UL, 0x00080002UL, 0x02000002UL,
            0x00080802UL, 0x02080800UL, 0x02080000UL, 0x00000802UL,
            0x02000802UL, 0x02000000UL, 0x00000000UL, 0x00080002UL,
            0x00080000UL, 0x00000002UL, 0x02000800UL, 0x00080800UL,
            0x02080802UL, 0x02080000UL, 0x00000802UL, 0x02000800UL,
            0x00000002UL, 0x00000800UL, 0x00080800UL, 0x02080002UL,
            0x00000800UL, 0x02000802UL, 0x02080002UL, 0x00000000UL,
            0x00000000UL, 0x02080802UL, 0x02000800UL, 0x00080002UL,
            0x02080800UL, 0x00080000UL, 0x00000802UL, 0x02000800UL,
            0x02080002UL, 0x00000800UL, 0x00080800UL, 0x02000002UL,
            0x00080802UL, 0x00000002UL, 0x02000002UL, 0x02080000UL,
            0x02080802UL, 0x00080800UL, 0x02080000UL, 0x02000802UL,
            0x02000000UL, 0x00000802UL, 0x00080002UL, 0x00000000UL,
            0x00080000UL, 0x02000000UL, 0x02000802UL, 0x02080800UL,
            0x00000002UL, 0x02080002UL, 0x00000800UL, 0x00080802UL,
        },
        {
            0x40108010UL, 0x00000000UL, 0x00108000UL, 0x40100000UL,
            0x40000010UL, 0x00008010UL, 0x40008000UL, 0x00108000UL,
            0x00008000UL, 0x40100010UL, 0x00000010UL, 0x40008000UL,
            0x00100010UL, 0x40108000UL, 0x40100000UL, 0x00000010UL,
            0x00100000UL, 0x40008010UL, 0x40100010UL, 0x00008000UL,
            0x00108010UL, 0x40000000UL, 0x00000000UL, 0x00100010UL,
            0x40008010UL, 0x00108010UL, 0x40108000UL, 0x40000010UL,
            0x40000000UL, 0x00100000UL, 0x00008010UL, 0x40108010UL,
            0x00100010UL, 0x40108000UL, 0x40008000UL, 0x00108010UL,
            0x40108010UL, 0x00100010UL, 0x40000010UL, 0x00000000UL,
            0x40000000UL, 0x00008010UL, 0x00100000UL, 0x40100010UL,
            0x00008000UL, 0x40000000UL, 0x00108010UL, 0x40008010UL,
            0x40108000UL, 0x00008000UL, 0x00000000UL, 0x40000010UL,
            0x00000010UL, 0x40108010UL, 0x00108000UL, 0x40100000UL,
            0x40100010UL, 0x00100000UL, 0x00008010UL, 0x40008000UL,
            0x40008010UL, 0x00000010UL, 0x40100000UL, 0x00108000UL,
        },
        {
            0x04000001UL, 0x04040100UL, 0x00000100UL, 0x04000101UL,
            0x00040001UL, 0x04000000UL, 0x04000101UL, 0x00040100UL,
            0x04000100UL, 0x00040000UL, 0x04040000UL, 0x00000001UL,
            0x04040101UL, 0x00000101UL, 0x00000001UL, 0x04040001UL,
            0x00000000UL, 0x00040001UL, 0x04040100UL, 0x00000100UL,
            0x00000101UL, 0x04040101UL, 0x00040000UL, 0x04000001UL,
            0x04040001UL, 0x04000100UL, 0x00040101UL, 0x04040000UL,
            0x00040100UL, 0x00000000UL, 0x04000000UL, 0x00040101UL,
            0x04040100UL, 0x00000100UL, 0x00000001UL, 0x00040000UL,
            0x00000101UL, 0x00040001UL, 0x04040000UL, 0x04000101UL,
            0x00000000UL, 0x04040100UL, 0x00040100UL, 0x04040001UL,
            0x00040001UL, 0x04000000UL, 0x04040101UL, 0x00000001UL,
            0x00040101UL, 0x04000001UL, 0x04000000UL, 0x04040101UL,
            0x00040000UL, 0x04000100UL, 0x04000101UL, 0x00040100UL,
            0x04000100UL, 0x00000000UL, 0x04040001UL, 0x00000101UL,
            0x04000001UL, 0x00040101UL, 0x00000100UL, 0x04040000UL,
        },
        {
            0x00401008UL, 0x10001000UL, 0x00000008UL, 0x10401008UL,
            0x00000000UL, 0x10400000UL, 0x10001008UL, 0x00400008UL,
            0x10401000UL, 0x10000008UL, 0x10000000UL, 0x00001008UL,
            0x10000008UL, 0x00401008UL, 0x00400000UL, 0x10000000UL,
            0x10400008UL, 0x00401000UL, 0x00001000UL, 0x00000008UL,
            0x00401000UL, 0x10001008UL, 0x10400000UL, 0x00001000UL,
            0x00001008UL, 0x00000000UL, 0x00400008UL, 0x10401000UL,
            0x10001000UL, 0x10400008UL, 0x10401008UL, 0x00400000UL,
            0x10400008UL, 0x00001008UL, 0x00400000UL, 0x10000008UL,
            0x00401000UL, 0x10001000UL, 0x00000008UL, 0x10400000UL,
            0x10001008UL, 0x00000000UL, 0x00001000UL, 0x00400008UL,
            0x00000000UL, 0x10400008UL, 0x10401000UL, 0x00001000UL,
            0x10000000UL, 0x10401008UL, 0x00401008UL, 0x00400000UL,
            0x10401008UL, 0x00000008UL, 0x10001000UL, 0x00401008UL,
            0x00400008UL, 0x00401000UL, 0x10400000UL, 0x10001008UL,
            0x00001008UL, 0x10000000UL, 0x10000008UL, 0x10401000UL,
        },
        {
            0x08000000UL, 0x00010000UL, 0x00000400UL, 0x08010420UL,
            0x08010020UL, 0x08000400UL, 0x00010420UL, 0x08010000UL,
            0x00010000UL, 0x00000020UL, 0x08000020UL, 0x00010400UL,
            0x08000420UL, 0x08010020UL, 0x08010400UL, 0x00000000UL,
            0x00010400UL, 0x08000000UL, 0x00010020UL, 0x00000420UL,
            0x08000400UL, 0x00010420UL, 0x00000000UL, 0x08000020UL,
            0x00000020UL, 0x08000420UL, 0x08010420UL, 0x00010020UL,
            0x08010000UL, 0x00000400UL, 0x00000420UL, 0x08010400UL,
            0x08010400UL, 0x08000420UL, 0x00010020UL, 0x08010000UL,
            0x00010000UL, 0x00000020UL, 0x08000020UL, 0x08000400UL,
            0x08000000UL, 0x00010400UL, 0x08010420UL, 0x00000000UL,
            0x00010420UL, 0x08000000UL, 0x00000400UL, 0x00010020UL,
            0x08000420UL, 0x00000400UL, 0x00000000UL, 0x08010420UL,
            0x08010020UL, 0x08010400UL, 0x00000420UL, 0x00010000UL,
            0x00010400UL, 0x08010020UL, 0x08000400UL, 0x00000420UL,
            0x00000020UL, 0x00010420UL, 0x08010000UL, 0x08000020UL,
        },
        {
            0x80000040UL, 0x00200040UL, 0x00000000UL, 0x80202000UL,
            0x00200040UL, 0x00002000UL, 0x80002040UL, 0x00200000UL,
            0x00002040UL, 0x80202040UL, 0x00202000UL, 0x80000000UL,
            0x80002000UL, 0x80000040UL, 0x80200000UL, 0x00202040UL,
            0x00200000UL, 0x80002040UL, 0x80200040UL, 0x00000000UL,
            0x00002000UL, 0x00000040UL, 0x80202000UL, 0x80200040UL,
            0x80202040UL, 0x80200000UL, 0x80000000UL, 0x00002040UL,
            0x00000040UL, 0x00202000UL, 0x00202040UL, 0x80002000UL,
            0x00002040UL, 0x80000000UL, 0x80002000UL, 0x00202040UL,
            0x80202000UL, 0x00200040UL, 0x00000000UL, 0x80002000UL,
            0x80000000UL, 0x00002000UL, 0x80200040UL, 0x00200000UL,
            0x00200040UL, 0x80202040UL, 0x00202000UL, 0x00000040UL,
            0x80202040UL, 0x00202000UL, 0x00200000UL, 0x80002040UL,
            0x80000040UL, 0x80200000UL, 0x00202040UL, 0x00000000UL,
            0x00002000UL, 0x80000040UL, 0x80002040UL, 0x80202000UL,
            0x80200000UL, 0x00002040UL, 0x00000040UL, 0x80200040UL,
        },
        {
            0x00004000UL, 0x00000200UL, 0x01000200UL, 0x01000004UL,
            0x01004204UL, 0x00004004UL, 0x00004200UL, 0x00000000UL,
            0x01000000UL, 0x01000204UL, 0x00000204UL, 0x01004000UL,
            0x00000004UL, 0x01004200UL, 0x01004000UL, 0x00000204UL,
            0x01000204UL, 0x00004000UL, 0x00004004UL, 0x01004204UL,
            0x00000000UL, 0x01000200UL, 0x01000004UL, 0x00004200UL,
            0x01004004UL, 0x00004204UL, 0x01004200UL, 0x00000004UL,
            0x00004204UL, 0x01004004UL, 0x00000200UL, 0x01000000UL,
            0x00004204UL, 0x01004000UL, 0x01004004UL, 0x00000204UL,
            0x00004000UL, 0x00000200UL, 0x01000000UL, 0x01004004UL,
            0x01000204UL, 0x00004204UL, 0x00004200UL, 0x00000000UL,
            0x00000200UL, 0x01000004UL, 0x00000004UL, 0x01000200UL,
            0x00000000UL, 0x01000204UL, 0x01000200UL, 0x00004200UL,
            0x00000204UL, 0x00004000UL, 0x01004204UL, 0x01000000UL,
            0x01004200UL, 0x00000004UL, 0x00004004UL, 0x01004204UL,
            0x01000004UL, 0x01004200UL, 0x01004000UL, 0x00004004UL,
        },
        {
            0x20800080UL, 0x20820000UL, 0x00020080UL, 0x00000000UL,
            0x20020000UL, 0x00800080UL, 0x20800000UL, 0x20820080UL,
            0x00000080UL, 0x20000000UL, 0x00820000UL, 0x00020080UL,
            0x00820080UL, 0x20020080UL, 0x20000080UL, 0x20800000UL,
            0x00020000UL, 0x00820080UL, 0x00800080UL, 0x20020000UL,
            0x20820080UL, 0x20000080UL, 0x00000000UL, 0x00820000UL,
            0x20000000UL, 0x00800000UL, 0x20020080UL, 0x20800080UL,
            0x00800000UL, 0x00020000UL, 0x20820000UL, 0x00000080UL,
            0x00800000UL, 0x00020000UL, 0x20000080UL, 0x20820080UL,
            0x00020080UL, 0x20000000UL, 0x00000000UL, 0x00820000UL,
            0x20800080UL, 0x20020080UL, 0x20020000UL, 0x00800080UL,
            0x20820000UL, 0x00000080UL, 0x00800080UL, 0x20020000UL,
            0x20820080UL, 0x00800000UL, 0x20800000UL, 0x20000080UL,
            0x00820000UL, 0x00020080UL, 0x20020080UL, 0x20800000UL,
            0x00000080UL, 0x20820000UL, 0x00820080UL, 0x00000000UL,
            0x20000000UL, 0x20800080UL, 0x00020000UL, 0x00820080UL,
        },
    },
    { 0xC, 0x20, 0x34, 0x48, 0x5C, 0x0 },
};
