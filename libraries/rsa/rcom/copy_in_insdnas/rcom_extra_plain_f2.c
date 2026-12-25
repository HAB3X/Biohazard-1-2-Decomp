// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own;
   the #defines below stand for this overlay's names.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define AHChooseEncryptEncryptFinal func_006B3A38
#define AHChooseEncryptEncryptUpdate func_006B39A8
#define AH_RSAEncryptionDecryptInit func_006B4668
#define AH_RSAEncryptionEncryptFinal func_006B4738
#define AH_RSAEncryptionEncryptInit func_006B4608
#define AH_RSAEncryptionInitCommon func_006B49F8
#define ALG_ErrorCode func_006B5B18
#define ALG_RSAContextDestroy func_006C8CC0
#define ASN_AddElement func_006B6ED8
#define ASN_DecodeAny func_006BA958
#define ASN_DecodeFromStream func_006BC390
#define ASN_DecodeFromStreamX func_006BC420
#define ASN_DecodeX func_006BA908
#define ASN_EncodeAnyAlloc func_006BB798
#define ASN_FlushStreamConstructor func_006BC1F0
#define ASN_GetSubTemplate func_006B7118
#define BERDecodeGeneralizedTime func_006B8AC0
#define BERDecodeSequence func_006B8DE8
#define BERDecodeUTCTime func_006B8A28
#define BERDecodeUint func_006B8670
#define BERDecodeUnsignedInt func_006B8868
#define B_DestroyAlgorithmObject func_006B5D78
#define B_DestroyKeyObject func_006C3AA8
#define B_GetAlgorithmInfo func_006B5E38
#define B_GetKeyInfo func_006C3B80
#define B_KeyGetInfo func_006BCA88
#define B_KeySetInfo func_006BCA50
#define B_SetAlgorithmInfo func_006B5DC8
#define B_SetKeyInfo func_006C3B10
#define CMP_CMPIntToFixedLenOctetStr func_006BDB38
#define CMP_ComputeMontCoeff func_006BF5F8
#define CMP_ComputeWindowTable func_006BEAA8
#define CMP_ModExpPrecomp1 func_006BE030
#define CMP_ModExpSpecialExponent func_006BE910
#define CheckSurrender func_006C90C8
#define DEREncodeBool func_006B9320
#define DEREncodeChar func_006B92B0
#define DEREncodeFull func_006B8B70
#define DEREncodeGeneralizedTime func_006B8B00
#define DEREncodeItem func_006B8200
#define DEREncodeSequence func_006B8E18
#define DEREncodeUTCTime func_006B8A50
#define DEREncodeUint func_006B86F8
#define T_free func_006C8E58
#define _A_DecodeElement func_006BA9B8
#define alg_rsa_block func_006C8B70
#define ber_decode_gentime_body func_006B9EF8
#define ber_decode_utctime_body func_006B95D0
#define ber_time_apply_offset func_006BA460
#define der_encode_gentime_body func_006B9BE8
#define der_encode_utctime_body func_006B9368

#include "rcom/ah.h"
#include "rcom/alg.h"
#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"
#include "rcom/umempool.h"

extern int AH_RSAEncryptionDecryptInit(), AH_RSAEncryptionUpdate();
extern int AH_RSAEncryptionEncryptFinal(), AH_RSAEncryptionDecryptFinal();
int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);
int alg_rsa_block(ALG_RSAContext *ctx, unsigned char *out,
			 unsigned int *produced, int outmax,
			 const unsigned char *in, void *surrender);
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

/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

/* Starts an RSA scrambler for scrambling with a key. The chosen implementation may bring its own filling function.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts an RSA scrambler for unscrambling with a key. The chosen implementation may bring its own function for
   taking the filling off.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes RSA scrambling: fills the collected data out to a full block and scrambles it as one. Out: 0, or an
   error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionEncryptFinal
int AH_RSAEncryptionEncryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    AHRsaPrepFn prepFn;
    int status;
    unsigned int scratch;

    prepFn = this_->rsaMethods->pad;
    status = prepFn(this_, randomAlg, surrender);
    if (status != 0)
        return status;
    status = AHChooseEncryptEncryptUpdate(&this_->base, output, outLen, maxOutLen,
                                            this_->accumBuffer, this_->accumAllocSize, 0, surrender);
    if (status != 0)
        return status;
    status = AHChooseEncryptEncryptFinal(&this_->base, 0, &scratch, 0, 0, surrender);
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 AlgaChoiceChoose
/* Picks the implementation an algorithm will use. It goes through the list of candidates the caller allows; for each
   one that fits the algorithm and the direction (scramble or unscramble) it fetches the key in the form that
   candidate wants and tries to start it. The first that starts is installed. Out: 0, or the last error when none
   fits.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AlgaChoiceChoose
int AlgaChoiceChoose(void *this_, void *methodsSlot, int mode, void *key, int initArg,
                     AlgaEntry **chooser, void *surrender)
{
    AlgaChoice *slot = methodsSlot;
    int status = BE_METHOD_NOT_IN_CHOOSER;

    for (; *chooser != 0; chooser++) {
        void *info;
        int rc;

        if ((*chooser)->tag == slot->tag && (*chooser)->mode == mode) {
            if ((*chooser)->infoType != 0) {
                rc = B_KeyGetInfo(key, &info, (*chooser)->infoType);
                if (rc != 0) {
                    if (rc == BE_ALLOC || rc == BE_HARDWARE || rc == BE_CANCEL)
                        return rc;
                    status = rc;
                    continue;
                }
            } else {
                info = 0;
            }
            rc = slot->instantiate(slot, info, initArg, *chooser,
                                   ((void **)this_)[1], surrender);
            if (rc != 0) {
                if (rc == BE_ALLOC || rc == BE_HARDWARE || rc == BE_CANCEL)
                    return rc;
                status = rc;
                continue;
            }
            slot->methods = (*chooser)->methods;
            return 0;
        }
    }
    return status;
}

/* Frees an algorithm record and sets the caller's pointer to nothing. A record that is not valid is left alone.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives an algorithm record its algorithm and settings, named by a descriptor function. Out: 0, or an error for an
   invalid record or descriptor.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives back an algorithm record's settings in the form a descriptor names. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

// src: OPENBN ref/rcom-1.1.0 ASN_GetSubTemplate
/* Finds the first top-level entry of a template with a given kind number; gives the entry, or nothing.
   Games: File 2 only.
   Versions: Japanese. */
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
/* Packs a value given as plain bytes. Nothing is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
int DEREncodeItem(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    if (in == 0 || in->data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}

/* Reads a packed whole number that fits in 32 bits. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeUint
int BERDecodeUint(BER_ELEMENT *item, unsigned int *out)
{
    ITEM octets;
    unsigned char buf[4];
    int status;
    unsigned int i;
    int shift;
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

/* Packs a 32-bit number as a whole number. Nothing is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeUint
int DEREncodeUint(void *ctx, unsigned int tag, unsigned char *tagBytes, unsigned int *v)
{
    ITEM octets;
    unsigned char buf[4];
    unsigned int value;
    unsigned int i;
    int shift;
    if (v == 0)
        return 0;
    for (i = 0; i < 4; i++)
        buf[i] = *v >> (24 - i * 8);
    octets.data = buf;
    octets.len = 4;
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &octets);
}

/* Reads a packed date and time in the short form with a two-digit year, as used in certificates.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeUTCTime
int BERDecodeUTCTime(BER_ELEMENT *item, void *out)
{
    return ber_decode_utctime_body((int *)out, item->data, item->len);
}

/* Packs a date and time in the short form with a two-digit year. Nothing is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Reads a packed date and time in the long form with a four-digit year. Out: 0, or an error for an empty value.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeGeneralizedTime
int BERDecodeGeneralizedTime(BER_ELEMENT *item, void *out)
{
    if (item->len == 0 || item->data == 0)
        return BER_ERR_DATA;
    return ber_decode_gentime_body((BerTime *)out, item->data,
                                   item->len);
}

/* Packs a date and time in the long form with a four-digit year. Nothing is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Adds bytes that are already fully packed, header and all, to a packing job as they are.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeFull
int DEREncodeFull(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    return ASN_AddElement(ctx, 256, tagBytes, in->data, in->len);
}

/* Reads a packed container and gives it back whole, with its header put on again, in freshly taken memory.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeSequence
int BERDecodeSequence(BER_ELEMENT *item, ITEM *out)
{
    return ASN_EncodeAnyAlloc(48, item->data, item->len, &out->data, &out->len);
}

/* Adds a container that is already packed to a packing job, without its outer header (the job writes that). Nothing
   is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Packs one character. Nothing is written when none is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeChar
int DEREncodeChar(void *ctx, unsigned int tag, unsigned char *tagBytes, char *data)
{
    if (data == 0 || *data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, data, 1);
}

/* Packs a yes-or-no value as one byte (0xFF for yes, 0 for no). Nothing is written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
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
/* Writes a date and time as the text "YYYYMMDDhhmmss" with an optional fraction of a second and a closing "Z";
   trailing zeros of the fraction are left off. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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
/* Unpacks bytes by a template: a list that says which items to expect, in what order, and where to put each. In: the
   template; the bytes; where to put the values. `outVal`, when given, receives the number of bytes used. Out: 0, or
   an error code.
   Games: File 2 only.
   Versions: Japanese. */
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
/* Unpacks bytes by a template, and on failure also gives the name of the item that failed.
   Games: File 2 only.
   Versions: Japanese. */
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
/* Unpacks values by a template from an input source, fetching more as needed. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Unpacks values by a template from an input source, and on failure also gives the name of the item that failed.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Checks that an algorithm record has its algorithm set and that it is of the expected class (scrambler,
   random-number maker and so on). Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckType
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub == 0)
        return BE_ALGORITHM_NOT_SET;
    return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
}

/* Checks that an algorithm record has an algorithm of the expected class and has been started. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckTypeAndInitFlag
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExp
/* The power sum RSA is built on: `out` becomes `base` to the power `e`, remainder taken by `mod`. Small powers take
   a shortcut; otherwise the Montgomery speed-up is prepared, the power is cut into groups of bits (windows), and the
   work is handed on. The table of groups is wiped and freed. Out: 0, or an error (also when the base is not smaller
   than the modulus).
   Games: File 2 only.
   Versions: Japanese. */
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
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        if ((rc = CMP_ComputeMontCoeff(mod, &n0)) != 0)
            break;
        if ((rc = CMP_ComputeWindowTable(e, &wbits, (unsigned int **)&table,
                                         &tableLen, &extra)) != 0)
            break;
        rc = CMP_ModExpPrecomp1(base, (unsigned int *)table, tableLen, wbits,
                                extra, mod, n0, out, ctx);
    } while (0);

    if (table != 0) {
        T_memset(table, 0, tableLen * 4);
        T_free(table);
    }
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExpCRT
/* The fast power sum for a private key with its two secret primes: does the sum for each prime and joins the
   answers, about four times quicker than the plain way. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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
/* The fast power sum for a private key with two or more secret primes: one smaller power sum for each prime, then
   the answers are joined step by step. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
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
            if ((rc = CMP_ModularReduce(base, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_ModExp(&A, &exps[i], &primes[i], r[i], ctx)) != 0)
                break;
        }
        if (rc != 0)
            break;
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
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
            if ((rc = CMP_Multiply(r[i], &coeff[i - 1], &A)) != 0)
                break;
            if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                break;
            if (CMP_Multiply(&B, r[i], &A) != 0)
                break;
            if (CMP_AddInPlace(&A, r[0]) != 0)
                break;
            if (i >= nprimes - 1)
                break;
            if ((rc = CMP_Multiply(&B, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_SwapContents(&B, &A)) != 0)
                break;
            i++;
        }
    } while (0);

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
/* Finds the largest number that divides two big numbers exactly, by Euclid's method: keep replacing the larger by
   its remainder on division by the smaller. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Frees a key record and sets the caller's pointer to nothing. A record that is not valid is left alone.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives a key record its key, in the form a descriptor function names. Out: 0, or an error for an invalid record or
   descriptor.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives back a key record's key in the form a descriptor names. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Checks that a pointer really is a key record, by its mark and its pointer to itself; no pointer at all is allowed.
   Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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

// src: OPENBN ref/rcom-1.1.0 ALG_RSAInit
/* Sets the RSA working record up from a key: turns the modulus and the exponent into big numbers and takes memory
   for one block. An exponent of 1 is refused. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
int ALG_RSAInit(ALG_RSAContext *ctx, A_RSA_KEY *key)
{
	CMPInt one;
	int status;

	CMP_Constructor(&ctx->modulus);
	CMP_Constructor(&ctx->exponent);
	CMP_Constructor(&one);
	ctx->buf = 0;

	do {
		if ((status = CMP_OctetStringToCMPInt
		     (key->modulus.data, key->modulus.len, &ctx->modulus)) != 0)
			break;
		if ((status = CMP_OctetStringToCMPInt
		     (key->exponent.data, key->exponent.len, &ctx->exponent)) != 0)
			break;
		if ((status = CMP_CMPWordToCMPInt(1, &one)) != 0)
			break;
		if (CMP_Compare(&ctx->exponent, &one) == 0) {
			status = 17;
			break;
		}
		ctx->bufSize = (CMP_BitLengthOfCMPInt(&ctx->modulus) + 7) / 8;
		if ((ctx->buf = T_malloc(ctx->bufSize)) == 0) {
			status = 16;
			break;
		}
		ctx->used = 0;
	} while (0);

	CMP_Destructor(&one);
	if (status == 0)
		return 0;
	return ALG_ErrorCode(status);
}

// src: OPENBN ref/rcom-1.1.0 ALG_RSAUpdate
/* Feeds data to RSA in blocks the size of the key: a piece that does not fill a block is only held; otherwise the
   held block is completed and put through the power sum, then whole blocks, and the rest is held. Out: 0, or an
   error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ALG_RSAUpdate
int ALG_RSAUpdate(ALG_RSAContext *ctx, unsigned char *out,
		  unsigned int *outlen, int outmax, const unsigned char *in,
		  unsigned int inlen, void *surrender)
{
	unsigned int avail;
	unsigned int produced;
	int r;

	*outlen = 0;

	if (ctx->bufSize > ctx->used + inlen) {
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, inlen);
		ctx->used = ctx->used + inlen;
		return 0;
	}

	if (ctx->used != 0) {
		avail = ctx->bufSize - ctx->used;
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, avail);
		in += avail;
		r = alg_rsa_block(ctx, out, &produced, outmax,
				  (unsigned char *)ctx->buf, surrender);
		inlen -= avail;
		if (r != 0)
			return ALG_ErrorCode(r);
		outmax -= produced;
		out += produced;
		*outlen = *outlen + produced;
	}

	while (inlen >= ctx->bufSize) {
		r = alg_rsa_block(ctx, out, &produced, outmax, in, surrender);
		if (r != 0)
			return ALG_ErrorCode(r);
		in += ctx->bufSize;
		inlen -= ctx->bufSize;
		*outlen = *outlen + produced;
		out += produced;
		outmax -= produced;
	}

	{
		void *dst = ctx->buf;

		ctx->used = inlen;
		T_memcpy(dst, in, inlen);
	}
	return 0;
}

/* Finishes RSA. Data left over that never filled a block is an error. Out: 0, or 6.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ALG_RSAFinal
int ALG_RSAFinal(ALG_RSAContext *ctx)
{
	if (ctx->used != 0)
		return 6;
	ctx->used = 0;
	return 0;
}

// src: OPENBN ref/rcom-1.1.0 alg_rsa_block
/* Puts one block through RSA: the bytes become a big number, it is raised to the key's exponent with the remainder
   taken by the key's modulus, and the answer is written back as bytes the size of the modulus. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 alg_rsa_block
int alg_rsa_block(ALG_RSAContext *ctx, unsigned char *out,
			 unsigned int *produced, int outmax,
			 const unsigned char *in, void *surrender)
{
	CMPInt src;
	CMPInt dst;
	int status;
	int bits;

	CMP_Constructor(&dst);
	CMP_Constructor(&src);

	do {
		*produced = ctx->bufSize;
		if (outmax < *produced) {
			status = 10;
			break;
		}
		if ((status = CMP_OctetStringToCMPInt
		     (in, ctx->bufSize, &src)) != 0)
			break;
		if ((status = ctx->modOps[0](&src, &ctx->exponent, &ctx->modulus, &dst, surrender)) != 0)
			break;
		bits = CMP_BitLengthOfCMPInt(&ctx->modulus);
		status = CMP_CMPIntToFixedLenOctetStr(&dst, (bits + 7) / 8, outmax,
						      produced, out);
	} while (0);

	CMP_Destructor(&src);
	CMP_Destructor(&dst);
	if (status == 0)
		return 0;
	return ALG_ErrorCode(status);
}

/* Cleans an RSA working record up: wipes and frees its modulus, exponent and block memory.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ALG_RSAContextDestroy
void ALG_RSAContextDestroy(ALG_RSAContext *ctx)
{
	CMP_Destructor(&ctx->modulus);
	CMP_Destructor(&ctx->exponent);
	if (ctx->buf != 0) {
		T_memset(ctx->buf, 0, ctx->bufSize);
		T_free(ctx->buf);
	}
}
