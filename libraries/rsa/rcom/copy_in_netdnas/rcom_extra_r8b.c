// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_r8b.c */
/* netdnas: starting encryption with a feedback cipher, and freeing a block of a memory pool, from the RSA RCOM library
   (the bodies are the library's own).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define AHChooseBlockCryptorEncryptInit func_00712CC8
#define AHChooseBlockCryptorGetBlockLen func_00712C88
#define AHChooseFeedbackEncryptInit func_007132E8
#define AHChooseFeedbackGetBlockLen func_007132A8
#define AHFeedbackCipherEncryptInit func_00712320
#define B_MemoryPoolFindAllocedObject func_00724328

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#define func_00712C88 func_007023C0
#define func_00712CC8 func_00702400
#define func_007132A8 func_007029E0
#define func_007132E8 func_00702A20
#endif

#include "rcom/ah.h"
#include "rcom/bsafe.h"


/* Starts a chained scrambler for scrambling, with a key: starts the block scrambler and the chaining rule, checks
   they use the same block size, and takes holding memory of two blocks. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 AHFeedbackCipherEncryptInit
int AHFeedbackCipherEncryptInit(AHFeedbackCipher *this_, void *key, void *chooser, void *surrender)
{
    unsigned int blockLenA, blockLenB;
    void *newBuf;
    int status;

    status = AHChooseBlockCryptorEncryptInit(&this_->blockCryptor, key, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseBlockCryptorGetBlockLen(&this_->blockCryptor, &blockLenA);
    if (status != 0)
        return status;
    status = AHChooseFeedbackEncryptInit(&this_->feedback, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseFeedbackGetBlockLen(&this_->feedback, &blockLenB);
    if (status != 0)
        return status;
    if (blockLenB != blockLenA)
        return BE_INPUT_DATA;

    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
    this_->blockLen = blockLenB;
    newBuf = T_malloc(blockLenB * 2);
    this_->buffer = newBuf;
    this_->bufferedLen = 0;
    return newBuf != 0 ? status : BE_ALLOC;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFree (the same code, but this copy returns a status)
/* Frees one block of a pool, wiped first or through its clean-up function, and sets the caller's pointer to nothing.
   Out: 0; 600 when the pool does not hold it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int func_00724238(BsafeMemoryPool *pool, void **pData)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    if (entry == 0)
        return 600;
    if (entry->destructor != 0) {
        entry->destructor(entry->dataPtr);
    } else {
        T_memset(*pData, 0, entry->size);
        T_free(*pData);
    }
    entry->dataPtr = 0;
    *pData = 0;
    return 0;
}
