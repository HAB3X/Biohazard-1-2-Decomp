// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: functions of RSA's RCOM library that the library list does not link here:
   the game's own copies (the bodies are the library's own; the #defines below stand for this program's address
   names). They cover starting and finishing RSA, picking a scrambler's version, records and keys, packing and
   unpacking data, and the power sum. The DNAS check (Sony's disc and network check, run before File 2 goes online)
   uses them to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's,
   from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as descriptor,
   record, RSA, packed item, power sum and error code are explained in libraries/README.md. Packing words used here:
   a template is a list that says, item by item, what packed data holds and where each value goes; a packing job is
   the record that builds packed data item by item; an input source is a reader function that hands out the packed
   bytes a piece at a time. Kind 48 (0x30) is a container (a SEQUENCE); kind 256 marks bytes that are already fully
   packed.
   Games: File 2 only.
   Versions: Japanese. */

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

/* Starts an RSA scrambler for scrambling with a key. The version picked (from the caller's allowed list) may bring
   its own filling function; the record's place for one is cleared first and read back after. Then the common RSA
   set-up runs with 1 (scrambling). Out: 0, or an error. Runs during the DNAS check, when it starts scrambling with
   an RSA key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionEncryptInit
int AH_RSAEncryptionEncryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    /* Clear the place for a version's own filling function, start the picked version, then use its filling function
       if it left one. */
    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptEncryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->pad = overrideFn;
    /* The common set-up; 1 is scrambling. */
    return AH_RSAEncryptionInitCommon(this_, 1);
}

/* Starts an RSA scrambler for unscrambling with a key. The version picked may bring its own function for taking the
   filling off; the record's place for one is cleared first and read back after. Then the common RSA set-up runs with
   0 (unscrambling). Out: 0, or an error. Runs during the DNAS check, when it starts unscrambling or checking a
   signature with an RSA key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionDecryptInit
int AH_RSAEncryptionDecryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    /* Clear the place for a version's own function, start the picked version, then use its function if it left one. */
    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptDecryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->unpad = overrideFn;
    /* The common set-up; 0 is unscrambling. */
    return AH_RSAEncryptionInitCommon(this_, 0);
}

/* Finishes RSA scrambling: fills the collected data out to a full block with the standard filling, scrambles it as
   one block, finishes the picked version and empties the collected block. Out: 0, or an error. Runs during the DNAS
   check, at the end of a message scrambled with RSA.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionEncryptFinal
int AH_RSAEncryptionEncryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    AHRsaPrepFn prepFn;
    int status;
    unsigned int scratch;

    /* Fill the collected data out to a full block (with random bytes from the random record, if one is given). */
    prepFn = this_->rsaMethods->pad;
    status = prepFn(this_, randomAlg, surrender);
    if (status != 0)
        return status;
    /* Scramble the block, finish the picked version, and empty the collected block. */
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

/* Picks the version (implementation) an algorithm will use. It goes through the list of versions the caller allows;
   for each one that fits the algorithm and the direction (scramble or unscramble) it fetches the key in the form
   that version wants and tries to start it. The first that starts is kept. Running out of memory, a hardware fault
   or a cancel stops the search at once. Out: 0, that stopping error, or the last error when none fits
   (BE_METHOD_NOT_IN_CHOOSER when none was tried). Runs during the DNAS check, each time a scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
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

        /* A version for this algorithm and direction: fetch the key in its form (some need none). */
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
            /* Try to start it; the first that starts is kept. */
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

/* Frees an algorithm record and sets the caller's pointer (the value that held the record's place) to nothing. A
   record that fails AlgorithmWrapCheck is not freed; only the pointer is cleared. Runs during the DNAS check, when a
   scrambler is no longer needed.
   Name: RSA's, from the RCOM source in open-bn.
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
    /* Clear the record's address of itself, so a stale pointer to it fails the check. */
    obj->selfCheck = 0;
    B_AlgorithmDestructor(obj);
    T_free(obj);
    *pObj = 0;
}

/* Gives an algorithm record its algorithm and settings. In: the record, a descriptor function (a small function that
   hands back a descriptor; the algorithm ones answer 0 on success), and the settings. Out: 0, the record check's
   error, BE_KEY_OPERATION_UNKNOWN when the descriptor function fails, or B_AlgorithmSetInfo's answer. Runs during
   the DNAS check, when it sets up a scrambler.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Gives back an algorithm record's settings of the kind a descriptor function names. Out: 0, the record check's
   error, BE_KEY_OPERATION_UNKNOWN when the descriptor function fails, or B_AlgorithmGetInfo's answer. Runs during
   the DNAS check, when a step needs a scrambler's settings.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Finds the first top-level entry of a template that fills a given place of the value list (its value place number;
   the code calls the number valueIndex). Out (through the last value): the entry, or nothing. Runs during the DNAS
   check, when it packs or unpacks one part of a template.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ASN_GetSubTemplate
void ASN_GetSubTemplate(AsnTemplateEntry *tmpl, int valueIndex, AsnTemplateEntry **out)
{
    int count;
    unsigned int i;

    _A_GetElementEntryCount(&count, tmpl);
    i = 0;
    if (count == 0)
        goto notfound;
    do {
        if (tmpl[i].valueIndex == valueIndex) {
            *out = &tmpl[i];
            return;
        }
        i++;
    } while (i < (unsigned int)count);
notfound:
    *out = 0;
}

/* Packs a value given as plain bytes, as one item of the given kind. Nothing is written when no value is given. Out:
   0, or the packing's error. Runs during the DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeItem
int DEREncodeItem(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    if (in == 0 || in->data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}

/* Reads a packed whole number (its bytes highest first, at most 4) into a 32-bit number. Out: 0, or
   BER_ERR_INPUT_DATA (2049, the "badly packed" error) when it is badly packed or too big. Runs during the DNAS
   check, when it reads packed data.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Packs a 32-bit number as a whole number: its 4 bytes, highest byte first, go to DEREncodeUnsignedInt. Nothing is
   written when no value is given. Out: 0, or the packing's error. Runs during the DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Reads a packed date and time in the short form with a two-digit year (UTCTime, as certificates use). Out: 0, or an
   error for a badly written time. Runs during the DNAS check, when it reads the dates in a certificate.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeUTCTime
int BERDecodeUTCTime(BER_ELEMENT *item, void *out)
{
    return ber_decode_utctime_body((int *)out, item->data, item->len);
}

/* Packs a date and time in the short form with a two-digit year. The time arrives as one number held in the value's
   "data" place (not as bytes). Nothing is written when no value is given. Out: 0, or an error. Runs during the DNAS
   check, when it packs a date.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Reads a packed date and time in the long form with a four-digit year (GeneralizedTime). Out: 0, BER_ERR_DATA
   (2052) for an empty value, or an error for a badly written time. Runs during the DNAS check, when it reads a date.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Packs a date and time in the long form with a four-digit year. Nothing is written when no value is given. Out: 0,
   or an error. Runs during the DNAS check, when it packs a date.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Adds bytes that are already fully packed, header and all, to a packing job as they are (kind 256 tells the job not
   to add a header). Out: 0, or the packing's error. Runs during the DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeFull
int DEREncodeFull(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    return ASN_AddElement(ctx, 256, tagBytes, in->data, in->len);
}

/* Reads a packed container (kind 48, 0x30) and gives it back whole, with its header put on again, in newly taken
   memory. Out: 0, or an error. Runs during the DNAS check, when it reads packed data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeSequence
int BERDecodeSequence(BER_ELEMENT *item, ITEM *out)
{
    return ASN_EncodeAnyAlloc(48, item->data, item->len, &out->data, &out->len);
}

/* Adds a container (kind 48, 0x30) that is already packed to a packing job, without its outer header (the job writes
   that). Nothing is written when no value is given. Out: 0, or an error when it is not a container. Runs during the
   DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Packs one character. Nothing is written when none is given, or when the character is 0. Out: 0, or the packing's
   error. Runs during the DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeChar
int DEREncodeChar(void *ctx, unsigned int tag, unsigned char *tagBytes, char *data)
{
    if (data == 0 || *data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, data, 1);
}

/* Packs a yes-or-no value as one byte (0xFF for yes, 0 for no). Nothing is written when no value is given. Out: 0,
   or the packing's error. Runs during the DNAS check, when it packs data.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Writes a date and time as the text "YYYYMMDDhhmmss", with a fraction of a second when there is one (up to six
   digits, trailing zeros left off) and a closing "Z" (world time). It first applies the time's time-zone offset,
   which changes the caller's time to world time. Out: 0, or the offset's error. Runs during the DNAS check, when it
   packs a date.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 der_encode_gentime_body
int der_encode_gentime_body(unsigned char *buf, unsigned int *outlen,
                                   BerTime *in)
{
    int status;
    unsigned int len;

    /* Clear the 26-byte text space (14 digits, a point, 6 digits, "Z" and spare), then turn the time into world
       time. */
    T_memset(buf, 0, 26);
    status = ber_time_apply_offset(in);
    if (status != 0)
        return status;
    /* The year, month, day, hour, minute and second, two digits each (four for the year). */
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
    /* A fraction of a second: a point and six digits, then drop the trailing zeros. */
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

/* Unpacks bytes by a template. In: the template; info (settings for the unpacking steps, passed on); the bytes;
   where to put the number of bytes used (optional); and the value list the template's entries fill. Out: 0, or an
   error. Runs during the DNAS check, whenever it reads packed data (keys, certificates).
   Name: RSA's, from the RCOM source in open-bn.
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

/* Unpacks bytes by a template, as ASN_Decode does, and on failure also gives the name of the item that failed (in
   newly taken memory, for the caller to free). Out: 0, or an error. Runs during the DNAS check, when it reads packed
   data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ASN_DecodeX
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

/* Unpacks values by a template from an input source (a reader function that hands out the bytes a piece at a time),
   fetching more as needed. Out: 0, or an error. Runs during the DNAS check, when it reads packed data that arrives
   in pieces.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ASN_DecodeFromStream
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
   Out: 0, or an error. Runs during the DNAS check, when it reads packed data that arrives in pieces.
   Name: RSA's, from the RCOM source in open-bn.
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
   random-number maker and so on). Each class has its own "destroy" function, so the record's destroy function shows
   the class: the caller passes the class's destroy function as the mark to compare. Out: 0, BE_ALGORITHM_NOT_SET
   when there is no algorithm, or BE_ALG_OPERATION_UNKNOWN for another class. Runs during the DNAS check, before each
   scrambling step.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Checks that an algorithm record has an algorithm of the expected class and has been started (its mark 1,
   "started"). Out: 0, the class check's error, or BE_ALGORITHM_NOT_INITIALIZED. Runs during the DNAS check, before
   each scrambling step after the start.
   Name: RSA's, from the RCOM source in open-bn.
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

/* The power sum: out becomes base to the power e, remainder taken by mod. Powers of 0 or 1 (under 2 bits) take a
   shortcut; otherwise it works out the Montgomery helper number, cuts the power into windows, and hands on to
   CMP_ModExpPrecomp1. The table of windows is wiped and freed at the end. Out: 0, 0x108 (264) when the base is not
   smaller than the modulus, the cancel check's answer, or another error. Runs during the DNAS check, for every RSA
   block.
   Name: RSA's, from the RCOM source in open-bn.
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
        /* The base must already be below the modulus. */
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        /* A power of 0 or 1: the shortcut. */
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        /* The Montgomery helper number for this modulus, then the windows of the power, then the sum. */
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

/* The fast power sum for a private key with two secret primes (p and q): passes the message, the primes, their two
   powers (dp, dq) and the joining number to CMP_ModExpMultiPrimeCRT. In: base (the message), p, q, dp, dq, the
   joining number, out (the answer) and the cancel check. Out: 0, or an error. Runs during the DNAS check, when it
   uses an RSA private key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CMP_ModExpCRT
int CMP_ModExpCRT(CMPInt *base, CMPInt *p, CMPInt *q, CMPInt *dp, CMPInt *dq,
                  CMPInt *coeff, CMPInt *out, void *ctx)
{
    CMPInt primes[2];
    CMPInt exps[2];

    primes[0] = *p;
    primes[1] = *q;
    exps[0] = *dp;
    exps[1] = *dq;
    return CMP_ModExpMultiPrimeCRT(base, 2, primes, exps, coeff, out, ctx);
}

/* The fast power sum for a private key with two or more secret primes: one smaller power sum for each prime, then
   the answers are joined one prime at a time (each joining number is the inverse of a prime; there is one fewer than
   the primes). Out: 0, 0x100 (256) when memory runs out, or an error. Runs during the DNAS check, when it uses an
   RSA private key.
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 swap the first two primes and their powers (the key's first joining number is the inverse of the
   second prime, so the joining must start from it); 2 one power sum for each prime, of the message's remainder by
   that prime; 3 join: for each further prime, take the answers' difference into range, multiply by the joining
   number, and add that many times the product of the primes so far; 4 swap the first two back, so the caller's lists
   are as they were.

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
    /* Step 1: swap the first two primes and their powers. */
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        /* Step 2: one answer per prime (the first in out), each the power sum of the message's remainder by that
           prime. */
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
        /* Step 3: B is the product of the primes joined so far. */
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
            /* The difference of this answer and the joined one, brought into the range 0 to this prime. */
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
            /* Times the joining number, remainder by this prime; then the joined answer grows by that times B. */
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
            /* B takes in this prime, and on to the next. */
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
    /* Step 4: swap the first two primes and their powers back. */
    CMP_SwapContents(primes, primes + 1);
    CMP_SwapContents(exps, exps + 1);
    return rc;
}

/* Finds the greatest common divisor of two big numbers (the largest number that divides both exactly), by Euclid's
   method: keep replacing the larger by its remainder on division by the smaller, until a remainder is 0. Out: 0,
   0x10A (266) when both numbers are 0, or 0x100 (256) when memory runs out. Runs during the DNAS check, inside the
   RSA sums.
   Name: RSA's, from the RCOM source in open-bn.

   The three working numbers (A, B and the answer) take turns; state says which holds the last remainder that was not
   0 when the loop stops: 0 the answer already; 1 A; 2 B; 3 the loop never ran (the smaller number was 0: the answer
   is the larger one, unless it is 0 too).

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
        /* Euclid's rounds, three remainders a round, so the numbers need not be copied around. */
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
        /* Move the last remainder that was not 0 into the answer. */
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

/* Frees a key record and sets the caller's pointer (the value that held the record's place) to nothing. A record
   that fails KeyWrapCheck is not freed; only the pointer is cleared. Runs during the DNAS check, when a key is no
   longer needed.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Gives a key record its key. In: the record, a key descriptor function (a small function that hands back a
   descriptor), and the key in that descriptor's form. Key descriptor functions answer 1 on success, unlike the
   algorithm ones (B_SetAlgorithmInfo above), which answer 0; so here 0 is the error. Out: 0, the record check's
   error, BE_ALG_OPERATION_UNKNOWN when the descriptor function answers 0, or B_KeySetInfo's answer. Runs during the
   DNAS check, when it gives a scrambler a key.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Gives back a key record's key in the form a key descriptor function names (which answers 1 on success, so 0 is the
   error). Out: 0, the record check's error, BE_ALG_OPERATION_UNKNOWN, or B_KeyGetInfo's answer. Runs during the DNAS
   check, when a step needs a key in a given form.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Checks that a pointer really leads to a key record: its mark must be the library's key mark, and its address of
   itself its own address (B_CreateKeyObject stamps both). No record at all (0) is allowed. Out: 0, or BE_KEY_OBJ.
   Runs during the DNAS check, at the start of every key step.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Sets the RSA working record up from a key: turns the modulus (the huge number remainders are taken by) and the
   power (exponent) into big numbers and takes memory for one block, the modulus's size in bytes. A power of 1 is
   refused, as it would not scramble. Out: 0, or ALG_ErrorCode's error for 17 (the power is 1) or 16 (out of memory),
   the inner numbers listed in libraries/README.md. Runs during the DNAS check, when an RSA scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ALG_RSAInit
int ALG_RSAInit(ALG_RSAContext *ctx, A_RSA_KEY *key)
{
	CMPInt one;
	int status;

	CMP_Constructor(&ctx->modulus);
	CMP_Constructor(&ctx->exponent);
	CMP_Constructor(&one);
	ctx->buf = 0;

	do {
		/* The modulus and the power, from bytes to big numbers. */
		if ((status = CMP_OctetStringToCMPInt
		     (key->modulus.data, key->modulus.len, &ctx->modulus)) != 0)
			break;
		if ((status = CMP_OctetStringToCMPInt
		     (key->exponent.data, key->exponent.len, &ctx->exponent)) != 0)
			break;
		/* A power of 1 is refused. */
		if ((status = CMP_CMPWordToCMPInt(1, &one)) != 0)
			break;
		if (CMP_Compare(&ctx->exponent, &one) == 0) {
			status = 17;
			break;
		}
		/* One block's memory: the modulus's size in bytes. */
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

/* Feeds data to RSA in blocks the size of the key. Data that does not complete a block is only held. Otherwise the
   held block is completed and put through the power sum, then each whole block, and the rest is held for next time.
   Out: 0, or an error. Runs during the DNAS check, when it scrambles or checks data with RSA.
   Name: RSA's, from the RCOM source in open-bn.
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

	/* Not enough for a block yet: hold it. */
	if (ctx->bufSize > ctx->used + inlen) {
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, inlen);
		ctx->used = ctx->used + inlen;
		return 0;
	}

	/* Complete the held block and put it through. */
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

	/* Each whole block of the new data. */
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
		/* Hold what is left for next time. */
		void *dst = ctx->buf;

		ctx->used = inlen;
		T_memcpy(dst, in, inlen);
	}
	return 0;
}

/* Finishes RSA: data held over that never filled a block is an error. Out: 0, or 6 (the inner "wrong input length"
   error). Runs during the DNAS check, at the end of an RSA message.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Puts one block through RSA: the bytes become a big number, it goes through the record's power sum (modOps[0], the
   first of its seven big-number sums: CMP_ModExp unless a caller gave another) with the key's power and modulus, and
   the answer is written back as bytes the size of the modulus. Out: 0, or an error (10, "output room too small",
   when the room is smaller than a block). Runs during the DNAS check, for each RSA block.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Cleans an RSA working record up: wipes and frees its modulus, its power and its block memory. Runs during the DNAS
   check, when an RSA scrambler is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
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
