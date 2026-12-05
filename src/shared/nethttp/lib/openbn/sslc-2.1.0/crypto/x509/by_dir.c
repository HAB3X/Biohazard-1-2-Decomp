// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (by_dir.c). */
#define x509_dir_lookup D_00715450
/* crypto/x509/by_dir.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */

#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/sslc-2.1.0/crypto/lhash/lhash.h"
#include "openbn/sslc-2.1.0/crypto/x509/x509.h"

typedef struct lookup_dir_st
    {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
    } BY_DIR;

int new_dir();
void free_dir();
int dir_ctrl();
int add_cert_dir();
int get_cert_by_subject();

extern X509_LOOKUP_METHOD x509_dir_lookup;

// src: OPENBN ref/sslc-2.1.0/crypto/x509/by_dir.c X509_LOOKUP_hash_dir
X509_LOOKUP_METHOD *X509_LOOKUP_hash_dir() {
    return(&x509_dir_lookup);
    }

int dir_ctrl();

int new_dir();

void free_dir();

int add_cert_dir();

int get_cert_by_subject();
