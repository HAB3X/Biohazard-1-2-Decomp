/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef PES6_HTTPS_CIPHER_ADAPTER_H
#define PES6_HTTPS_CIPHER_ADAPTER_H

#include "http/evp_cipher_state.h"

typedef struct {
    u8 reserved00[0x1c];
    CipherState *cipher;
} RcomCipher;
typedef struct {
    u32 length;
    const u8 *bytes;
} CipherBytes;

#endif
