// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7210.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC7210 ssl23_get_client_method
#define func_00BC8248 SSLv2_client_method
#define func_00BD0B58 SSLv3_client_method
#define func_00BDA0B8 TLSv1_client_method

typedef struct ssl_cipher_st {
    int valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} SSL_CIPHER;
typedef struct ssl_method_st {
    int version;
    int (*ssl_new)();
    void (*ssl_clear)();
    void (*ssl_free)();
    int (*ssl_accept)();
    int (*ssl_connect)();
    int (*ssl_read)();
    int (*ssl_peek)();
    int (*ssl_write)();
    int (*ssl_shutdown)();
    int (*ssl_renegotiate)();
    int (*ssl_renegotiate_check)();
    long (*ssl_ctrl)();
    long (*ssl_ctx_ctrl)();
    SSL_CIPHER *(*get_cipher_by_char)();
    int (*put_cipher_by_char)();
    int (*ssl_pending)();
    int (*num_ciphers)();
    SSL_CIPHER *(*get_cipher)();
    struct ssl_method_st *(*get_ssl_method)();
    long (*get_timeout)();
    struct ssl3_enc_method *ssl3_enc;
} SSL_METHOD;
extern SSL_METHOD *func_00BC8248(void);
extern SSL_METHOD *func_00BD0B58(void);
extern SSL_METHOD *func_00BDA0B8(void);
typedef struct ssl3_enc_method {
    int (*enc)();
    int (*mac)();
    int (*setup_key_block)();
    int (*generate_master_secret)();
    int (*change_cipher_state)();
    int (*final_finish_mac)();
    int finish_mac_length;
    int (*cert_verify_mac)();
    unsigned char client_finished[20];
    int client_finished_len;
    unsigned char server_finished[20];
    int server_finished_len;
    int (*alert_value)();
} SSL3_ENC_METHOD;


// src: PES6 src/overlays/https/func_00BC7210.c func_00BC7210
SSL_METHOD *func_00BC7210(int ver) {
    if (ver == 0x0002)
        return func_00BC8248();
    else if (ver == 0x0300)
        return func_00BD0B58();
    else if (ver == 0x0301)
        return func_00BDA0B8();
    else
        return (void *)0;
}
