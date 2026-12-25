// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra.c */
/* netdnas: part of RSA's scrambling library (RCOM, with its BSAFE layer), which the DNAS check uses (Sony's online disc
   check, run before the game goes online). The code is the library's own, as open-bn has it; the #defines below give
   the names the game's lists use in this program.
   Words used here. To scramble is to encrypt: to turn data into bytes only the holder of the right key (a secret
   number) can turn back. An algorithm record is the record of one scrambling job: which scrambler, its settings and how
   far it has got; a key record holds one key. Both start with a check mark (a pointer to themselves and a fixed tag),
   so the library can tell a real record from stray memory. A descriptor is a fixed table that names one kind of setting
   (a scrambler and its settings, or a key in one form) and holds the routines that store, read and convert it.
   Packing (BER or DER, the standard way) writes each value as a kind number, its length, then its bytes; a container is
   a packed value that holds others; a packing template is a list that says which values a message holds, in what order,
   and where each goes; a packing job is the record of one such write. A memory pool is a list of the memory blocks one
   job takes, so all of them can be given back together.
   RSA is a public-key scrambler: the public key scrambles data or checks a signature, and only the private key turns it
   back or signs. Its sums use big numbers (too long for the processor, kept as rows of 8-byte pieces): the data is
   raised to a power (the exponent) and only the remainder after dividing by the modulus is kept, the way a clock wraps
   around at 12. This is the power sum below. The filling (padding) is the extra bytes the RSA standard adds so the data
   fills a whole block.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define AHChooseEncryptDecryptInit func_00712F80
#define AHChooseEncryptEncryptInit func_00712F30
#define AHChooseEncryptGetBlockLen func_00712EF0
#define AH_RSAEncryptionDecryptInit func_00713C90
#define AH_RSAEncryptionEncryptInit func_00713C30
#define AH_RSAEncryptionInitCommon func_00714020
#define ASN_AddElement func_00716500
#define ASN_Decode func_00719EC0
#define ASN_DecodeFromStream func_0071B9B8
#define ASN_DecodeFromStreamX func_0071BA48
#define ASN_DecodeX func_00719F30
#define ASN_EncodeAnyAlloc func_0071ADC0
#define ASN_FlushStreamConstructor func_0071B818
#define ASN_FlushStreamDestructor func_0071B858
#define ASN_GetSubTemplate func_00716740
#define BERDecodeGeneralizedTime func_007180E8
#define BERDecodeSequence func_00718410
#define BERDecodeUTCTime func_00718050
#define BERDecodeUint func_00717C98
#define B_AlgorithmCheckType func_0071BD68
#define B_AlgorithmCheckTypeAndInitFlag func_0071BD90
#define B_AlgorithmDestructor func_0071BD18
#define B_AlgorithmGetInfo func_0071BEA0
#define B_AlgorithmSetInfo func_0071BDD0
#define B_DestroyAlgorithmObject func_007153A0
#define B_DestroyKeyObject func_007230D0
#define B_ExtendedErrorDestructor func_00715340
#define B_GetAlgorithmInfo func_00715460
#define B_GetKeyInfo func_007231A8
#define B_MemoryPoolDestructor func_0071C270
#define B_MemoryPoolFindAllocedObject func_0071C6B0
#define B_SetAlgorithmInfo func_007153F0
#define B_SetKeyInfo func_00723138
#define CMP_AbsDifference func_00720968
#define CMP_Add func_0071C840
#define CMP_AddInPlace func_007209F8
#define CMP_BitLengthOfCMPInt func_0071CD90
#define CMP_Compare func_0071C7B0
#define CMP_ComputeGCD func_007200A0
#define CMP_ComputeMontCoeff func_0071EC20
#define CMP_ComputeWindowTable func_0071E0D0
#define CMP_Constructor func_0071E398
#define CMP_Destructor func_0071E3A8
#define CMP_ModExp func_0071D500
#define CMP_ModExpCRT func_0071DAC8
#define CMP_ModExpMultiPrimeCRT func_0071DB60
#define CMP_ModExpPrecomp1 func_0071D658
#define CMP_ModExpSpecialExponent func_0071DF38
#define CMP_ModularReduce func_0071F568
#define CMP_Move func_0071C740
#define CMP_Multiply func_0071F0B0
#define CMP_Subtract func_0071CAB8
#define CMP_SubtractSigned func_00720CE0
#define CMP_SwapContents func_0071C700
#define CMP_UpdateCoefficients func_00720850
#define CheckSurrender func_007286F0
#define DEREncodeBool func_00718948
#define DEREncodeChar func_007188D8
#define DEREncodeFull func_00718198
#define DEREncodeGeneralizedTime func_00718128
#define DEREncodeItem func_00717828
#define DEREncodeSequence func_00718440
#define DEREncodeUTCTime func_00718078
#define DEREncodeUint func_00717D20
#define KeyWrapCheck func_00723218
#define _A_DecodeElement func_00719FE0
#define _A_GetElementEntryCount func_00716868
#define ber_decode_gentime_body func_00719520
#define ber_decode_utctime_body func_00718BF8
#define ber_time_apply_offset func_00719A88
#define bsafe_alg_bsafeAlgObjTag D_007596B8
#define bsafe_key_bsafeKeyObjTag D_0075AA00
#define der_encode_gentime_body func_00719210
#define der_encode_utctime_body func_00718990

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#define func_00720968 func_0070FE70
#define func_00719A88 f2_func_00708F90
#define func_0071BDD0 func_0070B2D8
#define ASN_DecodeAny f2_func_00709488
#define AlgorithmWrapCheck f2_func_00704C00
#define B_KeyGetInfo func_0070B5B8
#define B_KeySetInfo func_0070B580
#define B_MemoryPoolAdoptData f2_func_0070B908
#define B_MemoryPoolAlloc f2_func_0070B838
#define B_MemoryPoolRealloc f2_func_0070BA88
#define D_007596B8 f2_D_007454B8
#define D_0075AA00 f2_D_007467A0
#define RandomAlgorithmCheck f2_func_00704C38
#define T_realloc func_00714350
#define func_00712EF0 func_00702628
#define func_00712F30 func_00702668
#define func_00712F80 func_007026B8
#define func_00715340 func_00704A78
#define func_00716868 f2_func_00705D70
#define func_00718990 f2_func_00707E98
#define func_00718BF8 f2_func_00708100
#define func_00719520 f2_func_00708A28
#define func_00719FE0 f2_func_007094E8
#define func_0071ADC0 func_0070A2C8
#define func_0071B858 func_0070AD60
#define func_0071BD18 func_0070B220
#define func_0071BEA0 func_0070B3A8
#define func_0071C270 func_0070B778
#define func_0071C6B0 func_0070BBB8
#define func_0071C700 func_0070BC08
#define func_0071C740 func_0070BC48
#define func_0071C7B0 func_0070BCB8
#define func_0071CAB8 func_0070BFC0
#define func_0071CD90 func_0070C298
#define func_0071D658 f2_func_0070CB60
#define func_0071DF38 f2_func_0070D440
#define func_0071E398 func_0070D8A0
#define func_0071E3A8 func_0070D8B0
#define func_0071EC20 func_0070E128
#define func_0071F0B0 func_0070E5B8
#define func_0071F568 f2_func_0070EA70
#define func_007209F8 func_0070FF00
#define func_00720CE0 func_007101E8
#endif

#include "rcom/ah.h"
#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"
#include "rcom/umempool.h"

int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);
/* A decoded time (BERDecodeUTCTime, BERDecodeGeneralizedTime): the fields of the date, the
 * seconds, the microseconds and the time zone offset in minutes (cleared once applied). */
typedef struct BerTime {
    unsigned short year;
    unsigned short month;
    unsigned short day;
    unsigned short hour;
    unsigned short min;
    unsigned short sec;
    unsigned int usec;
    short tzmin;
} BerTime;
int der_encode_utctime_body(unsigned char *buf, unsigned int *outlen,
                                   unsigned int value);
int ber_decode_utctime_body(int *out, const unsigned char *data,
                                   unsigned int len);
int der_encode_gentime_body(unsigned char *buf, unsigned int *outlen,
                                   BerTime *in);
int ber_decode_gentime_body(BerTime *out, const unsigned char *data,
                                   unsigned int len);
int ber_time_apply_offset(BerTime *t);
/* The tag AlgorithmWrapCheck checks in an algorithm object. */
extern void *bsafe_alg_bsafeAlgObjTag;
/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

/* Starts an RSA scrambling job with a key: lets the library pick its way of doing the sums (the record's chosen
   implementation), takes that way's own filling routine when it brings one, then sizes the job's collecting memory
   (AH_RSAEncryptionInitCommon). Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionEncryptInit
int AH_RSAEncryptionEncryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptEncryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->pad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 1);
}

/* Starts an RSA unscrambling job with a key: lets the library pick its way of doing the sums, takes that way's own
   routine for taking the filling off when it brings one, then sizes the job's collecting memory
   (AH_RSAEncryptionInitCommon). Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionDecryptInit
int AH_RSAEncryptionDecryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptDecryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->unpad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 0);
}

// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionInitCommon
/* Sizes an RSA job's collecting memory (where data waits until a whole block is there) to the key's block size in
   bytes. A block under 12 bytes is refused as not supported. For scrambling the job takes 11 bytes less per block than
   that, the room the standard filling needs. Out: 0, the not-supported error, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt)
{
    unsigned int blockLen;
    int status;
    void *newBuf;

    status = AHChooseEncryptGetBlockLen(&this_->base, &blockLen);
    if (status != 0)
        return status;
    if (blockLen < 12)
        return BE_NOT_SUPPORTED;
    this_->accumCapacity = isEncrypt ? (blockLen - 11) : blockLen;
    this_->accumUsed = 0;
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

/* Frees an algorithm record and everything it holds, and clears the caller's note of where it was. A record without a
   good check mark is not touched (only the note is cleared).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_DestroyAlgorithmObject
void B_DestroyAlgorithmObject(BsafeAlgorithmObj **pObj)
{
    BsafeAlgorithmObj *obj = *pObj;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0) {
        *pObj = 0;
        return;
    }
    obj->selfCheck = 0;
    B_AlgorithmDestructor(obj);
    T_free(obj);
    *pObj = 0;
}

/* Gives an algorithm record its scrambler and settings, named by a descriptor. Out: 0; or an error number for a record
   without a good check mark, a descriptor that is not known, or bad settings.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_SetAlgorithmInfo
int B_SetAlgorithmInfo(BsafeAlgorithmObj *obj, BsafeInfoChooser infoType, void *info)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmSetInfo(obj, typeId, info);
}

/* Gives back an algorithm record's settings in the form a descriptor names. Out: 0; or an error number for a record
   without a good check mark, a descriptor that is not known, or settings that are not there.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_GetAlgorithmInfo
int B_GetAlgorithmInfo(void *info, BsafeAlgorithmObj *obj, BsafeInfoChooser infoType)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmGetInfo(obj, info, typeId);
}

/* Checks that the memory given really is an algorithm record: it must not be missing, it must point at itself, and it
   must carry the algorithm records' fixed tag. Out: 0 when it is, else the bad-algorithm-record error (516, 0x204).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 AlgorithmWrapCheck
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    int status;
    if (obj != 0) {
        if (obj->selfCheck == obj) {
            if (obj->selfCheck->tag == &bsafe_alg_bsafeAlgObjTag) {
                status = 0;
                goto done;
            }
        }
    }
    status = BE_ALGORITHM_OBJ;
done:
    return status;
}

/* Checks an optional random-byte maker (an algorithm record that makes random bytes): none at all is allowed; one that
   is given must pass AlgorithmWrapCheck. Out: 0, or the bad-random-maker error (539, 0x21B).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 RandomAlgorithmCheck
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}

// src: OPENBN ref/rcom-1.1.0 ASN_GetSubTemplate
/* Looks through the top level of a packing template (not into its containers) for the first entry whose value place
   (where its value goes in the caller's list) equals the number given; the code calls the number tag. Out: the entry,
   or nothing when there is none.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_GetSubTemplate(AsnTemplateEntry *tmpl, int tag, AsnTemplateEntry **out)
{
    int count;
    unsigned int i;

    _A_GetElementEntryCount(&count, tmpl);
    i = 0;
    if (count == 0)
        goto notfound;
    do {
        if (tmpl[i].valueIndex == tag) {
            *out = &tmpl[i];
            return;
        }
        i++;
    } while (i < (unsigned int)count);
notfound:
    *out = 0;
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeItem
/* Packs a value the caller gives as plain bytes (their place and length) under the kind number given. When no value is
   given, it is left out of the message and nothing is written. Out: 0 when it worked, else the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int DEREncodeItem(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    if (in == 0 || in->data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}

/* Unpacks a whole number from 0 to about 4 billion (it must fit in 4 bytes). Out: 0 with the number, or an error number
   (wrong data, or too big).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeUint
int BERDecodeUint(BER_ELEMENT *item, unsigned int *out)
{
    ITEM octets;
    unsigned char buf[4];
    int status;
    unsigned int i;

    octets.data = buf;
    octets.len = 4;
    status = BERDecodeUnsignedInt(item, &octets);
    if (status != 0)
        return status;
    *out = 0;
    for (i = 0; i < 4; i++)
        *out = *out | (buf[i] << (24 - i * 8));
    return 0;
}

/* Packs a whole number from 0 to about 4 billion. When no number is given, it is left out of the message and nothing is
   written. Out: 0 when it worked, else the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeUint
int DEREncodeUint(void *ctx, unsigned int tag, unsigned char *tagBytes, unsigned int *v)
{
    ITEM octets;
    unsigned char buf[4];
    unsigned int i;

    if (v == 0)
        return 0;
    for (i = 0; i < 4; i++)
        buf[i] = *v >> (24 - i * 8);
    octets.data = buf;
    octets.len = 4;
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &octets);
}

/* Unpacks a date and time written in the short form (a two-digit year, as certificates use) into the caller's
   date-and-time record. Out: 0 when it worked, else the wrong-data error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeUTCTime
int BERDecodeUTCTime(BER_ELEMENT *item, void *out)
{
    return ber_decode_utctime_body((int *)out, item->data, item->len);
}

/* Packs a date and time in the short form (a two-digit year). When no time is given, it is left out of the message and
   nothing is written. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeUTCTime
int DEREncodeUTCTime(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    unsigned char buf[32];
    unsigned int len;
    int status;
    if (in == 0)
        return 0;
    status = der_encode_utctime_body(buf, &len, (unsigned int)in->data);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, buf, len);
}

/* Unpacks a date and time written in the long form (a four-digit year) into the caller's date-and-time record. Out: 0
   when it worked, else an error number (also for a value with no bytes).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeGeneralizedTime
int BERDecodeGeneralizedTime(BER_ELEMENT *item, void *out)
{
    if (item->len == 0 || item->data == 0)
        return BER_ERR_DATA;
    return ber_decode_gentime_body((BerTime *)out, item->data,
                                   item->len);
}

/* Packs a date and time in the long form (a four-digit year). When no time is given, it is left out of the message and
   nothing is written. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeGeneralizedTime
int DEREncodeGeneralizedTime(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    unsigned char buf[32];
    unsigned int len;
    int status;
    if (in == 0)
        return 0;
    status = der_encode_gentime_body(buf, &len, (BerTime *)in);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, buf, len);
}

/* Adds bytes that are already fully packed (kind number, length and all) to a packing job as they are. Out: 0 when it
   worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeFull
int DEREncodeFull(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    return ASN_AddElement(ctx, 256, tagBytes, in->data, in->len);
}

/* Takes a packed container (kind 48, a list of values) and gives it back as one stretch of bytes, with its kind and
   length put on again, in newly taken memory, for code that wants the whole packed container. Out: 0 when it worked,
   else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeSequence
int BERDecodeSequence(BER_ELEMENT *item, ITEM *out)
{
    return ASN_EncodeAnyAlloc(48, item->data, item->len, &out->data, &out->len);
}

/* Adds a container that is already packed (kind 48) to a packing job: takes off its own kind and length and adds its
   inside under the kind number given, because the job writes the outer kind and length itself. When no value is given,
   nothing is written. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeSequence
int DEREncodeSequence(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    ITEM local;
    int status;
    if (in == 0 || in->data == 0)
        return 0;
    status = ASN_DecodeAny(48, in->data, in->len, &local);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, local.data, local.len);
}

/* Packs one character. When no character is given, or it is the 0 character, nothing is written. Out: 0 when it worked,
   else the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeChar
int DEREncodeChar(void *ctx, unsigned int tag, unsigned char *tagBytes, char *data)
{
    if (data == 0 || *data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, data, 1);
}

/* Packs a yes-or-no value as one byte: 255 (0xFF) for yes, 0 for no. When no value is given, nothing is written. Out: 0
   when it worked, else the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeBool
int DEREncodeBool(void *ctx, unsigned int tag, unsigned char *tagBytes, int *data)
{
    unsigned char b;
    if (data == 0)
        return 0;
    if (*data != 0)
        b = 0xff;
    else
        b = 0;
    return ASN_AddElement(ctx, tag, tagBytes, &b, 1);
}

// src: OPENBN ref/rcom-1.1.0 der_encode_gentime_body
/* Writes a date and time as the text the long form uses: first moves the time by its time-zone offset so it is in world
   time (UTC), then writes YYYYMMDDhhmmss (year, month, day, hour, minute, second), then, when there is a part of a
   second, a dot and six digits of millionths of a second with the zeros at the end left off (so half a second is .5),
   then a closing Z (for world time). Out: 0, or the time-zone step's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int der_encode_gentime_body(unsigned char *buf, unsigned int *outlen,
                                   BerTime *in)
{
    int status;
    unsigned int len;

    T_memset(buf, 0, 26);
    status = ber_time_apply_offset(in);
    if (status != 0)
        return status;
    buf[0] = in->year / 1000 + '0';
    buf[1] = in->year % 1000 / 100 + '0';
    buf[2] = in->year % 100 / 10 + '0';
    buf[3] = in->year % 10 + '0';
    buf[4] = in->month / 10 + '0';
    buf[5] = in->month % 10 + '0';
    buf[6] = in->day / 10 + '0';
    buf[7] = in->day % 10 + '0';
    buf[8] = in->hour / 10 + '0';
    buf[9] = in->hour % 10 + '0';
    buf[10] = in->min / 10 + '0';
    buf[11] = in->min % 10 + '0';
    buf[12] = in->sec / 10 + '0';
    buf[13] = in->sec % 10 + '0';
    len = 14;
    if (in->usec != 0) {
        buf[14] = '.';
        buf[15] = in->usec / 100000 + '0';
        buf[16] = in->usec % 100000 / 10000 + '0';
        buf[17] = in->usec % 10000 / 1000 + '0';
        buf[18] = in->usec % 1000 / 100 + '0';
        buf[19] = in->usec % 100 / 10 + '0';
        buf[20] = in->usec % 10 + '0';
        len = 21;
        while (buf[len - 1] == '0')
            len--;
    }
    buf[len++] = 'Z';
    *outlen = len;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_Decode
/* Unpacks bytes by a packing template: the template says which values to expect, in what order, and where in the
   caller's record to put each. When the caller asks, it also gives the number of bytes used. Out: 0 when it worked,
   else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 ASN_Decode
int ASN_Decode(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
               void *values)
{
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeX
/* Unpacks bytes by a packing template, like ASN_Decode, and on failure also gives the name of the value that failed,
   for the error report. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeX(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
                void *values, char **out)
{
    unsigned int elemLen;
    int status;

    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, out);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeFromStream
/* Unpacks values by a packing template from a source that hands over bytes a piece at a time (an input source),
   fetching more as it needs them. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeFromStream(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values)
{
    AsnStream ctx;
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

/* Unpacks values by a packing template from an input source, like ASN_DecodeFromStream, and on failure also gives the
   name of the value that failed. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 ASN_DecodeFromStreamX
int ASN_DecodeFromStreamX(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values, char **name)
{
    AsnStream ctx;
    unsigned int elemLen;
    int status;

    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

/* Checks that an algorithm record has its scrambler set, and that it is of the kind the caller expects (a scrambler or
   a random-byte maker, say), by its clean-up routine. Out: 0; the not-set error; or the wrong-kind error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckType
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub == 0)
        return BE_ALGORITHM_NOT_SET;
    return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
}

/* Checks an algorithm record as B_AlgorithmCheckType does, and also that its job has been started (its started mark is
   set). Out: 0; or the not-set, wrong-kind or not-started error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckTypeAndInitFlag
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

/* Takes a block of memory of the given size in bytes and puts it on a memory pool's list, so it is given back when the
   pool is freed. Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAlloc
int B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **outPtr, unsigned int size)
{
    void *p = T_malloc(size);
    *outPtr = p;
    if (p == 0)
        return BE_ALLOC;
    return B_MemoryPoolAdoptData(pool, outPtr, size);
}

/* Changes the size of a block of memory (in bytes). When the pool already has the block, its entry is updated to the
   new place and size; a block the pool does not have yet is put on its list. Out: 0, or the out-of-memory error (the
   pool's entry is then cleared).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolRealloc
int B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **pData, unsigned int newSize)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    void *newPtr = T_realloc(*pData, newSize);
    *pData = newPtr;
    if (newPtr == 0) {
        if (entry != 0)
            entry->dataPtr = 0;
        return BE_ALLOC;
    }
    if (entry == 0)
        return B_MemoryPoolAdoptData(pool, pData, newSize);
    entry->dataPtr = newPtr;
    entry->size = newSize;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExp
/* The power sum RSA is built on: the answer is the base raised to the power (the exponent), with only the remainder
   after dividing by the modulus kept. Powers of 0 and 1 take a shortcut. For the rest, the Montgomery speed-up is set
   up (a way to take remainders without slow division), the power is cut into groups of bits (windows) so several bits
   are handled at once, and the work is handed on. The table of groups is wiped and freed at the end. Long sums ask the
   caller's "may I carry on" routine first. Out: 0, or an error number (264, 0x108, when the base is not smaller than
   the modulus).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_ModExp
int CMP_ModExp(CMPInt *base, CMPInt *e, CMPInt *mod, CMPInt *out, void *ctx)
{
    unsigned long n0;
    int wbits;
    void *table;
    int tableLen;
    int extra;
    int ebits;
    int rc;

    tableLen = 0;
    extra = 0;
    table = 0;

    do {
        /* Stop when the caller asks; a base not smaller than the modulus is refused. */
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        /* A power of 0 or 1 (under 2 bits long) has its own quick routine. */
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        /* Set up the Montgomery speed-up for this modulus, then cut the power into groups of bits. */
        if ((rc = CMP_ComputeMontCoeff(mod, &n0)) != 0)
            break;
        if ((rc = CMP_ComputeWindowTable(e, &wbits, (unsigned int **)&table,
                                         &tableLen, &extra)) != 0)
            break;
        /* Do the sum, a group of bits at a time. */
        rc = CMP_ModExpPrecomp1(base, (unsigned int *)table, tableLen, wbits,
                                extra, mod, n0, out, ctx);
    } while (0);

    /* Wipe the table (it holds pieces of the secret power) and give it back. */
    if (table != 0) {
        T_memset(table, 0, tableLen * 4);
        T_free(table);
    }
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExpCRT
/* The fast power sum for an RSA private key, which knows the two secret prime numbers that make up its modulus: does a
   smaller power sum for each prime and joins the two answers (the Chinese remainder method). It hands the work to
   CMP_ModExpMultiPrimeCRT. Watch out: that routine takes the number to raise first and the answer's place last, so this
   routine's first value (named out) is the number to raise and its seventh (named base) receives the answer. Out: 0, or
   an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpCRT(CMPInt *out, CMPInt *p, CMPInt *q, CMPInt *dp, CMPInt *dq,
                  CMPInt *coeff, CMPInt *base, void *ctx)
{
    CMPInt primes[2];
    CMPInt exps[2];

    primes[0] = *p;
    primes[1] = *q;
    exps[0] = *dp;
    exps[1] = *dq;
    return CMP_ModExpMultiPrimeCRT(out, 2, primes, exps, coeff, base, ctx);
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExpMultiPrimeCRT
/* The fast power sum for an RSA private key whose modulus is made of two or more secret prime numbers: one smaller
   power sum for each prime, then the answers are joined one prime at a time (the Chinese remainder method), using the
   key's helper numbers (coefficients). The first two primes and powers are swapped while it works and swapped back at
   the end. Out: 0, or an error number (256, 0x100, when memory runs out).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_ModExpMultiPrimeCRT
int CMP_ModExpMultiPrimeCRT(CMPInt *base, int nprimes, CMPInt *primes,
                            CMPInt *exps, CMPInt *coeff, CMPInt *out, void *ctx)
{
    CMPInt B;
    CMPInt A;
    int sign;
    CMPInt **r;
    int i;
    int rc;

    /* Two work numbers; the first two primes and powers trade places while this works. */
    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        /* A list of one answer per prime: the first is the caller's answer, the others get new numbers. */
        r = (CMPInt **)T_malloc(nprimes * 4);
        if (r == 0) {
            rc = 0x100;
            break;
        }
        T_memset(r, 0, nprimes * 4);
        for (i = 0; i < nprimes; i++) {
            if (i == 0) {
                r[0] = out;
            } else {
                r[i] = (CMPInt *)T_malloc(sizeof(CMPInt));
                if (r[i] == 0) {
                    rc = 0x100;
                    break;
                }
                CMP_Constructor(r[i]);
            }
            /* The smaller sum for this prime: the base's remainder by the prime, raised to this prime's power. */
            if ((rc = CMP_ModularReduce(base, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_ModExp(&A, &exps[i], &primes[i], r[i], ctx)) != 0)
                break;
        }
        if (rc != 0)
            break;
        /* Join the answers one prime at a time. B is the product of the primes joined so far; the running answer
           grows in r[0] (the caller's answer). */
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
            /* The difference between this prime's answer and the running answer, kept between 0 and the prime
               (the sums cannot hold numbers below zero, so a negative difference is turned around). */
            if ((rc = CMP_SubtractSigned(r[i], 1, r[0], 1, &A, &sign)) != 0)
                break;
            if (sign < 0) {
                if (CMP_Compare(&primes[i], &A) >= 0) {
                    if ((rc = CMP_Subtract(&primes[i], &A, r[i])) != 0)
                        break;
                } else {
                    if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                        break;
                    if ((rc = CMP_Subtract(&primes[i], r[i], &A)) != 0)
                        break;
                    CMP_SwapContents(&A, r[i]);
                }
            } else {
                CMP_SwapContents(&A, r[i]);
            }
            /* Times this prime's helper number, remainder by the prime; times B, added to the running answer. */
            if ((rc = CMP_Multiply(r[i], &coeff[i - 1], &A)) != 0)
                break;
            if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                break;
            if (CMP_Multiply(&B, r[i], &A) != 0)
                break;
            if (CMP_AddInPlace(&A, r[0]) != 0)
                break;
            /* After the last prime the running answer is done; otherwise B takes in this prime too. */
            if (i >= nprimes - 1)
                break;
            if ((rc = CMP_Multiply(&B, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_SwapContents(&B, &A)) != 0)
                break;
            i++;
        }
    } while (0);

    /* Give back the extra answers and the list, and put the primes and powers back in their places. */
    if (r != 0) {
        for (i = 1; i < nprimes; i++) {
            if (r[i] != 0) {
                CMP_Destructor(r[i]);
                T_free(r[i]);
            }
        }
        T_free(r);
    }
    CMP_Destructor(&A);
    CMP_Destructor(&B);
    CMP_SwapContents(primes, primes + 1);
    CMP_SwapContents(exps, exps + 1);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ComputeGCD
/* Finds the largest number that divides two big numbers exactly (their greatest common divisor), by Euclid's method:
   keep replacing the larger by its remainder on division by the smaller, until a remainder is 0; the last number that
   was not 0 is the answer. Out: 0, or an error number (266, 0x10A, when both numbers are 0).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_ComputeGCD
int CMP_ComputeGCD(CMPInt *a, CMPInt *b, CMPInt *out)
{
    CMPInt A;
    CMPInt B;
    int state;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);

    do {
        /* A takes the larger number, out the smaller. */
        if (CMP_Compare(a, b) >= 0) {
            if ((rc = CMP_Move(a, &A)) != 0)
                break;
            if ((rc = CMP_Move(b, out)) != 0)
                break;
        } else {
            if ((rc = CMP_Move(b, &A)) != 0)
                break;
            if ((rc = CMP_Move(a, out)) != 0)
                break;
        }
        /* Take remainders round the three numbers in turn (A by out into B, out by B into A, B by A into out) until one
           is 0. `state` notes which number holds the last remainder that was not 0. The loop test reads the top
           piece of out, which is 0 only when the whole number is. */
        state = 3;
        while (out->value[out->length - 1] != 0) {
            if ((rc = CMP_ModularReduce(&A, out, &B)) != 0)
                break;
            state = 0;
            if (B.value[B.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(out, &B, &A)) != 0)
                break;
            state = 2;
            if (A.value[A.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(&B, &A, out)) != 0)
                break;
            state = 1;
        }
        if (rc != 0)
            break;
        /* Give the last number that was not 0 as the answer; 3: the smaller number was 0 from the start, so the answer
           is the larger, unless it too is 0. */
        switch (state) {
        case 1:
            rc = CMP_Move(&A, out);
            break;
        case 2:
            rc = CMP_Move(&B, out);
            break;
        case 3:
            if (A.value[A.length - 1] != 0)
                rc = CMP_Move(&A, out);
            else
                rc = 0x10A;
            break;
        }
    } while (0);

    CMP_Destructor(&A);
    CMP_Destructor(&B);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_UpdateCoefficients
/* One step of the extended Euclid method, which finds, besides the common divisor, two helper numbers that RSA needs
   (to undo a multiply by a number, with remainders): the new helper is the old one minus the quotient (how many times
   one number went into the other) times the last one. Big numbers here are never below zero, so each helper's sign
   (plus or minus) is kept beside it. Out: 0, or an error number. Code note: one test compares with the status (still 0
   there) instead of the number 0, to match the original.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_UpdateCoefficients
int CMP_UpdateCoefficients(CMPInt *A, CMPInt *B, CMPInt *q, int *signA,
                           int *signB, CMPInt *C, CMPInt *T)
{
    int sign;
    int oldSignA;
    int rc;

    oldSignA = *signA;
    *signA = *signB;
    do {
        if ((rc = CMP_Multiply(q, T, B)) != 0)
            break;
        if (*signB != oldSignA) {
            if ((rc = CMP_Add(C, B, A)) != 0)
                break;
            *signB = -*signB;
        } else {
            if (CMP_AbsDifference(C, B, &sign, A) != rc)
                break;
            *signB = *signB * sign;
        }
        if ((rc = CMP_Move(T, C)) != 0)
            break;
        rc = CMP_Move(A, T);
    } while (0);
    return rc;
}

/* Frees a key record, its error record and its store of key forms, and clears the caller's note of where it was. A
   record without a good check mark is not touched (only the note is cleared).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_DestroyKeyObject
void B_DestroyKeyObject(BsafeKeyObj **pKey)
{
    BsafeKeyObj *key = *pKey;
    if (key != 0) {
        int status = KeyWrapCheck(key);
        if (status != 0) {
            *pKey = 0;
            return;
        }
        key->selfCheck = 0;
        B_ExtendedErrorDestructor(&key->extError);
        B_MemoryPoolDestructor(&key->cache.pool);
        T_free(key);
        *pKey = 0;
    }
}

/* Puts a key into a key record, in the form a descriptor names (8 key bytes, or an RSA key's numbers, say). Out: 0; or
   an error number for a record without a good check mark, a descriptor that is not known, or a record that already
   holds a key.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_SetKeyInfo
int B_SetKeyInfo(BsafeKeyObj *key, BsafeInfoChooser chooser, void *info)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeySetInfo(key, typeId, info);
}

/* Gives back a key record's key in the form a descriptor names, converting it when the record does not have that form
   yet. Out: 0; or an error number for a record without a good check mark, a descriptor that is not known, or a record
   with no key.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_GetKeyInfo
int B_GetKeyInfo(void *info, BsafeKeyObj *key, BsafeInfoChooser chooser)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeyGetInfo(key, info, typeId);
}

/* Checks that the memory given really is a key record: it must point at itself and carry the key records' fixed tag.
   None at all is allowed. Out: 0 when it is (or none is given), else the bad-key-record error (530, 0x212).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 KeyWrapCheck
int KeyWrapCheck(BsafeKeyObj *key)
{
    int status;
    if (key == 0)
        return 0;
    if (key->selfCheck == key) {
        if (key->tag == &bsafe_key_bsafeKeyObjTag) {
            status = 0;
            goto done;
        }
    }
    status = BE_KEY_OBJ;
done:
    return status;
}
