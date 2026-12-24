/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * URL percent-encoding and decoding (sceurl.c).
 */

#ifndef SCEURL_H
#define SCEURL_H

#ifdef __cplusplus
extern "C" {
#endif

char *sceURLEscape(const char *str);
char *sceURLLibEscapeN(const unsigned char *s, int n);
char *sceURLUnescape(const char *escaped);

#ifdef __cplusplus
}
#endif

#endif
