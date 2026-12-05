// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* NETHTTP.BIN: Capcom's HTTP client over Sony's libhttp (the CpInet code of the game's network test). Each state
   handler is one entry of the table func_00712A60 dispatches on `state`; a failing handler sets `error` and
   `error_stage` and goes to the state that cleans up. */

/* netwk's functions, by the names its lists give them: File 1's nethttp lists don't have those, File 2's don't
   have the address names. */
#ifndef VERSION_F2
#define SetSendCommand func_00558B10
#define SetSendCommandLen func_00558CC0
#define SetSendData16 func_00558D10
#define SetSendStringData func_00558D90
#define SetSendStringData2 func_00558DF0
#define Write_Socket func_00558F30
#define lbs_encode_ex func_005BF6A0
#define CP_CMD_URL 0xC7  /* the commands func_00714730 sends */
#define CP_CMD_FORM 0xC8
#else
#define func_00574C70 BsMemAlloc
#define func_00574D40 BsMemFree
#define func_00574DB0 BsMemRealloc
#define func_00575110 BsUrlCopy_SS
#define func_00575690 BsUrlParse
#define func_00575AB0 BsUrlSchemeGet
#define D_0068B540 send_work
#define SetSendData16 D_00558D10 /* the name File 2's list gives that address */
#define CP_CMD_URL 0xCB
#define CP_CMD_FORM 0xCC
#endif

typedef struct {
    char unk_0[8];
    unsigned short status; /* 0x8 */
    char unk_A[0x26];
    int unk_30;
} CpResponse;

typedef struct {
    char *username;
    char *realm;
    char *password;
    char *uri;
    char *nonce;
    char *cnonce;
    char *opaque;
    int algorithm;
    int nc;
    int qop;
    int method;
    char *entity;
    int entity_len;
} CpDigest;

struct sceHTTPAuthList {
    char unk_0[8];
    int type; /* 0x8 */
    char *realm;
    char unk_10[8];
    char *nonce;  /* 0x18 */
    char *opaque; /* 0x1C */
    char unk_20[4];
    int algorithm; /* 0x24 */
    int qop;       /* 0x28 */
};

struct sceHTTPParsedURI {
    char unk_0[0x14];
    char *path;
};

typedef struct {
    char *url;
} CpLocations;

typedef struct CpHttp {
    /* 0x00 */ signed char unk_00;
    /* 0x01 */ signed char flags;
    /* 0x02 */ signed char no_cache;
    /* 0x03 */ char unk_03;
    /* 0x04 */ char *url;
    /* 0x08 */ char unk_08[8];
    /* 0x10 */ unsigned char *buf;
    /* 0x14 */ int buf_size;
    /* 0x18 */ char *referer;
    /* 0x1C */ char *user;
    /* 0x20 */ char *password;
    /* 0x24 */ char *proxy_user;
    /* 0x28 */ char *proxy_password;
    /* 0x2C */ signed char method;
    /* 0x2D */ char unk_2D[3];
    /* 0x30 */ char *post;
    /* 0x34 */ signed char unk_34;
    /* 0x35 */ signed char abort;
    /* 0x36 */ char unk_36[2];
    /* 0x38 */ int len;
    /* 0x3C */ signed char error_stage;
    /* 0x3D */ signed char error;
    /* 0x3E */ signed char unk_3E;
    /* 0x3F */ signed char sjis;
    /* 0x40 */ unsigned char state;
    /* 0x41 */ unsigned char step;
    /* 0x42 */ short timer;
    /* 0x44 */ short unk_44;
    /* 0x46 */ signed char unk_46;
    /* 0x47 */ char unk_47[0xD];
    /* 0x54 */ char cnonce[0x10];
    /* 0x64 */ void (*run)(struct CpHttp *http);
    /* 0x68 */ signed char used;
    /* 0x69 */ signed char result;
    /* 0x6A */ char unk_6A[2];
    /* 0x6C */ struct sceHTTPClient *client;
    /* 0x70 */ struct sceHTTPParsedURI *uri_70;
    /* 0x74 */ struct sceHTTPParsedURI *uri_74;
    /* 0x78 */ struct sceHTTPParsedURI *uri_78;
    /* 0x7C */ CpResponse *response;
    /* 0x80 */ struct sceHTTPAuthList *auth_list;
    /* 0x84 */ struct sceHTTPAuthInfo *auth_info;
    /* 0x88 */ CpDigest digest;
    /* 0xBC */ struct sceHTTPHeaderList *headers;
} CpHttp; /* size 0xC0 */

typedef struct CpWork {
    char unk_0[0x4DB5C];
    char *mem_files[3];
    char unk_4DB68[0x1D54];
    CpHttp http[1];
} CpWork;

typedef struct {
    const void *data;
    int size;
} CaData;

extern CpWork *D_0023C08C;
extern struct sceHTTPHeaderList *D_0023C24C;
extern struct sceHTTPHeaderList *D_0023C250;
extern struct sceHTTPHeaderList *D_0023C254;
extern struct sceHTTPHeaderList *D_0023C258;
extern const char D_00719AF0[];
extern CpHttp *D_0023C248;
extern unsigned char D_0068B540[];
typedef struct {
    unsigned int status; /* 0x0 */
    char unk_4[9];
    unsigned char unk_D;
    unsigned short unk_E;
} CpRecv;
extern CpRecv D_0064C690;

void *memset(void *p, int c, unsigned int n);
void CpInetHttpInitialize(void);
void func_00574AF0(void);
void func_00574C70(void);
void func_00574DB0(void);
void func_00574D40(void);
int sceHTTPInit(void);
int get_CA_size(void);
int sceHTTPSInitCertFromMemory(int a, int n, CaData *ca, int b, int c);
void sceHTTPSetMallocFunction(void (*f)(void));
void sceHTTPSetReallocFunction(void (*f)(void));
void sceHTTPSetFreeFunction(void (*f)(void));
void sceHTTPDestroy(struct sceHTTPClient *client);
int sceHTTPFreeAuthList(struct sceHTTPAuthList *list);
void sceHTTPFreeHeaderList(struct sceHTTPHeaderList *list);
void sceHTTPFreeURI(struct sceHTTPParsedURI *uri);
int atoi(const char *s);
unsigned int strlen(const char *s);
void *memcpy(void *d, const void *s, unsigned int n);
char *strncpy(char *d, const char *s, unsigned int n);
void CpInetInterfaceProblemEnable(int on);
int CpInetInterfaceGetStatus(void);
int sceHTTPAbort(struct sceHTTPClient *client);
int sceHTTPClose(struct sceHTTPClient *client);
int sceHTTPGetClientError(struct sceHTTPClient *client);
int func_00575AB0(char *url);
void func_00575FC0(unsigned char *buf);
void SlashToBackslash(char *path);
int file_size_query(char *path);
void func_0018D2A0(char *path, unsigned char *buf, int size);
int is_sjis(CpHttp *http, unsigned char *s, int n);
int func_001A9730(int n, unsigned char *buf);
void func_00712A60(CpHttp *http);
void func_00712A90(int unused, unsigned char value, unsigned char *dst);
struct sceHTTPHeaderList *sceHTTPAddHeaderList(struct sceHTTPHeaderList *list, const char *name, const char *value);
void SetSendCommand(unsigned char *buf, int cmd);
void SetSendCommandLen(unsigned char *buf);
void SetSendData16(unsigned char *buf, unsigned short v);
void SetSendStringData(unsigned char *buf, unsigned char *data, unsigned short len);
void SetSendStringData2(unsigned char *buf, char *data, unsigned short len);
void Write_Socket(unsigned char *buf);
int lbs_encode_ex(unsigned char *dst, char *src, int key, int n, int seed);
extern const char D_0071FB40[]; /* "Content-Length" */
extern const char D_0071FB50[]; /* "Content-Type" */
extern const char D_0071FB60[]; /* "application/x-www-form-urlencoded" */
extern const char D_0071FB88[]; /* "0" */
extern const char D_0071FB90[]; /* the user agent */
extern const char D_0071FBB0[]; /* "Referer" */
extern const char D_0071FBB8[];
extern const char D_0071FBC0[]; /* "no-cache" */
extern const char D_0071FBD0[]; /* "Cache-Control" */
CpLocations *sceHTTPParseLocations(CpResponse *response);
void sceHTTPFreeLocations(CpLocations *loc);
void func_00575110(unsigned char *dst, char *src);
void func_00575190(void);
void func_00575690(char *dst, unsigned char *src);
int sceHTTPFreeAuthInfo(struct sceHTTPAuthInfo *info);
struct sceHTTPAuthInfo *sceHTTPParseAuthInfo(CpResponse *response);
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *client, struct sceHTTPAuthInfo *info, CpDigest *digest, int flags);
struct sceHTTPAuthList *sceHTTPParseAuth(CpResponse *response);
int sceHTTPCleanUpResponse(struct sceHTTPClient *client);
int sceHTTPSetOption(struct sceHTTPClient *client, int option, ...);
int sceHTTPSetBasicAuth(struct sceHTTPClient *client, char *user, char *password, int proxy);
int sceHTTPSetDigestAuth(struct sceHTTPClient *client, CpDigest *digest, int proxy);
int rand(void);
int sprintf(char *s, const char *fmt, ...);
extern const char D_0071FBE0[];

/* the result bytes every state sets when it ends the transfer */
#define CP_HTTP_END(http, code, kind, next) \
    do { (http)->error = (code); (http)->error_stage = (kind); (http)->state = (next); } while (0)

void func_00712A90(int unused, unsigned char value, unsigned char *dst)
{
    *dst = value;
}

int func_00712860(void)
{
    CaData ca;

    D_0023C258 = 0;
    D_0023C254 = 0;
    D_0023C24C = 0;
    D_0023C250 = 0;
    memset(&D_0023C08C->http[0], 0, sizeof(CpHttp));
    CpInetHttpInitialize();
    func_00574AF0();
    sceHTTPSetMallocFunction(func_00574C70);
    sceHTTPSetReallocFunction(func_00574DB0);
    sceHTTPSetFreeFunction(func_00574D40);
    if (sceHTTPInit() < 0) {
        return -1;
    }
    ca.data = D_00719AF0;
    ca.size = get_CA_size();
    return -(sceHTTPSInitCertFromMemory(0, 1, &ca, 0, 0) < 0);
}

CpHttp *func_00712950(void)
{
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &D_0023C08C->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            memset(http, 0, sizeof(CpHttp));
            http->used = 1;
            http->run = func_00712A60;
            http->unk_46 = i;
            return http;
        }
    }
    return 0;
}

int func_007129E0(void)
{
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &D_0023C08C->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            return 1;
        }
    }
    return 0;
}

int is_sjis(CpHttp *http, unsigned char *s, int n)
{
    while (n > 0) {
        if ((*s >= 0x81 && *s <= 0x8D) || (*s >= 0x8F && *s <= 0xA0)) {
            http->sjis = 1;
            return 1;
        }
        n--;
        s++;
    }
    http->sjis = 0;
    return 0;
}

void func_007143F0(CpHttp *http)
{
    if (http->auth_list != 0) {
        sceHTTPFreeAuthList(http->auth_list);
    }
    if (http->auth_info != 0) {
        sceHTTPFreeAuthInfo(http->auth_info);
    }
    http->auth_list = 0;
    http->auth_info = 0;
    if (D_0023C258 != 0) {
        sceHTTPFreeHeaderList(D_0023C258);
    }
    if (D_0023C254 != 0) {
        sceHTTPFreeHeaderList(D_0023C254);
    }
    if (D_0023C24C != 0) {
        sceHTTPFreeHeaderList(D_0023C24C);
    }
    if (D_0023C250 != 0) {
        sceHTTPFreeHeaderList(D_0023C250);
    }
    D_0023C258 = 0;
    D_0023C254 = 0;
    D_0023C24C = 0;
    D_0023C250 = 0;
    if (http->headers != 0) {
        sceHTTPFreeHeaderList(http->headers);
    }
    http->headers = 0;
    sceHTTPDestroy(http->client);
    http->client = 0;
    if (http->uri_78 != 0) {
        sceHTTPFreeURI(http->uri_78);
    }
    if (http->uri_74 != 0) {
        sceHTTPFreeURI(http->uri_74);
    }
    if (http->uri_70 != 0) {
        sceHTTPFreeURI(http->uri_70);
    }
    http->uri_78 = 0;
    http->uri_74 = 0;
    http->uri_70 = 0;
    http->state++;
}

void func_00714C20(CpHttp *http)
{
    http->len = func_001A9730(atoi(http->url + 9), http->buf);
    http->state++;
}

void func_00714520(CpHttp *http)
{
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

void func_00714720(CpHttp *http)
{
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

void http_test_15(CpHttp *http)
{
    http->used = 2;
}

void http_test_17(CpHttp *http)
{
    http->used = 2;
}

void func_00714530(CpHttp *http)
{
    int code;

    code = 0;
    switch (http->error_stage) {
    case 4:
        sceHTTPAbort(http->client);
    case 3:
        sceHTTPClose(http->client);
    case 2:
        if (http->auth_list != 0) {
            sceHTTPFreeAuthList(http->auth_list);
        }
        if (http->auth_info != 0) {
            sceHTTPFreeAuthInfo(http->auth_info);
        }
        http->auth_list = 0;
        http->auth_info = 0;
        switch (sceHTTPGetClientError(http->client)) {
        case -1014:
        case -1010:
        case -1004:
        case -1002:
        case -1001:
            code = 1;
            break;
        case -1013:
        case -1008:
        case -1007:
        case -1003:
            code = 2;
            break;
        case -1005:
            code = 3;
            break;
        case -1006:
            code = 4;
            break;
        case -1009:
            code = 5;
            break;
        case -1011:
            code = 6;
            break;
        case -1012:
            code = 7;
            break;
        case -1015:
            code = 8;
            break;
        default:
            code = 1;
            break;
        }
        if (D_0023C258 != 0) {
            sceHTTPFreeHeaderList(D_0023C258);
        }
        if (D_0023C254 != 0) {
            sceHTTPFreeHeaderList(D_0023C254);
        }
        if (D_0023C24C != 0) {
            sceHTTPFreeHeaderList(D_0023C24C);
        }
        if (D_0023C250 != 0) {
            sceHTTPFreeHeaderList(D_0023C250);
        }
        D_0023C258 = 0;
        D_0023C254 = 0;
        D_0023C24C = 0;
        D_0023C250 = 0;
        if (http->headers != 0) {
            sceHTTPFreeHeaderList(http->headers);
        }
        http->headers = 0;
        sceHTTPDestroy(http->client);
    case 1:
        if (http->uri_78 != 0) {
            sceHTTPFreeURI(http->uri_78);
        }
        if (http->uri_74 != 0) {
            sceHTTPFreeURI(http->uri_74);
        }
        if (http->uri_70 != 0) {
            sceHTTPFreeURI(http->uri_70);
        }
        http->uri_78 = 0;
        http->uri_74 = 0;
        http->uri_70 = 0;
    case 0:
        break;
    }
    http->error_stage = code;
    http->state = 0xC;
}

void func_00712B00(CpHttp *http)
{
    char path[0x100];
    int size;
    int n;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0xB);
        return;
    }
    switch ((unsigned char)func_00575AB0(http->url)) {
    case 1:
        strncpy(path, http->url + 6, 0xFF);
        path[0xFF] = 0;
        SlashToBackslash(path);
        size = file_size_query(path);
        if (size == 0) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            if (http->buf_size <= size) {
                size = http->buf_size - 1;
            }
            func_0018D2A0(path, http->buf, size);
            http->buf[size] = 0;
            http->len = size;
            if (http->unk_34) {
                if (!is_sjis(http, http->buf, size)) {
                    func_00575FC0(http->buf);
                }
                http->len = strlen((char *)http->buf);
            }
            http->state = 0xA;
        }
        break;
    case 6:
        http->state = 0x12;
        http->step = 0;
        break;
    case 4:
        n = atoi(http->url + 9);
        if (n < 0 || n >= 3) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            size = strlen(D_0023C08C->mem_files[n]);
            if (size == 0) {
                CP_HTTP_END(http, 1, 0, 0xB);
            } else {
                if (http->buf_size <= size) {
                    size = http->buf_size - 1;
                }
                memcpy(http->buf, D_0023C08C->mem_files[n], size);
                http->buf[size] = 0;
                http->len = size;
                if (http->unk_34) {
                    if (!is_sjis(http, http->buf, size)) {
                        func_00575FC0(http->buf);
                    }
                    http->len = strlen((char *)http->buf);
                }
                http->state = 0xA;
            }
        }
        break;
    case 5:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->state = 0xD;
            http->step = 0;
        }
        break;
    case 2:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->unk_00 = 0;
            http->state++;
            http->step = 0;
        }
        break;
    case 3:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->unk_00 = 1;
            http->state++;
            http->step = 0;
        }
        break;
    default:
        CP_HTTP_END(http, 1, 0, 0xB);
        break;
    }
}

void func_00713CC0(CpHttp *http)
{
    CpLocations *loc;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 3, 0xB);
        return;
    }
    if (sceHTTPClose(http->client) < 0) {
        CP_HTTP_END(http, 8, 2, 0xB);
        return;
    }
    http->unk_3E = 0;
    switch (http->response->status) {
    case 300:
    case 301:
    case 302:
    case 303:
    case 307:
    case 305:
        loc = sceHTTPParseLocations(http->response);
        if (loc == 0) {
            CP_HTTP_END(http, 7, 2, 0xB);
            return;
        }
        func_00575110(http->buf, loc->url);
        func_00575190();
        func_00575690(http->url, http->buf);
        func_00575190();
        sceHTTPFreeLocations(loc);
        CP_HTTP_END(http, 0x12, 2, 0xB);
        return;
    case 407:
        if (http->proxy_user == 0 || http->proxy_password == 0) {
            CP_HTTP_END(http, 0x14, 2, 0xB);
            return;
        }
        http->state++;
        break;
    case 401:
        if (http->user == 0 || http->password == 0) {
            CP_HTTP_END(http, 0x13, 2, 0xB);
            return;
        }
        http->state++;
        break;
    case 400:
    case 402:
    case 403:
    case 404:
    case 405:
    case 406:
    case 408:
    case 409:
    case 410:
    case 411:
    case 412:
    case 413:
    case 414:
    case 415:
    case 416:
    case 417:
    case 422:
    case 423:
    case 424:
    case 500:
    case 501:
    case 502:
    case 503:
    case 504:
    case 505:
    case 507:
        http->unk_3E = 1;
        http->state += 2;
        break;
    default:
        http->state += 2;
        break;
    }
    if (http->auth_info != 0) {
        if (sceHTTPFreeAuthInfo(http->auth_info) < 0) {
            http->auth_info = 0;
            CP_HTTP_END(http, 0xD, 2, 0xB);
            return;
        }
        http->auth_info = 0;
    }
    http->auth_info = sceHTTPParseAuthInfo(http->response);
    if (http->auth_info != 0) {
        switch (sceHTTPVerifyAuthInfo(http->client, http->auth_info, &http->digest, 0)) {
        case 1:
        case 0:
            break;
        case -1:
        default:
            CP_HTTP_END(http, 0xC, 2, 0xB);
            return;
        }
    }
    if (http->auth_list != 0) {
        if (sceHTTPFreeAuthList(http->auth_list) < 0) {
            http->auth_list = 0;
            CP_HTTP_END(http, 0xD, 2, 0xB);
            return;
        }
        http->auth_list = 0;
    }
}

void func_007140F0(CpHttp *http)
{
    short status;
    int method;

    status = http->response->status;
    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    http->auth_list = sceHTTPParseAuth(http->response);
    if (http->auth_list == 0) {
        CP_HTTP_END(http, 9, 2, 0xB);
        return;
    }
    if (sceHTTPCleanUpResponse(http->client) < 0) {
        CP_HTTP_END(http, 0xA, 2, 0xB);
        return;
    }
    if (sceHTTPSetOption(http->client, 5, 0, 1) < 0) {
        CP_HTTP_END(http, 0xA, 2, 0xB);
        return;
    }
    switch (http->method) {
    case 1:
        method = 1;
        break;
    case 2:
        method = 3;
        break;
    }
    if (http->auth_list->type == 0) {
        if ((unsigned short)status == 407) {
            if (sceHTTPSetBasicAuth(http->client, http->proxy_user, http->proxy_password, 1) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        } else {
            if (sceHTTPSetBasicAuth(http->client, http->user, http->password, 0) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        }
    } else {
        if ((unsigned short)status == 407) {
            http->digest.username = http->proxy_user;
            http->digest.password = http->proxy_password;
        } else {
            http->digest.username = http->user;
            http->digest.password = http->password;
        }
        http->digest.realm = http->auth_list->realm;
        http->digest.uri = http->uri_70->path;
        http->digest.nonce = http->auth_list->nonce;
        http->digest.opaque = http->auth_list->opaque;
        http->digest.algorithm = http->auth_list->algorithm;
        http->digest.nc = 1;
        if (http->auth_list->qop & 1) {
            http->digest.qop = 1;
        } else {
            http->digest.qop = http->auth_list->qop & 2;
        }
        if (http->digest.qop != 0) {
            int seed = http->response->unk_30;

            sprintf(http->cnonce, D_0071FBE0, seed + rand());
            http->digest.cnonce = http->cnonce;
        } else {
            http->digest.cnonce = 0;
        }
        http->digest.method = method;
        http->digest.entity = 0;
        http->digest.entity_len = 0;
        if ((unsigned short)status == 407) {
            if (sceHTTPSetDigestAuth(http->client, &http->digest, 1) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        } else {
            if (sceHTTPSetDigestAuth(http->client, &http->digest, 0) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        }
    }
    http->state = 3;
    http->step = 1;
    http->proxy_user = 0;
    http->proxy_password = 0;
    http->user = 0;
    http->password = 0;
}

#define CP_OPTION(http, failed) \
    do { if (failed) { CP_HTTP_END(http, 3, 2, 0xB); return; } } while (0)

void func_00712FF0(CpHttp *http)
{
    int version;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    switch (http->method) {
    case 1:
        version = 1;
        break;
    case 2:
        version = 3;
        break;
    default:
        CP_HTTP_END(http, 3, 2, 0xB);
        return;
    }
    switch (http->step) {
    case 0:
        if (sceHTTPSetOption(http->client, 3, http->uri_70) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 2, version) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (version == 3) {
            if (sceHTTPSetOption(http->client, 0x13, D_0071FB40) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((D_0023C24C = sceHTTPAddHeaderList(0, D_0071FB50, D_0071FB60)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C24C, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (strlen(http->post) == 0) {
                if ((D_0023C250 = sceHTTPAddHeaderList(0, D_0071FB40, D_0071FB88)) == 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
                if (sceHTTPSetOption(http->client, 5, D_0023C250, 2) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            } else {
                if (sceHTTPSetOption(http->client, 6, http->post, strlen(http->post), 0) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            }
        }
        if (sceHTTPSetOption(http->client, 0, D_0071FB90) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x15, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 7, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 8, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 9, 0) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0xA, func_00712A90, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x16, 0) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        /* the same code as func_00712A90, inside func_00712A60's piece of the asm */
        if (sceHTTPSetOption(http->client, 0x17, (char *)func_00712A60 + 0x20, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (http->unk_00) {
            if (http->flags & 2) {
                if (sceHTTPSetOption(http->client, 4, http->uri_78) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            } else if (http->flags & 1) {
                if (sceHTTPSetOption(http->client, 4, http->uri_74) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            }
            if (sceHTTPSetOption(http->client, 0xE, 0) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        } else if (http->flags & 1) {
            if (sceHTTPSetOption(http->client, 4, http->uri_74) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        http->auth_list = 0;
        http->step++;
        break;
    case 1:
        if (http->referer != 0) {
            if ((http->headers = sceHTTPAddHeaderList(0, D_0071FBB0, http->referer)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, http->headers, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        if (http->no_cache) {
            if ((D_0023C258 = sceHTTPAddHeaderList(0, D_0071FBB8, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C258, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((D_0023C254 = sceHTTPAddHeaderList(0, D_0071FBD0, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C254, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        http->state++;
        http->step = 0;
        break;
    }
}

void func_00714730(CpHttp *http)
{
    int count = 1;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    }
    switch (http->method) {
    default:
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    case 1:
        SetSendCommand(D_0068B540, CP_CMD_URL);
        SetSendStringData2(D_0068B540, http->url + 0xA, strlen(http->url) - 0xA);
        SetSendCommandLen(D_0068B540);
        Write_Socket(D_0068B540);
        break;
    case 2: {
        unsigned char *send = (unsigned char *)D_0023C08C + 0x1A000;
        unsigned char *code = (unsigned char *)D_0023C08C + 0x29000;
        int key;
        int r;
        char *q;
        char *p;
        unsigned short len;
        char *start;

        SetSendCommand(send, CP_CMD_FORM);
        key = (unsigned short)((unsigned short)(send[0xA] << 8) + send[0xB]);
        len = strlen(http->url) - 0xA;
        r = lbs_encode_ex(code, http->url + 0xA, key, len, D_0064C690.unk_E);
        SetSendData16(send, len + 2);
        SetSendData16(send, r);
        SetSendStringData(send, code, len);
        for (q = http->post; *q != 0; q++) {
            if (*q == '&') {
                count++;
            }
        }
        SetSendData16(send, count);
        for (p = start = http->post; *start != 0; p++) {
            if (*p == 0 || *p == '&') {
                len = p - start;
                r = lbs_encode_ex(code, start, key, len, D_0064C690.unk_E);
                SetSendData16(send, len + 2);
                SetSendData16(send, r);
                SetSendStringData(send, code, len);
                start = p + 1;
            }
            if (*p == 0) {
                break;
            }
        }
        SetSendCommandLen(send);
        Write_Socket(send);
        break;
    }
    }
    D_0064C690.unk_D = 1;
    http->state++;
    D_0023C248 = http;
}
