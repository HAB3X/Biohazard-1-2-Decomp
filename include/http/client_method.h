/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* OpenSSL 0.9.2b, ssl/ssl.h. See THIRD_PARTY.md. */
#ifndef PES6_HTTPS_CLIENT_METHOD_H
#define PES6_HTTPS_CLIENT_METHOD_H
#include "http/ssleay_091b_types.h"

typedef struct {
    SSL_METHOD base;
    int (*ssl_version)(void);
} PalClientMethod;

#endif
