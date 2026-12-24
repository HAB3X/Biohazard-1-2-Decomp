/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* OpenSSL 0.9.1c, crypto/objects/objects.h. See THIRD_PARTY.md. */
#ifndef PES6_HTTPS_OBJECT_NAMES_H
#define PES6_HTTPS_OBJECT_NAMES_H
#include "http/ssleay_091b_types.h"

typedef struct obj_name_st {
    int type;
    int alias;
    char *name;
    char *data;
} OBJ_NAME;

#endif
