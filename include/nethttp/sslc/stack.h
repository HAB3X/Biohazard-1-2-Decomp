/* NETHTTP.BIN: SSLeay's stack of pointers, in the layout SSL-C's code here uses.
   The layout is adapted from SSLeay 0.9.1b: Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com). See
   LICENSES/SSLeay.txt and THIRD_PARTY.md. */
#ifndef NETHTTP_SSLC_STACK_H
#define NETHTTP_SSLC_STACK_H

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;

#endif
