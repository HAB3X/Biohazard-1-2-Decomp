/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* Big number word sizes and functions, adapted from SSLeay's crypto/bn/bn.h. Carried over from Pro Evolution Soccer 6's
   decomp. */
#ifndef PES6_HTTPS_BIGNUM_H
#define PES6_HTTPS_BIGNUM_H

#include "http/ssleay_091b_types.h"

enum { BN_BYTES = 8, BN_BITS2 = 64, BN_FLG_STATIC_DATA = 2 };
extern BIGNUM *func_00BA45C8(BIGNUM *number, int words);
extern BIGNUM *func_00BA4490(void);
extern BIGNUM *func_00BA46D0(BIGNUM *destination, const BIGNUM *source);
extern int func_00BA4808(BIGNUM *number, unsigned long word);
extern int func_00BA4188(unsigned long word);
extern void func_00BA4428(BIGNUM *number);
extern int func_00BA4268(const BIGNUM *number);
extern int func_00BA5F08(BIGNUM *number, unsigned long word);
extern int func_00BA6058(BIGNUM *number, unsigned long word);

#define bn_wexpand(number, words) \
    ((words) <= (number)->max ? (number) : func_00BA45C8((number), (words)))

#define bn_expand_bytes(number, bytes) \
    (((bytes) + BN_BYTES - 1) / BN_BYTES <= (number)->max \
         ? (number) : func_00BA45C8((number), (bytes) / BN_BYTES + 1))

#endif
