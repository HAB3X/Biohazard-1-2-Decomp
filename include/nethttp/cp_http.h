/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* NETHTTP.BIN: Capcom's HTTP client over Sony's libhttp (the CpInet code of the game's network test, close to Monster
   Hunter's). One transfer is a CpHttp; its `run` calls the state handler http_test_<state> until the caller frees it.
   Members are named by what the handlers do with them; the others by offset. The libhttp layouts are the parts of
   openbn/http/scehttp.h these files reach (that header needs pthread.h, which the game's compiler has no copy of). */
#ifndef NETHTTP_CP_HTTP_H
#define NETHTTP_CP_HTTP_H

struct sceHTTPClient;
struct sceHTTPHeaderList;
struct sceHTTPAuthInfo;

/* sceHTTPResponse, as far as the handlers read it */
typedef struct CpResponse {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ unsigned short status; /* the low half of the status code */
    /* 0x0A */ char unk_0A[0xE];
    /* 0x18 */ char *body;            /* the body in memory */
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ int length;            /* bytes of the body received (the low word) */
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ int date;              /* the response's time (the low word) */
} CpResponse;

/* sceHTTPDigest */
typedef struct CpDigest {
    /* 0x00 */ char *username;
    /* 0x04 */ char *realm;
    /* 0x08 */ char *password;
    /* 0x0C */ char *uri;
    /* 0x10 */ char *nonce;
    /* 0x14 */ char *cnonce;
    /* 0x18 */ char *opaque;
    /* 0x1C */ int algorithm;
    /* 0x20 */ int nc;
    /* 0x24 */ int qop;
    /* 0x28 */ int method;
    /* 0x2C */ char *entity;
    /* 0x30 */ int entity_len;
} CpDigest; /* 0x34 */

/* sceHTTPAuthList: a list node and its challenge */
struct sceHTTPAuthList {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ int type;       /* 0 Basic, 1 Digest */
    /* 0x0C */ char *realm;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ char *nonce;
    /* 0x1C */ char *opaque;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ int algorithm;
    /* 0x28 */ int qop;        /* 1 auth, 2 auth-int */
};

/* sceHTTPParsedURI, as far as the handlers read it */
struct sceHTTPParsedURI {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ char *path;
};

/* the Location headers sceHTTPParseLocations returns */
typedef struct CpLocations {
    /* 0x00 */ char *url; /* the first */
} CpLocations;

/* One transfer. */
typedef struct CpHttp {
    /* 0x00 */ signed char https;      /* 1 for an https:// url */
    /* 0x01 */ signed char flags;      /* 1 use uri_74 as the proxy, 2 use uri_78 (https only) */
    /* 0x02 */ signed char no_cache;   /* sends the no-cache headers */
    /* 0x03 */ char unk_03;
    /* 0x04 */ char *url;
    /* 0x08 */ char *proxy_url;        /* parsed into uri_74 */
    /* 0x0C */ char *secure_proxy_url; /* parsed into uri_78 */
    /* 0x10 */ unsigned char *buf;     /* receives the body */
    /* 0x14 */ int buf_size;
    /* 0x18 */ char *referer;
    /* 0x1C */ char *user;
    /* 0x20 */ char *password;
    /* 0x24 */ char *proxy_user;
    /* 0x28 */ char *proxy_password;
    /* 0x2C */ signed char method;     /* 1 GET, 2 POST */
    /* 0x2D */ char unk_2D[0x3];
    /* 0x30 */ char *post;             /* the form data of a POST */
    /* 0x34 */ signed char convert;    /* set: convert an EUC body to Shift-JIS */
    /* 0x35 */ signed char abort;      /* set by the caller to give up */
    /* 0x36 */ char unk_36[0x2];
    /* 0x38 */ int len;                /* bytes in buf */
    /* 0x3C */ signed char error_stage; /* how much has to be released after an error */
    /* 0x3D */ signed char error;
    /* 0x3E */ signed char http_error; /* the status code was a 4xx or 5xx one */
    /* 0x3F */ signed char sjis;       /* is_sjis's last answer */
    /* 0x40 */ unsigned char state;    /* picks the handler */
    /* 0x41 */ unsigned char step;     /* the handler's own step */
    /* 0x42 */ short timer;
    /* 0x44 */ short unk_44;
    /* 0x46 */ signed char index;      /* the slot in CpWork.http */
    /* 0x47 */ char unk_47[0xD];
    /* 0x54 */ char cnonce[0x10];
    /* 0x64 */ void (*run)(struct CpHttp *http);
    /* 0x68 */ signed char used;       /* 0 free, 1 running, 2 finished */
    /* 0x69 */ signed char result;     /* written by libhttp's callbacks */
    /* 0x6A */ char unk_6A[0x2];
    /* 0x6C */ struct sceHTTPClient *client;
    /* 0x70 */ struct sceHTTPParsedURI *uri_70; /* of url */
    /* 0x74 */ struct sceHTTPParsedURI *uri_74; /* of proxy_url */
    /* 0x78 */ struct sceHTTPParsedURI *uri_78; /* of secure_proxy_url */
    /* 0x7C */ CpResponse *response;
    /* 0x80 */ struct sceHTTPAuthList *auth_list;
    /* 0x84 */ struct sceHTTPAuthInfo *auth_info;
    /* 0x88 */ CpDigest digest;
    /* 0xBC */ struct sceHTTPHeaderList *headers; /* the Referer header */
} CpHttp; /* 0xC0 */

/* The result a handler leaves when it ends the transfer: the error, how far the connection got, and the next state. */
#define CP_HTTP_END(http, code, stage, next) \
    do { (http)->error = (code); (http)->error_stage = (stage); (http)->state = (next); } while (0)

#endif
