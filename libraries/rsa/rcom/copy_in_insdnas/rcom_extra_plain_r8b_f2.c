// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_r8b_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: functions of RSA's RCOM library that the library list does not link here:
   the game's own copies (the bodies are the library's own; the #defines below stand for this program's address
   names, and malloc, realloc and free for the program's own memory functions). The DNAS check (Sony's disc and
   network check, run before File 2 goes online) uses them to scramble, unscramble and check its data; the player
   sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of
   Sony's BB Navigator). Words such as block scrambler, chaining rule, pool and RSA are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#define AHFeedbackCipherEncryptInit func_006B2CF8
#define AH_RSAEncryptionInitCommon func_006B49F8
#define B_MemoryPoolFindAllocedObject func_006C4D00
#define T_free func_006C8E58
#define free func_006B1498
#define malloc func_006B1160
#define realloc func_006B1638

#include "rcom/ah.h"
#include "rcom/bsafe.h"

int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);

/* Starts a chained scrambler (a block scrambler with a chaining rule) for scrambling, with a key: starts the block
   scrambler and the chaining rule, checks they use the same block size, and takes holding memory of two blocks. Out:
   0, BE_INPUT_DATA when the block sizes differ, BE_ALLOC when memory runs out, or the starts' errors. Runs during
   the DNAS check, when it starts scrambling with DES or another block scrambler.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AHFeedbackCipherEncryptInit
int AHFeedbackCipherEncryptInit(AHFeedbackCipher *this_, void *key, void *chooser, void *surrender)
{
    unsigned int blockLenA, blockLenB;
    void *newBuf;
    int status;

    /* Start the block scrambler with the key, then the chaining rule; both must use the same block size. */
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

    /* Wipe and free any holding memory from an earlier start, then take two blocks' worth afresh. */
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

/* Frees one block of a pool, through its clean-up function or wiped with zeros first, and sets the caller's pointer
   to nothing. The same code as RSA's B_MemoryPoolFree, but this copy answers. Out: 0, or 600 when the pool does not
   own the block. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFree (the same code, but this copy returns a status)
int func_006C4C10(BsafeMemoryPool *pool, void **pData)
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

/* The common start of an RSA scrambler: sizes its collecting memory to the key's block size. For scrambling
   (isEncrypt 1) the data it may collect is 11 bytes less, the room the standard filling needs; for unscrambling (0)
   the whole block. Blocks under 12 bytes are refused (no room for filling and data). Out: 0, BE_NOT_SUPPORTED for a
   block under 12 bytes, or BE_ALLOC when memory runs out. Runs during the DNAS check, when an RSA scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionInitCommon
int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt)
{
    unsigned int blockLen;
    int status;
    void *newBuf;

    status = AHChooseEncryptGetBlockLen(&this_->base, &blockLen);
    if (status != 0)
        return status;
    /* A block must hold the 11 bytes of least filling and at least 1 byte of data. */
    if (blockLen < 12)
        return BE_NOT_SUPPORTED;
    this_->accumCapacity = isEncrypt ? (blockLen - 11) : blockLen;
    this_->accumUsed = 0;
    /* Wipe the old collecting memory, then resize it to one block. */
    T_memset(this_->accumBuffer, 0, this_->accumAllocSize);
    newBuf = T_realloc(this_->accumBuffer, blockLen);
    this_->accumBuffer = newBuf;
    if (newBuf == 0) {
        this_->accumAllocSize = 0;
        return BE_ALLOC;
    }
    this_->accumAllocSize = blockLen;
    return 0;
}

/* Finds a pool's entry for a block. Out: the entry, or 0 when the pool does not own it. Runs during the DNAS check,
   when a block is resized or freed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFindAllocedObject
BsafePoolEntry *B_MemoryPoolFindAllocedObject(BsafeMemoryPool *pool, void *dataPtr)
{
    unsigned int i;
    BsafePoolEntry *entry;

    if (dataPtr == 0)
        return 0;
    i = pool->count;
    entry = pool->entries;
    while (i-- > 0) {
        if (entry->dataPtr == dataPtr)
            return entry;
        entry++;
    }
    return 0;
}

/* Takes memory for the crypto library, from the program's own memory (malloc); a request for 0 bytes is treated as
   1. Out: the memory, or 0 when there is none. Runs during the DNAS check, whenever the library takes memory.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 T_malloc
void *T_malloc(unsigned int size)
{
    if (size == 0)
        size = 1;
    return malloc(size);
}

/* Changes the size of a block of the crypto library's memory; with no block given, takes a new one. When there is
   not enough memory, the old block is freed too and the answer is 0, so the caller has nothing left. Runs during the
   DNAS check, when the library resizes memory.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 T_realloc
void *T_realloc(void *ptr, unsigned int size)
{
    void *result;
    if (ptr == 0)
        return T_malloc(size);
    result = realloc(ptr, size != 0 ? size : 1);
    if (result == 0)
        free(ptr);
    return result;
}
