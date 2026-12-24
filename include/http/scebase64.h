/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * BASE64 encoder and line decoder of the HTTP library (scebase64.c).
 */

#ifndef SCEBASE64_H
#define SCEBASE64_H

int sceBASE64Encoder(unsigned char *src, char *dst, int len);
int sceBASE64LineDecoder(const char *src, char *dst, int len);

#endif
