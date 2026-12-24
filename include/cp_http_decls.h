/* BOTH GAMES | include > cp_http_decls.h */
#ifndef CP_HTTP_DECLS_H
#define CP_HTTP_DECLS_H

#include "common.h"
#include "nethttp/cp_http.h"

extern CpHttp *gHttpLobbyTransfer; /* the transfer waiting for the lobby server's answer (states 13 and 14) */
extern signed char D_0068B538[];
void Browser_InitHeap(void);
int sceHTTPInit(void);
int BsUrlSchemeGet(char *url);
void euc_string_to_sjis_in_place(unsigned char *buf);
int flFileLength(char *path);
int flFileRead(char *name, void *buf, int size);
extern const char D_0071FB40[]; /* "Content-Length" */
extern const char D_0071FB50[]; /* "Content-Type" */
extern const char D_0071FB60[]; /* "application/x-www-form-urlencoded" */
extern const char D_0071FB88[]; /* "0" */
extern const char D_0071FB90[]; /* the user agent */
extern const char D_0071FBB0[]; /* "Referer" */
extern const char D_0071FBB8[];
extern const char D_0071FBC0[]; /* "no-cache" */
extern const char D_0071FBD0[]; /* "Cache-Control" */
extern const char D_0071FBE0[];
extern int D_0062EB70[];
void *memmove(void *d, const void *s, unsigned int n);
int atoi(const char *s);
void *strncpy();
int CpInetInterfaceProblemEnable(int on);
void SetSendCommandLen(unsigned char *buf);
void SetSendStringData(unsigned char *buf, unsigned char *data, unsigned short len);
void Write_Socket(unsigned char *buf);
void Url_ClearBase(void);
extern unsigned char D_0068B534[], D_0068B535[]; /* the length the server announced, big-endian */
typedef struct CpWork {
char unk_00000[0x4DB5C];
char *mem_files[3];
char unk_4DB68[0x1D54];
CpHttp http[1];
} CpWork;
typedef struct {
unsigned int status;
char unk_4[0x9];
unsigned char unk_D;
unsigned short unk_E;
} CpRecv;
extern CpWork *gBrowserWork;
extern CpRecv D_0064C690;

#endif
