/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_SetUrl SFTST_SetTstFlg

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *dst, const char *src, u32 n);
void *memmove(void *dst, const void *src, u32 n);

void Url_Copy(char *dst, const char *src);

#pragma rodata on
extern char gScriptSchemes_0[12];
#pragma rodata off

s32 Url_Compare(const char *url, const char *other);

void Url_Copy(char *dst, const char *src);


/* Points work's URL at url (its callers pass gBrowserWork). */
// src: MH2 0x00730AD0
// src: MH1-SYM 0x001EC978
void Browser_SetUrl(BrowserWork *w, char *url) {
    w->url = url;
}

void Url_SetBase(char *url);

void Url_ClearBase(void);

char *Url_PathEnd(char *pos);

char *Url_LastSlash(char *start, char *end);

char *Url_LastDot(char *start, char *end);

char *Url_FindPath(char *pos, char *end);

char *Url_FindSlash(char *pos, char *end);

char *Url_FindDoubleSlash(char *pos, char *end);

char *Url_FindCurrentDir(char *pos, char *end);

char *Url_FindParentDir(char *pos, char *end);

char *Url_Combine(char *base, char *url, s32 isBase);

char *Url_Resolve(char *base, char *url);

void Str_ToLower(char *str);

s32 Url_SpecialScheme(const char *url);

s32 Url_GetScheme(const char *url);

s32 Url_FileType(char *url);

s32 Url_Escape(char *dst, u8 *src);

u32 Sjis_ToEuc(u32 code);

u32 Euc_ToSjis(u32 code);

void Str_SjisToEuc(u8 *str);

void Str_EucToSjis(u8 *str);
