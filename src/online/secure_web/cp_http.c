// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > cp_http.c */
/* NETHTTP.BIN, the part of the online lobby's web browser that fetches pages: Capcom's HTTP client over Sony's libhttp
   (the library that talks to web servers; HTTPS is the same with the line locked against eavesdropping). Words: a
   "transfer" is one page being fetched; it lives in a slot (CpHttp, one slot in all) and runs as a list of states, one
   handler per state, called once a frame by http_test_proc through the table jtbl_00719EF0. A "header" is a named line
   sent with a request (Content-Type, Referer, Cache-Control). A failing handler sets the error, how far the transfer
   had got (error_stage) and the next state with CP_HTTP_END; state 11 then frees what was set up.

   The states: 0 picks the source by the address's start; 3 sets the request up; 4 opens the connection; 5 sends the
   request; 7 reads the answer's status; 8 answers a password challenge; 9 frees everything; 10 and 12 end the transfer;
   11 cleans up after an error; 13 to 17 fetch through the lobby server instead; 18 reads a room file. The names
   HttpTask* and http_test_* are Monster Hunter's, whose table holds the same handlers at the same places.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "nethttp/cp_http.h"
#include "collection_f2.h"
#include "engine_files_and_disc_decls.h"
#include "online_connection_decls.h"
#include "online_secure_web_decls.h"
#include "cri/stdlib_2.h"
#include "cp_http_decls.h"
#include "capcom/lobby_cmd.h"

/* netwk's functions, by the names its lists give them: File 1's nethttp lists don't have those, File 2's don't
   have the address names. */
#ifndef VERSION_F2
#define SetSendData16 Player_HeldUntilMashedOrHelped20
#define SetSendStringData2 func_00558DF0
#define lbs_encode_ex func_005BF6A0
#else
#define func_00574C70 BsMemAlloc
#define func_00574D40 BsMemFree
#define func_00574DB0 BsMemRealloc
#define func_00575110 BsUrlCopy_SS
#define func_00575690 BsUrlParse
#define D_0068B540 send_work
#define D_0068AF30 recv_work
#endif

/* the network test's work area, as far as the client reaches it */

typedef struct {
    const void *data;
    int size;
} CaData;

/* The extra header lines a request sends (state 3); each is freed when the transfer ends. */
extern struct sceHTTPHeaderList *gHttpTypeHeader;         /* "Content-Type: application/x-www-form-urlencoded" */
extern struct sceHTTPHeaderList *gHttpLengthHeader;       /* "Content-Length: 0", for a POST with no data */
extern struct sceHTTPHeaderList *gHttpCacheControlHeader; /* "Cache-Control: no-cache" */
extern struct sceHTTPHeaderList *gHttpPragmaHeader;       /* "Pragma: no-cache" */
#ifdef VERSION_F2_PAL
extern struct sceHTTPHeaderList *gHttpLanguageHeader;
extern char *gHttpLanguages[];             /* by language: the value of Accept-Language */
extern char gHttpAcceptLanguage[];
extern unsigned char gAppLanguage;
#endif
const char D_00719AF0[1024] = {
    0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x43, 0x45, 0x52, 0x54, 0x49,
    0x46, 0x49, 0x43, 0x41, 0x54, 0x45, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0D, 0x0A, 0x4D, 0x49, 0x49,
    0x43, 0x4E, 0x44, 0x43, 0x43, 0x41, 0x61, 0x45, 0x43, 0x45, 0x41, 0x4B, 0x74, 0x5A, 0x6E, 0x35,
    0x4F, 0x52, 0x66, 0x35, 0x65, 0x56, 0x32, 0x38, 0x38, 0x6D, 0x42, 0x6C, 0x65, 0x33, 0x63, 0x41,
    0x77, 0x44, 0x51, 0x59, 0x4A, 0x4B, 0x6F, 0x5A, 0x49, 0x68, 0x76, 0x63, 0x4E, 0x41, 0x51, 0x45,
    0x43, 0x42, 0x51, 0x41, 0x77, 0x58, 0x7A, 0x45, 0x4C, 0x4D, 0x41, 0x6B, 0x47, 0x0D, 0x0A, 0x41,
    0x31, 0x55, 0x45, 0x42, 0x68, 0x4D, 0x43, 0x56, 0x56, 0x4D, 0x78, 0x49, 0x44, 0x41, 0x65, 0x42,
    0x67, 0x4E, 0x56, 0x42, 0x41, 0x6F, 0x54, 0x46, 0x31, 0x4A, 0x54, 0x51, 0x53, 0x42, 0x45, 0x59,
    0x58, 0x52, 0x68, 0x49, 0x46, 0x4E, 0x6C, 0x59, 0x33, 0x56, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4C,
    0x43, 0x42, 0x4A, 0x62, 0x6D, 0x4D, 0x75, 0x4D, 0x53, 0x34, 0x77, 0x4C, 0x41, 0x59, 0x44, 0x0D,
    0x0A, 0x56, 0x51, 0x51, 0x4C, 0x45, 0x79, 0x56, 0x54, 0x5A, 0x57, 0x4E, 0x31, 0x63, 0x6D, 0x55,
    0x67, 0x55, 0x32, 0x56, 0x79, 0x64, 0x6D, 0x56, 0x79, 0x49, 0x45, 0x4E, 0x6C, 0x63, 0x6E, 0x52,
    0x70, 0x5A, 0x6D, 0x6C, 0x6A, 0x59, 0x58, 0x52, 0x70, 0x62, 0x32, 0x34, 0x67, 0x51, 0x58, 0x56,
    0x30, 0x61, 0x47, 0x39, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4D, 0x42, 0x34, 0x58, 0x44, 0x54, 0x6B,
    0x30, 0x0D, 0x0A, 0x4D, 0x54, 0x45, 0x77, 0x4F, 0x54, 0x41, 0x77, 0x4D, 0x44, 0x41, 0x77, 0x4D,
    0x46, 0x6F, 0x58, 0x44, 0x54, 0x45, 0x77, 0x4D, 0x44, 0x45, 0x77, 0x4E, 0x7A, 0x49, 0x7A, 0x4E,
    0x54, 0x6B, 0x31, 0x4F, 0x56, 0x6F, 0x77, 0x58, 0x7A, 0x45, 0x4C, 0x4D, 0x41, 0x6B, 0x47, 0x41,
    0x31, 0x55, 0x45, 0x42, 0x68, 0x4D, 0x43, 0x56, 0x56, 0x4D, 0x78, 0x49, 0x44, 0x41, 0x65, 0x42,
    0x67, 0x4E, 0x56, 0x0D, 0x0A, 0x42, 0x41, 0x6F, 0x54, 0x46, 0x31, 0x4A, 0x54, 0x51, 0x53, 0x42,
    0x45, 0x59, 0x58, 0x52, 0x68, 0x49, 0x46, 0x4E, 0x6C, 0x59, 0x33, 0x56, 0x79, 0x61, 0x58, 0x52,
    0x35, 0x4C, 0x43, 0x42, 0x4A, 0x62, 0x6D, 0x4D, 0x75, 0x4D, 0x53, 0x34, 0x77, 0x4C, 0x41, 0x59,
    0x44, 0x56, 0x51, 0x51, 0x4C, 0x45, 0x79, 0x56, 0x54, 0x5A, 0x57, 0x4E, 0x31, 0x63, 0x6D, 0x55,
    0x67, 0x55, 0x32, 0x56, 0x79, 0x0D, 0x0A, 0x64, 0x6D, 0x56, 0x79, 0x49, 0x45, 0x4E, 0x6C, 0x63,
    0x6E, 0x52, 0x70, 0x5A, 0x6D, 0x6C, 0x6A, 0x59, 0x58, 0x52, 0x70, 0x62, 0x32, 0x34, 0x67, 0x51,
    0x58, 0x56, 0x30, 0x61, 0x47, 0x39, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4D, 0x49, 0x47, 0x62, 0x4D,
    0x41, 0x30, 0x47, 0x43, 0x53, 0x71, 0x47, 0x53, 0x49, 0x62, 0x33, 0x44, 0x51, 0x45, 0x42, 0x41,
    0x51, 0x55, 0x41, 0x41, 0x34, 0x47, 0x4A, 0x0D, 0x0A, 0x41, 0x44, 0x43, 0x42, 0x68, 0x51, 0x4A,
    0x2B, 0x41, 0x4A, 0x4C, 0x4F, 0x65, 0x73, 0x47, 0x75, 0x67, 0x7A, 0x35, 0x61, 0x71, 0x6F, 0x6D,
    0x44, 0x56, 0x36, 0x77, 0x6C, 0x41, 0x58, 0x59, 0x4D, 0x72, 0x61, 0x36, 0x4F, 0x4C, 0x44, 0x66,
    0x4F, 0x36, 0x7A, 0x56, 0x34, 0x5A, 0x46, 0x51, 0x44, 0x35, 0x59, 0x52, 0x41, 0x55, 0x63, 0x6D,
    0x2F, 0x6A, 0x77, 0x6A, 0x69, 0x69, 0x6F, 0x49, 0x49, 0x0D, 0x0A, 0x30, 0x68, 0x61, 0x47, 0x4E,
    0x31, 0x58, 0x70, 0x73, 0x53, 0x45, 0x43, 0x72, 0x58, 0x5A, 0x6F, 0x67, 0x5A, 0x6F, 0x46, 0x6F,
    0x6B, 0x76, 0x4A, 0x53, 0x79, 0x56, 0x6D, 0x49, 0x6C, 0x5A, 0x73, 0x69, 0x41, 0x65, 0x50, 0x39,
    0x34, 0x46, 0x5A, 0x62, 0x59, 0x51, 0x48, 0x5A, 0x58, 0x41, 0x54, 0x63, 0x58, 0x59, 0x2B, 0x6D,
    0x33, 0x64, 0x4D, 0x34, 0x31, 0x43, 0x4A, 0x56, 0x70, 0x68, 0x49, 0x0D, 0x0A, 0x75, 0x52, 0x32,
    0x6E, 0x4B, 0x52, 0x6F, 0x54, 0x4C, 0x6B, 0x6F, 0x52, 0x57, 0x5A, 0x77, 0x65, 0x46, 0x64, 0x56,
    0x4A, 0x56, 0x43, 0x78, 0x7A, 0x4F, 0x6D, 0x6D, 0x43, 0x73, 0x5A, 0x63, 0x35, 0x6E, 0x47, 0x31,
    0x77, 0x5A, 0x30, 0x6A, 0x6C, 0x33, 0x53, 0x33, 0x57, 0x79, 0x42, 0x35, 0x37, 0x41, 0x67, 0x4D,
    0x42, 0x41, 0x41, 0x45, 0x77, 0x44, 0x51, 0x59, 0x4A, 0x4B, 0x6F, 0x5A, 0x49, 0x0D, 0x0A, 0x68,
    0x76, 0x63, 0x4E, 0x41, 0x51, 0x45, 0x43, 0x42, 0x51, 0x41, 0x44, 0x66, 0x67, 0x42, 0x6C, 0x33,
    0x58, 0x37, 0x68, 0x73, 0x75, 0x79, 0x77, 0x34, 0x6A, 0x72, 0x67, 0x37, 0x48, 0x46, 0x47, 0x6D,
    0x68, 0x6B, 0x52, 0x75, 0x4E, 0x50, 0x48, 0x6F, 0x4C, 0x51, 0x44, 0x51, 0x43, 0x59, 0x43, 0x50,
    0x67, 0x6D, 0x63, 0x34, 0x52, 0x4B, 0x7A, 0x30, 0x56, 0x72, 0x32, 0x4E, 0x36, 0x57, 0x33, 0x0D,
    0x0A, 0x59, 0x51, 0x4F, 0x32, 0x57, 0x78, 0x5A, 0x70, 0x4F, 0x38, 0x5A, 0x45, 0x43, 0x41, 0x79,
    0x49, 0x55, 0x77, 0x78, 0x72, 0x6C, 0x30, 0x6E, 0x48, 0x50, 0x6A, 0x58, 0x63, 0x62, 0x4C, 0x6D,
    0x37, 0x71, 0x74, 0x39, 0x63, 0x75, 0x7A, 0x6F, 0x76, 0x6B, 0x32, 0x43, 0x32, 0x71, 0x55, 0x74,
    0x4E, 0x38, 0x69, 0x44, 0x33, 0x7A, 0x56, 0x39, 0x2F, 0x5A, 0x48, 0x75, 0x4F, 0x33, 0x41, 0x42,
    0x63, 0x0D, 0x0A, 0x31, 0x2F, 0x70, 0x33, 0x79, 0x6A, 0x6B, 0x57, 0x57, 0x57, 0x38, 0x4F, 0x36,
    0x74, 0x4F, 0x31, 0x67, 0x33, 0x39, 0x4E, 0x54, 0x55, 0x4A, 0x57, 0x64, 0x72, 0x54, 0x4A, 0x58,
    0x77, 0x54, 0x34, 0x4F, 0x50, 0x6A, 0x72, 0x30, 0x6C, 0x39, 0x31, 0x58, 0x38, 0x31, 0x37, 0x2F,
    0x4F, 0x57, 0x4F, 0x67, 0x48, 0x7A, 0x38, 0x55, 0x41, 0x3D, 0x3D, 0x0D, 0x0A, 0x2D, 0x2D, 0x2D,
    0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x43, 0x45, 0x52, 0x54, 0x49, 0x46, 0x49, 0x43, 0x41, 0x54,
    0x45, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0D, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
extern unsigned char D_0068B540[];
extern unsigned char D_0068AF30[]; /* the part of the reply just received */

void func_00574C70(void);
void func_00574DB0(void);
void func_00574D40(void);
int sceHTTPSInitCertFromMemory(int a, int n, CaData *ca, int b, int c);
void sceHTTPSetMallocFunction(void (*f)(void));
void sceHTTPSetReallocFunction(void (*f)(void));
void sceHTTPSetFreeFunction(void (*f)(void));
void sceHTTPDestroy(struct sceHTTPClient *client);
int sceHTTPFreeAuthList(struct sceHTTPAuthList *list);
void sceHTTPFreeHeaderList(struct sceHTTPHeaderList *list);
void sceHTTPFreeURI(struct sceHTTPParsedURI *uri);
unsigned int strlen(const char *s);
int sceHTTPAbort(struct sceHTTPClient *client);
int sceHTTPOpen(struct sceHTTPClient *client);
int sceHTTPRequest(struct sceHTTPClient *client);
int sceHTTPClose(struct sceHTTPClient *client);
int sceHTTPGetClientError(struct sceHTTPClient *client);
/* Looks for a byte only Shift-JIS starts a character with (0x81-0xA0, not 0x8E) and remembers the answer. */
int is_sjis(CpHttp *http, unsigned char *s, int n);
void http_test_proc(CpHttp *http);
extern void (*jtbl_00719EF0[])(CpHttp *http); /* http_test_00 to http_test_20 */
/* libhttp's open and request callbacks: store their result in the byte given as the argument */
void Http_StoreOptionResult(int unused, unsigned char value, unsigned char *dst);
void func_00712A90(int unused, unsigned char value, unsigned char *dst);
struct sceHTTPHeaderList *sceHTTPAddHeaderList(struct sceHTTPHeaderList *list, const char *name, const char *value);
void SetSendCommand(unsigned char *buf, int cmd);
void SetSendData16(unsigned char *buf, unsigned short v);
void SetSendStringData2(unsigned char *buf, char *data, unsigned short len);
int lbs_encode_ex(unsigned char *dst, char *src, int key, int n, int seed);
CpLocations *sceHTTPParseLocations(CpResponse *response);
void sceHTTPFreeLocations(CpLocations *loc);
void func_00575110(unsigned char *dst, char *src);
void func_00575690(char *dst, unsigned char *src);
int sceHTTPFreeAuthInfo(struct sceHTTPAuthInfo *info);
struct sceHTTPAuthInfo *sceHTTPParseAuthInfo(CpResponse *response);
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *client, struct sceHTTPAuthInfo *info, CpDigest *digest, int flags);
struct sceHTTPAuthList *sceHTTPParseAuth(CpResponse *response);
int sceHTTPCleanUpResponse(struct sceHTTPClient *client);
int sceHTTPSetOption(struct sceHTTPClient *client, int option, ...);
int sceHTTPSetBasicAuth(struct sceHTTPClient *client, char *user, char *password, int proxy);
int sceHTTPSetDigestAuth(struct sceHTTPClient *client, CpDigest *digest, int proxy);


/* Starts the browser's fetching when the browser opens (Browser_Start calls it): clears the header lists and the
   transfer slot, starts libhttp (Sony's web library) with the browser's own memory functions (it takes its memory
   from the browser's heap, the memory the browser hands out to itself) and loads the one certificate (the text that
   proves a secure server is the real one) HTTPS checks servers against. Out: 0, or -1 when libhttp or the certificate
   fails. In File 1, func_00574C70, func_00574DB0 and func_00574D40 are the address names of BsMemAlloc, BsMemRealloc
   and BsMemFree (the #defines at the top give File 2 those names).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int HttpTaskInitialize(void) {
    CaData ca;

    /* No headers yet, an empty slot. */
    gHttpPragmaHeader = 0;
    gHttpCacheControlHeader = 0;
    gHttpTypeHeader = 0;
    gHttpLengthHeader = 0;
#ifdef VERSION_F2_PAL
    gHttpLanguageHeader = 0;
#endif
    memset(&gBrowserWork->http[0], 0, sizeof(CpHttp));
    CpInetHttpInitialize();
    Browser_InitHeap();
    /* libhttp takes its memory from the browser's heap. */
    sceHTTPSetMallocFunction(func_00574C70);
    sceHTTPSetReallocFunction(func_00574DB0);
    sceHTTPSetFreeFunction(func_00574D40);
    if (sceHTTPInit() < 0) {
        return -1;
    }
    /* The certificate for HTTPS: D_00719AF0, the 1,024 bytes of text above ("-----BEGIN CERTIFICATE-----"...). */
    ca.data = D_00719AF0;
    ca.size = get_CA_size();
    return -(sceHTTPSInitCertFromMemory(0, 1, &ca, 0, 0) < 0);
}

/* Hands out the free transfer slot, cleared and set to run the states from state 0. Out: the slot, or 0 when it is in
   use. Runs when the browser asks for a page or a picture (start_page_request, bs_request_set_task_image).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
CpHttp *HttpTaskPull(void) {
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &gBrowserWork->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            memset(http, 0, sizeof(CpHttp));
            http->used = 1;
            http->run = http_test_proc;
            http->index = i;
            return http;
        }
    }
    return 0;
}

/* Says whether the transfer slot is free (1) or in use (0). Runs once a frame while the browser has requests waiting
   (BrowserReq_UpdateAll calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int HttpTaskPullCheck(void) {
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &gBrowserWork->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            return 1;
        }
    }
    return 0;
}

/* Runs a transfer for one frame: calls the handler of its state, from the table of state handlers (jtbl_00719EF0, in
   state order, 0 to 20). HttpTaskPull sets it as the transfer's frame function.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_proc(CpHttp *http) {
    jtbl_00719EF0[http->state](http);
}

/* One of the two functions libhttp calls with an answer: the one it calls when opening a connection finishes (state 3
   hands it over as libhttp's option 0x17, 23). It stores the answer (0 done, 1 waiting, -1 failed) in the given byte,
   the transfer's result. The answer arrives as a number from 0 to 255, so -1 arrives as 255; the transfer's result
   byte is read back as a number that can be below 0, so it reads -1 again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Http_StoreOptionResult(int unused, unsigned char value, unsigned char *dst) {
    *dst = value;
}

/* The other function libhttp calls with an answer: the one it calls when sending a request finishes (state 3 hands it
   over as libhttp's option 0xA, 10). It stores the answer (0 done, 1 waiting, -1 failed) in the given byte, the
   transfer's result, as Http_StoreOptionResult does. Its name is still its address: no name is known for it yet.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00712A90(int unused, unsigned char value, unsigned char *dst) {
    *dst = value;
}

/* Checks whether a page is already in Shift-JIS (the Japanese text form the game draws) rather than EUC (another form
   servers send): looks for a byte that starts a Shift-JIS character (0x81-0x8D or 0x8F-0xA0) in the first n bytes. Out:
   1 when it finds one, else 0; the answer is also kept in the transfer. Runs when a page has been read, before it is
   turned to Shift-JIS (state 0 for a disc or memory page, func_00714A40 for one from the lobby server, http_test_06).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int is_sjis(CpHttp *http, unsigned char *s, int n) {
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

/* State 9, after a page arrives: frees the password lists, the headers, the libhttp client and the parsed addresses,
   then goes to state 10.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_09(CpHttp *http) {
    if (http->auth_list != 0) {
        sceHTTPFreeAuthList(http->auth_list);
    }
    if (http->auth_info != 0) {
        sceHTTPFreeAuthInfo(http->auth_info);
    }
    http->auth_list = 0;
    http->auth_info = 0;
    /* The four extra headers. */
    if (gHttpPragmaHeader != 0) {
        sceHTTPFreeHeaderList(gHttpPragmaHeader);
    }
    if (gHttpCacheControlHeader != 0) {
        sceHTTPFreeHeaderList(gHttpCacheControlHeader);
    }
    if (gHttpTypeHeader != 0) {
        sceHTTPFreeHeaderList(gHttpTypeHeader);
    }
    if (gHttpLengthHeader != 0) {
        sceHTTPFreeHeaderList(gHttpLengthHeader);
    }
#ifdef VERSION_F2_PAL
    if (gHttpLanguageHeader != 0) {
        sceHTTPFreeHeaderList(gHttpLanguageHeader);
    }
#endif
    gHttpPragmaHeader = 0;
    gHttpCacheControlHeader = 0;
    gHttpTypeHeader = 0;
    gHttpLengthHeader = 0;
#ifdef VERSION_F2_PAL
    gHttpLanguageHeader = 0;
#endif
    if (http->headers != 0) {
        sceHTTPFreeHeaderList(http->headers);
    }
    http->headers = 0;
    /* The client and the three addresses (the page's and the two proxies'). */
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

/* State 18: reads a room file named by its number (the address from its 10th character) into the page buffer, then goes
   on.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_18(CpHttp *http) {
    http->len = read_room_file_by_number(atoi(http->url + 9), http->buf);
    http->state++;
}

/* State 10: the transfer finished. Marks the slot done (2) and turns the network-problem checks back on.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_10(CpHttp *http) {
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

/* State 12: the transfer failed. Marks the slot done (2) and turns the network-problem checks back on.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_12(CpHttp *http) {
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

/* State 15: a transfer through the lobby server finished. Marks the slot done (2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_15(CpHttp *http) {
    http->used = 2;
}

/* State 17: a transfer through the lobby server failed. Marks the slot done (2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_17(CpHttp *http) {
    http->used = 2;
}

/* State 11, after an error: frees what the transfer had set up, as far as error_stage says it got (each stage runs on
   into the one below), turns libhttp's error into the browser's error number (1 to 8), and goes to state 12.
     error_stage 4: the request was being sent: stop it. 3: close the connection. 2: free the password lists, read
     libhttp's error, free the headers and the client. 1: free the addresses.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_11(CpHttp *http) {
    int code;

    code = 0;
    switch (http->error_stage) {
    case 4:
        sceHTTPAbort(http->client);
    case 3:
        /* Runs on from stage 4. */
        sceHTTPClose(http->client);
    case 2:
        /* Runs on from stage 3. */
        if (http->auth_list != 0) {
            sceHTTPFreeAuthList(http->auth_list);
        }
        if (http->auth_info != 0) {
            sceHTTPFreeAuthInfo(http->auth_info);
        }
        http->auth_list = 0;
        http->auth_info = 0;
        /* libhttp's error number becomes the browser's (1 to 8): 1 the library failed in itself (a thread or memory
           could not be had, a bad request, the page could not be written, or any other); 2 sending or receiving failed
           (also no line could be made, the connection failed, or a request was already running); 3 the request took
           too long; 4 the server's name was not found; 5 the secure (HTTPS) line could not be opened; 6 the request
           was stopped; 7 the answer is not a web answer; 8 the page is shorter or longer than it said. */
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
        if (gHttpPragmaHeader != 0) {
            sceHTTPFreeHeaderList(gHttpPragmaHeader);
        }
        if (gHttpCacheControlHeader != 0) {
            sceHTTPFreeHeaderList(gHttpCacheControlHeader);
        }
        if (gHttpTypeHeader != 0) {
            sceHTTPFreeHeaderList(gHttpTypeHeader);
        }
        if (gHttpLengthHeader != 0) {
            sceHTTPFreeHeaderList(gHttpLengthHeader);
        }
#ifdef VERSION_F2_PAL
        if (gHttpLanguageHeader != 0) {
            sceHTTPFreeHeaderList(gHttpLanguageHeader);
        }
#endif
        gHttpPragmaHeader = 0;
        gHttpCacheControlHeader = 0;
        gHttpTypeHeader = 0;
        gHttpLengthHeader = 0;
#ifdef VERSION_F2_PAL
        gHttpLanguageHeader = 0;
#endif
        if (http->headers != 0) {
            sceHTTPFreeHeaderList(http->headers);
        }
        http->headers = 0;
        sceHTTPDestroy(http->client);
    case 1:
        /* Runs on from stage 2. */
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
    /* The browser's error number is kept in error_stage, no longer needed. */
    http->error_stage = code;
    http->state = 0xC;
}

/* State 0: picks where the page comes from by the start of its address (BsUrlSchemeGet): 1 a file on the disc, 4 one of
   the three pages kept in memory, 6 a room file, 5 the lobby server, 2 a web server, 3 a secure (HTTPS) web server. A
   file or memory page is copied into the buffer at once (converted to Shift-JIS when asked); the network ones need the
   network up first. An unknown start ends with error 1.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_00(CpHttp *http) {
    char path[256];
    int size;
    int n;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0xB);
        return;
    }
    switch ((unsigned char)BsUrlSchemeGet(http->url)) {
    case 1:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
        strncpy(path, http->url + 7, 0xFF);         /* one more slash */
#else
        /* A file on the disc: read it into the buffer (cut to fit) and finish. */
        strncpy(path, http->url + 6, 0xFF);
#endif
        path[0xFF] = 0;
        SlashToBackslash(path);
        size = flFileLength(path);
        if (size == 0) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            if (http->buf_size <= size) {
                size = http->buf_size - 1;
            }
            flFileRead(path, http->buf, size);
            http->buf[size] = 0;
            http->len = size;
            if (http->convert) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
                if (!is_sjis(http, http->buf, size)) {
                    euc_string_to_sjis_in_place(http->buf);
                }
#endif
                http->len = strlen((char *)http->buf);
            }
            http->state = 0xA;
        }
        break;
    case 6:
        /* A room file: state 18. */
        http->state = 0x12;
        http->step = 0;
        break;
    case 4:
        /* A page in memory (0 to 2): copy it into the buffer and finish. */
        n = atoi(http->url + 9);
        if (n < 0 || n >= 3) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            size = strlen(gBrowserWork->mem_files[n]);
            if (size == 0) {
                CP_HTTP_END(http, 1, 0, 0xB);
            } else {
                if (http->buf_size <= size) {
                    size = http->buf_size - 1;
                }
                memcpy(http->buf, gBrowserWork->mem_files[n], size);
                http->buf[size] = 0;
                http->len = size;
                if (http->convert) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
                    if (!is_sjis(http, http->buf, size)) {
                        euc_string_to_sjis_in_place(http->buf);
                    }
#endif
                    http->len = strlen((char *)http->buf);
                }
                http->state = 0xA;
            }
        }
        break;
    case 5:
        /* The lobby server: state 13, once the network is up. */
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->state = 0xD;
            http->step = 0;
        }
        break;
    case 2:
        /* A web server (HTTP) or a secure one (HTTPS): state 1, once the network is up. */
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->https = 0;
            http->state++;
            http->step = 0;
        }
        break;
    case 3:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->https = 1;
            http->state++;
            http->step = 0;
        }
        break;
    default:
        CP_HTTP_END(http, 1, 0, 0xB);
        break;
    }
}

/* State 7, once the answer's head arrives: closes the connection and reads the status the server sent. A redirection
   (300 to 303, 305 or 307: the page has moved) is not fetched here: the new address is kept and the transfer ends with
   code 0x12 (18), so the browser asks for it. 401 and 407 (a password needed, by the server or by the proxy, a
   go-between server the line passes through) go to state 8 when a name and password are known; an error status is
   noted; then it checks the server's proof that it took the password (its Authentication-Info line).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_07(CpHttp *http) {
    CpLocations *loc;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 3, 0xB);
        return;
    }
    /* Close the connection. */
    if (sceHTTPClose(http->client) < 0) {
        CP_HTTP_END(http, 8, 2, 0xB);
        return;
    }
    http->http_error = 0;
    switch (http->response->status) {
    case 300:
    case 301:
    case 302:
    case 303:
    case 307:
    case 305:
        /* Redirection: copy the new address into the transfer and end with code 0x12 (moved). */
        loc = sceHTTPParseLocations(http->response);
        if (loc == 0) {
            CP_HTTP_END(http, 7, 2, 0xB);
            return;
        }
        func_00575110(http->buf, loc->url);
        Url_ClearBase();
        func_00575690(http->url, http->buf);
        Url_ClearBase();
        sceHTTPFreeLocations(loc);
        CP_HTTP_END(http, 0x12, 2, 0xB);
        return;
    case 407:
        /* Password needed: answer it in state 8, or end when none is known. */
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
        /* An error page: note it and skip state 8. */
        http->http_error = 1;
        http->state += 2;
        break;
    default:
        http->state += 2;
        break;
    }
    /* Check the server's proof that it knew the password (Digest). */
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
    /* Free the old password challenge. */
    if (http->auth_list != 0) {
        if (sceHTTPFreeAuthList(http->auth_list) < 0) {
            http->auth_list = 0;
            CP_HTTP_END(http, 0xD, 2, 0xB);
            return;
        }
        http->auth_list = 0;
    }
}

/* State 8: answers the server's or the proxy's password challenge, Basic (name and password as they are) or Digest (a
   scrambled proof), then goes back to state 3 to send the request again.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_08(CpHttp *http) {
    short status;
    int method;

    status = http->response->status;
    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    /* Read the challenge and clear the old answer. */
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
    /* GET (1) or POST (3), as Digest needs it. */
    switch (http->method) {
    case 1:
        method = 1;
        break;
    case 2:
        method = 3;
        break;
    }
    if (http->auth_list->type == 0) {
        /* Basic (type 0): hand over the name and password. */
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
        /* Digest: fill in the proof's parts from the challenge. */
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
        /* A number of our own for the proof (from the server's date and a random number). */
        if (http->digest.qop != 0) {
            int seed = http->response->date;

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
    /* Send again; forget the names and passwords. */
    http->state = 3;
    http->step = 1;
    http->proxy_user = 0;
    http->proxy_password = 0;
    http->user = 0;
    http->password = 0;
}

/* State 3: sets the request up. Step 0 sets its address, GET or POST, the form data and its headers, the browser's
   name, the time limits, the answer functions and the proxy; step 1 adds the Referer (the page it came from) and the
   no-cache headers. Any failure ends with error 3. libhttp's settings are set by number (sceHTTPSetOption): 2 GET or
   POST, 3 the address, 4 the proxy, 5 header lines, 6 the form data, 0 the browser's name, 7, 8 and 0x15 (21) time
   limits, 9 and 0x16 (22) 0 to make sending and opening run alongside the game, 0xA (10) and 0x17 (23) the answer
   functions, 0xE (14) 0 for no special HTTPS settings, 0x13 (19) a header line to leave out.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_03(CpHttp *http) {
    int version;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    /* GET (1) or POST (3); anything else fails. */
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
        /* POST: leave out libhttp's own "Content-Length" line (D_0071FB40), say the data is a form ("Content-Type:
           application/x-www-form-urlencoded", D_0071FB50 and D_0071FB60), and send it (or "Content-Length: 0",
           D_0071FB88, when there is none). */
        if (version == 3) {
            if (sceHTTPSetOption(http->client, 0x13, D_0071FB40) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((gHttpTypeHeader = sceHTTPAddHeaderList(0, D_0071FB50, D_0071FB60)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, gHttpTypeHeader, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (strlen(http->post) == 0) {
                if ((gHttpLengthHeader = sceHTTPAddHeaderList(0, D_0071FB40, D_0071FB88)) == 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
                if (sceHTTPSetOption(http->client, 5, gHttpLengthHeader, 2) < 0) {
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
        /* The browser's name ("KDDI/Multi-Matching-BB_Browser", D_0071FB90) and the three time limits, 60 (0x3C)
           each: option 21 counts in seconds, so the connection may take a minute; libhttp's list does not give
           options 7 and 8 a unit. */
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
        /* The functions libhttp calls with its answers. */
        if (sceHTTPSetOption(http->client, 0xA, func_00712A90, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x16, 0) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x17, Http_StoreOptionResult, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        /* The proxy to go through, when one is set. */
        if (http->https) {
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
#ifdef VERSION_F2_PAL
        if ((gHttpLanguageHeader = sceHTTPAddHeaderList(0, gHttpAcceptLanguage, gHttpLanguages[gAppLanguage])) == 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 5, gHttpLanguageHeader, 2) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
#endif
        /* Step 1: the page it came from (a "Referer" line, D_0071FBB0). */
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
        /* Ask that no stored copy be sent: "Pragma: no-cache" and "Cache-Control: no-cache" (D_0071FBB8, D_0071FBD0,
           with D_0071FBC0 "no-cache"). */
        if (http->no_cache) {
            if ((gHttpPragmaHeader = sceHTTPAddHeaderList(0, D_0071FBB8, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, gHttpPragmaHeader, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((gHttpCacheControlHeader = sceHTTPAddHeaderList(0, D_0071FBD0, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, gHttpCacheControlHeader, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        http->state++;
        http->step = 0;
        break;
    }
}

/* State 13: fetches the page through the lobby server instead: sends the address, or for a POST the address and each
   form field (split at '&'), scrambled with the server's key (lbs_encode_ex). Then waits in state 14. A stopped
   transfer, or a method other than GET or POST, ends with error 0x11 (17) and goes to state 16.
   Words: D_0068B540 is the lobby connection's send buffer (send_work, its File 2 name); D_0064C690 is the lobby
   connection's receive state: unk_E the number the scrambling starts from, unk_D the lobby request's state (1
   waiting, 2 failed, 0 done).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_13(CpHttp *http) {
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
        /* GET: send the address after its 10-character start. */
        SetSendCommand(D_0068B540, LOBBY_CMD_HTTP_GET);
        SetSendStringData2(D_0068B540, http->url + 0xA, strlen(http->url) - 0xA);
        SetSendCommandLen(D_0068B540);
        Write_Socket(D_0068B540);
        break;
    case 2: {
        /* POST: send the address, then the number of fields and each field, all scrambled. The message is built in
           the browser's work memory 0x1A000 bytes (106,496) in, the scrambled text 0x29000 (167,936) in. */
        unsigned char *send = (unsigned char *)gBrowserWork + 0x1A000;
        unsigned char *code = (unsigned char *)gBrowserWork + 0x29000;
        int key;
        int r;
        char *q;
        char *p;
        unsigned short len;
        char *start;

        SetSendCommand(send, LOBBY_CMD_HTTP_POST);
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
    /* Mark the lobby request as waiting and note which transfer waits. */
    D_0064C690.unk_D = 1;
    http->state++;
    gHttpLobbyTransfer = http;
}

/* State 14: waits for the lobby server's answer. When the lobby's two-minute wait for an answer runs out (the lobby's
   answer timer D_0062EB70 goes below 0; start_request_timeout sets it) or the transfer was stopped, marks the lobby
   request failed (D_0064C690.unk_D = 2, the lobby connection's request state) and ends with error 0x11 (state 16).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_14(CpHttp *http) {
    if (D_0062EB70[0] < 0) {
        D_0064C690.unk_D = 2;
        http->error = 0x11;
        http->error_stage = 0;
        http->state = 0x10;
        return;
    } else if (http->abort) {
        D_0064C690.unk_D = 2;
        http->error = 0x11;
        http->error_stage = 0;
        http->state = 0x10;
        return;
    }
}

/* Takes in one part of the lobby server's answer to state 13 (the lobby client calls it as each part comes,
   lobby_client_cnet_small.c). Parts of 0x600 bytes come while more follow; the last brings the rest of the announced
   length. The buffer always keeps a byte for the end mark. With the last part the transfer goes on; when the server
   said it failed (D_0068B538), it ends with error 0x11. Else it drops the first record (two bytes of length, then the
   data) and keeps the second as the page, converted to Shift-JIS when asked. Its name is still its address: no name is
   known for it yet.
   Words: D_0064C690 is the lobby connection's receive state (status: 2 or more while more parts follow, 1 for the
   last; unk_D the lobby request's state, 0 done); D_0068AF30 is its receive buffer (recv_work, its File 2 name), with
   the announced length at D_0068B534 and D_0068B535 and the server's failure mark at D_0068B538.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00714A40(void) {
    unsigned short n;
    CpHttp *http;
    unsigned short k;
    unsigned char *p;

    http = gHttpLobbyTransfer;
    /* How much this part brings. */
    if (D_0064C690.status >= 2) {
        n = 0x600;
    } else {
        n = D_0068B534[0] << 8;
        n += D_0068B535[0];
        n -= http->len;
    }
    if (http->buf_size - http->len <= n) {
        n = http->buf_size - http->len - 1;
    }
    /* Add it to the buffer. */
    memcpy(http->buf + http->len, D_0068AF30, n);
    http->len += n;
    http->buf[http->len] = 0;
    /* The last part: check the answer and keep the page. */
    if (D_0064C690.status == 1) {
        D_0064C690.unk_D = 0;
        http->state++;
        if (D_0068B538[0] != 0) {
            CP_HTTP_END(http, 0x11, 0, 0x10);
        } else {
            k = http->buf[0] << 8;
            k += http->buf[1];
            p = http->buf + (k + 2);
            n = p[0] << 8;
            n += p[1];
            memmove(http->buf, p + 2, n);
            http->len = n;
            if (http->convert != 0) {
                if (is_sjis(http, http->buf, http->len) == 0) {
                    euc_string_to_sjis_in_place(http->buf);
                }
                http->len = strlen((char *)http->buf);
            }
        }
    }
}

/* State 4: opens the connection. Step 0 asks libhttp to open it; step 1 waits for libhttp's answer (up to 3,600 frames,
   two minutes at 30 frames a second); steps 2 and 3 wait a frame each and go to state 5. When the transfer is stopped
   (step 10) or the time runs out (step 11), it waits for libhttp to give up and ends with error 0x11 or 6.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_04(CpHttp *http) {
    switch (http->step) {
    case 0:
        if (http->abort) {
            CP_HTTP_END(http, 0x11, 2, 0xB);
            return;
        }
        http->step++;
        http->timer = 0xE10;
        http->result = 1;
        if (sceHTTPOpen(http->client) < 0) {
            CP_HTTP_END(http, 4, 3, 0xB);
            return;
        }
        return;
    case 1:
        /* Waiting: stop when asked or when time runs out; else nudge libhttp and read its answer. */
        if (http->abort) {
            sceHTTPAbort(http->client);
            http->step = 0xA;
            http->timer = 0;
            return;
        }
        if (http->timer-- < 0) {
            sceHTTPAbort(http->client);
            http->step = 0xB;
            http->timer = 0;
            return;
        }
        CpInetHttpSignalThread();
        switch (http->result) {
        case 0:
            http->step++;
            http->timer = 0;
            return;
        case 1:
            return;
        case -1:
            http->step = 0;
            http->timer = 0;
            CP_HTTP_END(http, 4, 3, 0xB);
            return;
        }
        break;
    case 2:
        http->step++;
        http->timer = 0;
        return;
    case 3:
        /* Opened: send the request next. */
        http->state++;
        http->step = 0;
        http->timer = 0;
        http->unk_44 = 0;   /* a 2-byte place in the transfer that nothing else uses (its use is not known yet) */
        return;
    case 10:
        /* Stopped: wait for libhttp, then end. */
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        break;
    case 11:
        /* Out of time: wait for libhttp, then end. */
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        }
        break;
    }
}

/* State 5: sends the request. Step 0 asks libhttp to send it; step 1 waits for libhttp's answer (up to 3,600 frames,
   two minutes at 30 frames a second); steps 2 and 3 wait a frame each and go on. When the transfer is stopped (step 10)
   or the time runs out (step 11), it waits for libhttp to give up and ends with error 0x11 or 6.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void http_test_05(CpHttp *http) {
    switch (http->step) {
    case 0:
        if (http->abort) {
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        http->step++;
        http->timer = 0xE10;
        http->result = 1;
        if (sceHTTPRequest(http->client) < 0) {
            CP_HTTP_END(http, 5, 3, 0xB);
            return;
        }
        return;
    case 1:
        /* Waiting: stop when asked or when time runs out; else nudge libhttp and read its answer. */
        if (http->abort) {
            sceHTTPAbort(http->client);
            http->step = 0xA;
            http->timer = 0;
            return;
        }
        if (http->timer-- < 0) {
            sceHTTPAbort(http->client);
            http->step = 0xB;
            http->timer = 0;
            return;
        }
        CpInetHttpSignalThread();
        switch (http->result) {
        case 0:
            http->step++;
            http->timer = 0;
            return;
        case 1:
            return;
        case -1:
            http->step = 0;
            http->timer = 0;
            CP_HTTP_END(http, 5, 3, 0xB);
            return;
        }
        break;
    case 2:
        http->step++;
        http->timer = 0;
        return;
    case 3:
        /* Sent: read the answer next. */
        http->state++;
        http->step = 0;
        http->timer = 0;
        return;
    case 10:
        /* Stopped: wait for libhttp, then end. */
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        break;
    case 11:
        /* Out of time: wait for libhttp, then end. */
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        }
        break;
    }
}
