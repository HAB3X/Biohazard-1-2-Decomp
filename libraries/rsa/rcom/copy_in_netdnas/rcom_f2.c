// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_f2.c */
/* netdnas, File 2 only: routines of RSA's scrambling library that File 2's DNAS program has here and the library list
   does not link (the code is the library's own, as open-bn has it; the #defines give File 2's names). Packing (BER or
   DER, the standard way) writes each value as a kind number, its length, then its bytes; unpacking reads it back. A
   memory pool is the list of memory blocks one job takes, so all of them can be given back together. The words these
   comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define ASN_DecodeAny f2_func_00709488
#define B_MemoryPoolAdoptData f2_func_0070B908
#define B_MemoryPoolAlloc f2_func_0070B838
#define B_MemoryPoolAllocAndCopy func_0070B8B0
#define _A_DecodeType func_00709CF8
#define T_free func_007143C0

#include "rcom/asn.h"
#include "rcom/bsafe.h"
#include "rcom/umempool.h"

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeAny
/* Unpacks one value from the bytes given and checks its kind number is the one the caller expects. Out: 0, with the
   value's bytes (their place and length) in the caller's space; or the wrong-data error when the kind differs or is not
   known; or the unpacker's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 2 only.
   Versions: Japanese. */
int ASN_DecodeAny(unsigned int type, unsigned char *data, unsigned int len, ITEM *out)
{
    unsigned int recognized;
    unsigned int decodedType;
    unsigned int extraCount;
    int status;

    status = _A_DecodeType(&recognized, &decodedType, &extraCount, out, data, len);
    if (status != 0)
        return status;
    if (decodedType != type)
        goto bad;
    if (recognized == 0) {
bad:
        return BER_ERR_INPUT_DATA;
    }
    return 0;
}

/* Takes a block of memory of the given size in bytes, puts it on a memory pool's list (so it is given back when the
   pool is freed), and copies the given data into it. Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAllocAndCopy
int B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **outPtr, const void *src, unsigned int size)
{
    int status = B_MemoryPoolAlloc(pool, outPtr, size);
    if (status != 0)
        return status;
    T_memcpy(*outPtr, src, size);
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptData
/* Puts a block of memory the caller already has on a memory pool's list, so it is given back when the pool is freed.
   When the list cannot grow, the block is wiped to zeros and given back here, and the caller's note of it is cleared.
   Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolAdoptData(BsafeMemoryPool *pool, void **pData, unsigned int size)
{
    int status;

    status = B_MemoryPoolAdoptHelper(pool, *pData, size, 0);
    if (status != 0) {
        T_memset(*pData, 0, size);
        T_free(*pData);
        *pData = 0;
        return status;
    }
    return 0;
}
