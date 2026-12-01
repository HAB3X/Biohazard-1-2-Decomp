// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD3050.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABE90 SSLCERT_free
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BB3380 ERR_put_error
#define func_00BCA880 ssl3_output_cert_chain
#define func_00BCF310 SSL_use_certificate
#define func_00BCF568 SSL_use_PrivateKey
#define func_00BD3050 ssl3_send_client_certificate
#define func_00BD4858 ssl3_send_alert
#define func_00BD4A88 ssl3_do_write

typedef struct x509_st X509;
typedef struct evp_pkey_st EVP_PKEY;
typedef struct {
    X509 *x509;
    EVP_PKEY *privatekey;
} CertKey;
typedef struct {
    int pad;
    CertKey *key;
} CERT;
typedef struct {
    unsigned char reserved00[0xdc];
    int (*client_cert_cb)(void *, X509 **, EVP_PKEY **);
} SSL_CTX;
typedef struct {
    unsigned char reserved00[0x16c];
    int cert_req;
} SSL3_STATE;
typedef struct {
    int version;
    unsigned char reserved04[0x14];
    int rwstate;
    unsigned char reserved1c[20];
    int state;
    unsigned char reserved34[8];
    void *init_buf;
    int init_num, init_off;
    unsigned char reserved48[12];
    SSL3_STATE *s3;
    unsigned char reserved58[0x2c];
    CERT *cert;
    unsigned char reserved88[0x54];
    SSL_CTX *ctx;
} SSL;
extern int func_00BCF310(SSL *, X509 *);
extern int func_00BCF568(SSL *, EVP_PKEY *);
extern void func_00BACE68(EVP_PKEY *);
extern void func_00BABE90(X509 *);
extern void func_00BB3380(int, int, int, char *, int);
extern int func_00BD4A88(SSL *, int);
extern void func_00BD4858(SSL *, int, int);
extern unsigned long func_00BCA880(SSL *, X509 *);

// src: PES6 src/overlays/https/func_00BD3050.c func_00BD3050
int func_00BD3050(SSL *s) {
    X509 *x509 = (void *)0;
    EVP_PKEY *pkey = (void *)0;
    int i;
    unsigned long l;
    if (s->state == (0x170 | 0x1000)) {
        if (((s->cert == ((void *)0)) || (s->cert->key->x509 == ((void *)0))) ||
            (s->cert->key->privatekey == ((void *)0)))
            s->state = 0x171 | 0x1000;
        else
            s->state = 0x172 | 0x1000;
    }
    if (s->state == (0x171 | 0x1000)) {
        i = 0;
        if (s->ctx->client_cert_cb != ((void *)0))
            i = s->ctx->client_cert_cb(s, &x509, &pkey);
        if (i < 0) {
            s->rwstate = 4;
            return -1;
        }
        s->rwstate = 1;
        if (((i == 1) && (pkey != ((void *)0))) && (x509 != ((void *)0))) {
            s->state = 0x171 | 0x1000;
            if ((!func_00BCF310(s, x509)) || (!func_00BCF568(s, pkey)))
                i = 0;
        } else if (i == 1) {
            i = 0;
            func_00BB3380(20, 152, 106, (void *)0, 0);
        }
        if (x509 != ((void *)0))
            func_00BABE90(x509);
        if (pkey != ((void *)0))
            func_00BACE68(pkey);
        if (i == 0) {
            if (s->version == 0x0300) {
                s->s3->cert_req = 0;
                func_00BD4858(s, 1, 41);
                return 1;
            } else {
                s->s3->cert_req = 2;
            }
        }
        s->state = 0x172 | 0x1000;
    }
    if (s->state == (0x172 | 0x1000)) {
        s->state = 0x173 | 0x1000;
        l = func_00BCA880(s, (s->s3->cert_req == 2) ? ((void *)0) : (s->cert->key->x509));
        s->init_num = (int)l;
        s->init_off = 0;
    }
    return func_00BD4A88(s, 22);
}
