// cc: ee-gcc2.9-991111 -O2 -G0
/* RSA's SSL-C as linked into NETHTTP.BIN: small helpers (method calls, null-checked getters, reference counts,
   feature flags). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read. */

void R_locked_add(int *p, int amount, int type, const char *file, int line);
void ssl23_data_init(void);
void func_006F9540(void);
extern char D_0071F558[];
extern char SSLv23_data[];
extern char D_00718B60[];
extern int D_00719270;          /* SSL-C feature flags */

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

int EVP_Cipher(METHOD_CTX *ctx, unsigned char *out, const unsigned char *in, unsigned int inl) {
    return ctx->meth->fn14(ctx, out, in, inl);
}

void cleanup2(void **a) {
    ((CLEANUP_TARGET *)a[1])->count++;
}

void SSL_SESSION_reference_inc(char *s) {
    R_locked_add((int *)(s + 0x98), 1, 14, D_0071F558, 0x18F);
}

void *sslv23_base_method(void) {
    ssl23_data_init();
    return SSLv23_data;
}

void *func_006F9580(void) {
    func_006F9540();
    return D_00718B60;
}

int SSL_feature_set(long f) {
    D_00719270 |= (int)f;
    return 1;
}

int SSL_feature_clear(long f) {
    D_00719270 &= ~(int)f;
    return 1;
}

int SSL_feature_test(long f) {
    return D_00719270 & (int)f;
}

void *X509_NAME_get_entries(void **n) {
    if (n == 0) {
        return 0;
    }
    return n[1];
}

void *X509_NAME_ENTRY_get_object(void **ne) {
    if (ne == 0) {
        return 0;
    }
    return ne[1];
}

void *X509_NAME_ENTRY_get_data(void **ne) {
    if (ne == 0) {
        return 0;
    }
    return ne[2];
}

int bcd_to_int(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}

int func_007040F8(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}
