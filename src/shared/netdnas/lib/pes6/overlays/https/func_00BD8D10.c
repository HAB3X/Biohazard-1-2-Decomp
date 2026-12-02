// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8D10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4E0C8 D_007793C8
#define func_00BB61D0 func_006E61C0
#define func_00BC0748 func_006F0700
#define func_00BC0778 func_006F0730
#define func_00BCDF48 func_006FDF00
#define func_00BD8EE8 func_00708B00
#define func_00BD8F78 func_00708B90
#define func_00BD9590 func_007091A8

extern char D_00C4E0C8[];
typedef struct lhash_st LHASH;
extern char *func_00BB61D0(LHASH *lh, char *data);
extern void func_00BC0748(int mode, int type, char *file, int line);
extern int func_00BC0778(int *pointer, int amount, int type, char *file, int line);
typedef struct ssl_ctx_st SSL_CTX;
typedef struct ssl_session_st {
    unsigned char reserved_00[152];
    int references;
    unsigned char reserved_9c[60];
} SSL_SESSION;
extern struct ssl_ctx_st {
    unsigned char reserved_00[28];
    struct lhash_st *sessions;
    unsigned char reserved_20[12];
    struct ssl_session_st *session_cache_tail;
    unsigned char reserved_30[28];
    struct {
        int sess_connect;
        int sess_connect_renegotiate;
        int sess_connect_good;
        int sess_accept;
        int sess_accept_renegotiate;
        int sess_accept_good;
        int sess_miss;
        int sess_timeout;
        int sess_cache_full;
        int sess_hit;
        int sess_cb_hit;
    } stats;
    unsigned char reserved_78[80];
};
extern long func_00BCDF48(SSL_CTX *ctx, int cmd, long larg, char *parg);
extern int func_00BD8EE8(SSL_CTX *ctx, SSL_SESSION *c);
extern void func_00BD8F78(SSL_SESSION *ss);
extern void func_00BD9590(SSL_CTX *ctx, SSL_SESSION *s);


// src: PES6 src/overlays/https/func_00BD8D10.c func_00BD8D10
int func_00708928(SSL_CTX *ctx, SSL_SESSION *c) {
    int ret = 0;
    SSL_SESSION *s;
    func_00BC0778(&c->references, 1, 14, D_00C4E0C8, 281);
    func_00BC0748(1 | 8, 12, D_00C4E0C8, 283);
    s = (SSL_SESSION *)func_00BB61D0(ctx->sessions, (char *)c);
    if (s == ((void *)0))
        func_00BD9590(ctx, c);
    if (s != ((void *)0)) {
        func_00BD8F78(s);
        ret = 0;
    } else {
        ret = 1;
        if (func_00BCDF48(ctx, 43, 0, (void *)0) > 0) {
            while (func_00BCDF48(ctx, 20, 0, (void *)0) > func_00BCDF48(ctx, 43, 0, (void *)0)) {
                if (!ctx->session_cache_tail)
                    continue;
                if (!func_00BD8EE8(ctx, ctx->session_cache_tail))
                    break;
                else
                    ctx->stats.sess_cache_full++;
            }
        }
    }
    func_00BC0748(2 | 8, 12, D_00C4E0C8, 319);
    return ret;
}
