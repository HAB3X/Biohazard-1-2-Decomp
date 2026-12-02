// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* From Shin Megami Tensei III's decomp (Megami-Decomps/smt3-decomp, used with the owner's permission): src/smt3/sdk/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "smt3/common.h"
#include "smt3/ps2asm.h"

extern enum {
    SDF_TMX_MAGIC = 0x30584D54,
    SDF_STREAM_CHUNK_BYTES = 0x4000,
    SDF_STREAM_COMMAND_CREATE_STATE = 32,
    SDF_STREAM_COMMAND_CONTROL = 33,
    SDF_STREAM_COMMAND_READ = 34,
    SDF_STREAM_COMMAND_RELEASE_STATE = 35,
    SDF_IOP_MODULES_PER_GROUP = 2,
    SDF_KEY_TREE_PATH_LIMIT = 32,
    SDF_POOL_REBUILD_CHAIN = 0,
    SDF_POOL_PUSH_FREE = 1
};

extern struct sdfDrawTag_t;

extern struct sdfSortOtNode_tag;

extern struct sdfGrOt_t;

#define SDF_POOL_FREE_KIND 0xFFFF

#include "smt3/sdk_libkernl.h"

extern void SleepThread(void);

extern s32 sceSifLoadModule(const char *, s32, const char *);

extern char *strcpy(char *, const char *);

extern char *strcat(char *, const char *);

extern void sceMcInit(void);

extern void sdfGrJoinDrawTag(void *aFore, void *aBack);

typedef struct sdfDrawTag_t {
    struct sdfDrawTag_t *next; /* 0x00 */
    s32 head;       /* 0x04: first DMA packet address. */
    u8 tail[4];                  /* 0x08 */
    f32 z;                    /* 0x0C */
} sdfDrawTag_t;

typedef struct sdfSortOtNode_tag {
    struct sdfSortOtNode_tag *right; /* 0x00 */
    struct sdfSortOtNode_tag *left;  /* 0x04 */
    struct sdfDrawTag_t *tag;  /* 0x08 */
    s32 balance;                  /* 0x0C */
} sdfSortOtNode_tag;

typedef struct sdfGrOt_t {
    void *next;                                                /* 0x00: the pool entry's link */
    sdfDrawTag_t *tagHead;                                     /* 0x04: first node in the emitted chain */
    sdfDrawTag_t *tagTail;                                     /* 0x08: last node in the emitted chain */
    sdfDrawTag_t *noSortTag;                                   /* 0x0C: the free list */
    void (*regFunc)(struct sdfGrOt_t *, sdfDrawTag_t *);       /* 0x10 */
    void (*callbackFunc)(struct sdfGrOt_t *, s32, sdfDrawTag_t *); /* 0x14 */
    sdfSortOtNode_tag *data[1];                                /* 0x18: first root; allocation continues */
} sdfGrOt_t;

s32 sdfGrAllocPacketBuff(s32 aSize);

extern s32 WaitSema(s32);

extern void FlushCache(s32);

extern s32 SignalSema(s32);

extern s32 sceSifDmaStat(s32);

extern s32 GetThreadId(void);

extern void *memcpy(void *, const void *, size_t);

sdfSortOtNode_tag *sdfSortOtAvlRotateLR(sdfSortOtNode_tag *node, sdfSortOtNode_tag *parent);

sdfSortOtNode_tag *sdfSortOtAvlRotateRL(sdfSortOtNode_tag *node, sdfSortOtNode_tag *parent);

void sdfSortOtAvlCheckBalance(sdfSortOtNode_tag **stack, s32 stack_depth, sdfSortOtNode_tag *node,
                   sdfSortOtNode_tag **root_p);

void sdfSortOtAvlRegist(sdfSortOtNode_tag **root_p, sdfDrawTag_t *tag);

void sdfGrSortOtReg(sdfGrOt_t *aOt, sdfDrawTag_t *aTag);

void sdfGrSortOtFixup(void *tag, sdfDrawTag_t **head_p, sdfDrawTag_t **tail_p);

void sdfGrSortOtTraverse(sdfSortOtNode_tag *node, sdfDrawTag_t **head_p, sdfDrawTag_t **tail_p);

void sdfGrSortOtSetup(sdfGrOt_t *aOt);

void sdfGrSortOtCallback(sdfGrOt_t *aOt, s32 aFunc, sdfDrawTag_t *aData);

typedef struct _reent _reent;

typedef __builtin_va_list va_list;

#include "smt3/sdk_stdio_record.h"

typedef struct __siov {
    void *iov_base;
    u32 iov_len;
} __siov;

typedef struct __suio {
    __siov *uio_iov;
    s32 uio_iovcnt;
    s32 uio_resid;
} __suio;

#include "smt3/sdk_reent_aux.h"

typedef struct object {
    void *pc_begin;
    void *pc_end;
    void *fde_begin;
    void *fde_array;
    u32 count;
    struct object *next;
} object;

typedef struct fde_vector {
    u32 **array;
    u32 count;
} fde_vector;

#include "smt3/sdk_reent.h"

extern s32 _puts_r(_reent *r, const char *s);

extern s32 _raise_r(_reent *r, s32 sig);

extern void *_signal_r(_reent *r, s32 sig, void *handler);

extern s32 _setlocale_r(_reent *r, s32 category, const char *locale);

extern void *_localeconv_r(_reent *r);

extern void _cleanup_r(_reent *r);

extern s32 fflush(void *fp);

extern s32 _fwalk(_reent *r, s32 (*func)(void *));

extern s32 libc_2DC670(void);

extern long _strtol_r(_reent *r, const char *s, char **end, s32 base);

extern long strtol(const char *s, char **end, s32 base);

extern s32 raise(s32 sig);

extern void _exit(s32 code) ;

extern s32 libcErrno ;

extern s32 mallocLockCount ;

extern s32 mallocLockOwner ;

extern s32 mallocSema ;

extern s32 _init_signal_r(_reent *r);

extern void std(FILE *fp, s32 flags, s32 file, _reent *data);

extern _glue *__sfmoreglue(_reent *r, s32 n);

extern s32 __sigtramp_r(_reent *r, s32 sig);

extern void *__deregister_frame_info(void *fn);

extern void free(void *ptr);

extern void *malloc(size_t size);

extern void __malloc_lock(_reent *r);

extern void __malloc_unlock(_reent *r);

extern void *_malloc_r(_reent *r, u32 size);

extern void _free_r(_reent *r, void *ptr);

extern s32 SignalSema(s32 sema);

extern void *sbrk(s32 incr);

extern s32 close(s32 fd);

extern _Bigint *_Balloc(_reent *r, s32 k);

extern void __register_frame_info(void *fn, void *entry);

extern s32 __register_frame_info_table(void *fn, void *entry);

extern s32 write(s32 fd, const void *buf, s32 count);

extern s32 read(s32 fd, void *buf, s32 count);

extern long lseek(s32 fd, s32 offset, s32 whence);

extern s32 fstat(s32 fd, void *buf);

extern s32 kill(s32 pid, s32 sig);

extern long _read_r(_reent *r, s32 fd, char *buf, s32 n);

extern long _write_r(_reent *r, s32 fd, const char *buf, s32 n);

extern long _lseek_r(_reent *r, s32 fd, s32 offset, s32 whence);

extern s32 __sfvwrite(FILE *fp, __suio *uio);

extern s32 __sread(void *cookie, char *buf, s32 n);

extern s32 __swrite(void *cookie, const char *buf, s32 n);

extern long __sseek(void *cookie, s32 offset, s32 whence);

extern s32 __sclose(void *cookie);

extern s32 GetThreadId(void);

extern s32 WaitSema(s32 sema);

extern s32 vfprintf(FILE *fp, const char *fmt, va_list ap);

extern void *memset(void *a, s32 b, size_t c);

extern void *_calloc_r(_reent *r, u32 n, u32 size);

extern const double pow10Table[];

extern void abort(void);

extern void __do_global_ctors(void);

extern object ctorFrameObject;

extern s32 atexit(void (*fn)(void));

extern void (**dtorListCursor)(void) ;

extern s32 dtorFrameDeregistered ;

extern s32 frameObjectSema ;

extern u8 __EH_FRAME_BEGIN__[] ;

extern void (*__CTOR_LIST__[])(void) ;

extern s32 mainCtorsDone ;

extern object *frameObjectList ;

typedef struct fp_number_type {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u32 fraction;
} fp_number_type;

void sdfUnpackFloat(const void *input, fp_number_type *number) __asm__("__unpack_f");
extern void sdfUnpackFloat(const void *x, fp_number_type *u);

extern f32 sdfPackFloat(const fp_number_type *u);

extern f64 __make_dp(s32 kind, s32 sign, s32 exp, s64 mant);

#define va_start(ap, last) __builtin_stdarg_start((ap), last)

extern s32 _vfprintf_r(_reent *r, FILE *fp, const char *fmt, va_list ap);

typedef union f32_bits {
    f32 f;
    u32 u;
    struct {
        u32 fraction : 23;
        u32 exponent : 8;
        u32 sign : 1;
    } fields;
} f32_bits;

typedef union sdfDoubleBits_t {
    double value;
    struct {
        u64 fraction : 52;
        u32 exponent : 11;
        u32 sign : 1;
    } fields;
} sdfDoubleBits_t;

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type_df;

extern f64 __pack_df(const fp_number_type_df *u);

void sdfUnpackDouble(const double *x, fp_number_type_df *u) __asm__("__unpack_d");
extern void sdfUnpackDouble(const double *x, fp_number_type_df *u);

extern const fp_number_type_df *libc_2D1590(const fp_number_type_df *a, const fp_number_type_df *b, fp_number_type_df *r);

extern s32 __fpcmp_parts_df(const fp_number_type_df *a, const fp_number_type_df *b);

extern const fp_number_type_df libgccDfInvalidResult;

static inline s32 dfIsNaN(const fp_number_type_df *number) {
    return (u32)number->class < 2;
}

static inline s32 dfIsZero(const fp_number_type_df *number) {
    return number->class == 2;
}

static inline s32 dfIsInfinity(const fp_number_type_df *number) {
    return number->class == 4;
}

void __do_global_dtors(void);

void __do_global_ctors(void);

void __main(void);

f64 fptodp(f32 x);

const fp_number_type_df *libc_2D1590(const fp_number_type_df *a, const fp_number_type_df *b,
                                     fp_number_type_df *result);

f64 dpadd(double a, double b);

f64 dpsub(double a, double b);

static inline const fp_number_type_df *dfMultiplyParts(fp_number_type_df *left,
                                                       fp_number_type_df *right,
                                                       fp_number_type_df *result) {
    u64 leftLow;
    u64 leftHigh;
    u64 rightLow;
    u64 rightHigh;
    u64 lowProduct;
    u64 crossLeft;
    u64 crossRight;
    u64 cross;
    u64 low;
    u64 high;
    u64 highProduct;


    if (dfIsNaN(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsNaN(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsInfinity(left)) {
        if (dfIsZero(right)) {
            return &libgccDfInvalidResult;
        }
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsInfinity(right)) {
        if (dfIsZero(left)) {
            return &libgccDfInvalidResult;
        }
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsZero(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsZero(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }

    leftLow = (u64)left->fraction & 0xFFFFFFFFULL;
    leftHigh = (u64)left->fraction >> 32;
    rightLow = (u64)right->fraction & 0xFFFFFFFFULL;
    rightHigh = (u64)right->fraction >> 32;
    lowProduct = rightLow * leftLow;
    crossLeft = rightHigh * leftLow;
    crossRight = rightLow * leftHigh;
    highProduct = rightHigh * leftHigh;
    {
        u64 upperAccum = 0;
        u64 lowerAccum;
        u64 shiftedCross;
        cross = crossLeft + crossRight;
        if (cross < crossLeft) {
            upperAccum += (u64)1 << 32;
        }
        shiftedCross = (cross << 32) & 0xFFFFFFFF00000000ULL;
        lowerAccum = lowProduct + shiftedCross;
        if (lowerAccum < lowProduct) {
            upperAccum++;
        }
        upperAccum += ((cross >> 32) & 0xFFFFFFFFULL) + highProduct;
        high = upperAccum;
        low = lowerAccum;
    }

    result->normal_exp = left->normal_exp + right->normal_exp;
    result->sign = left->sign != right->sign;
    result->normal_exp += 4;
    while (high > (~(u64)0 >> 3)) {
        result->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= (u64)1 << 63;
        }
        high >>= 1;
    }
    while (high <= (~(u64)0 >> 4)) {
        result->normal_exp--;
        high <<= 1;
        if (low & ((u64)1 << 63)) {
            high |= 1;
        }
        low <<= 1;
    }

    result->class = 3;
    result->fraction = high;
    return result;
}

f64 dpmul(f64 a, f64 b);

s32 dpcmp(double a, double b);

f64 litodp(s32 n);

s32 dptoli(f64 value);

f64 __make_dp(s32 kind, s32 sign, s32 exp, s64 mant);

f32 sdfPackQuad(s32 kind, s32 sign, s32 exp, u32 mant);

#ifdef FIX_BUGS
f32 dptofp(double x);
#else
#endif

u32 dptoul(f64 value);

u8 *libc_2D1E08(u8 *p, u32 *out);

u8 *libc_2D1E50(u8 *p, s32 *out);

static inline s32 fde_compare(u32 *left, u32 *right) {
    return (s32)(left[2] - right[2]);
}

void libc_2D1EA8(fde_vector *left, const fde_vector *right);

typedef struct {
    fde_vector linear;
    fde_vector erratic;
} fde_accumulator;

extern u32 *D_0059AD5C ;
static inline void
fde_split (fde_vector *linear, fde_vector *erratic) {

  u32 count = linear->count;
  u32 **chain_end = &D_0059AD5C;
  u32 i, j, k;

  /* This should optimize out, but it is wise to make sure this assumption
     is correct. Should these have different sizes, we cannot cast between
     them and the overlaying onto ERRATIC will not work.  */
  if (sizeof (u32 *) != sizeof (u32 **))
    abort ();

  for (i = 0; i < count; i++)
    {
      u32 **probe;

      for (probe = chain_end;
           probe != &D_0059AD5C && fde_compare (linear->array[i], *probe) < 0;
           probe = chain_end)
        {
          chain_end = (u32 **)erratic->array[probe - linear->array];
          erratic->array[probe - linear->array] = NULL;
        }
      erratic->array[i] = (u32 *)chain_end;
      chain_end = &linear->array[i];
    }

  /* Each entry in LINEAR which is part of the linear sequence we have
     discovered will correspond to a non-NULL entry in the chain we built in
     the ERRATIC array.  */
  for (i = j = k = 0; i < count; i++)
    if (erratic->array[i])
      linear->array[j++] = linear->array[i];
    else
      erratic->array[k++] = linear->array[i];
  linear->count = j;
  erratic->count = k;
}

static inline void
frame_heapsort (fde_vector *erratic) {
  /* For a description of this algorithm, see:
     Samuel P. Harbison, Guy L. Steele Jr.: C, a reference manual, 2nd ed.,
     p. 60-61. */
  u32 ** a = erratic->array;
  /* A portion of the array is called a "heap" if for all i>=0:
     If i and 2i+1 are valid indices, then a[i] >= a[2i+1].
     If i and 2i+2 are valid indices, then a[i] >= a[2i+2]. */
#define SWAP(x,y) do { u32 * tmp = x; x = y; y = tmp; } while (0)
  u32 n = erratic->count;
  u32 m = n;
  u32 i;

  while (m > 0)
    {
      /* Invariant: a[m..n-1] is a heap. */
      m--;
      for (i = m; 2*i+1 < n; )
        {
          if (2*i+2 < n
              && fde_compare (a[2*i+2], a[2*i+1]) > 0
              && fde_compare (a[2*i+2], a[i]) > 0)
            {
              SWAP (a[i], a[2*i+2]);
              i = 2*i+2;
            }
          else if (fde_compare (a[2*i+1], a[i]) > 0)
            {
              SWAP (a[i], a[2*i+1]);
              i = 2*i+1;
            }
          else
            break;
        }
    }
  while (n > 1)
    {
      /* Invariant: a[0..n-1] is a heap. */
      n--;
      SWAP (a[0], a[n]);
      for (i = 0; 2*i+1 < n; )
        {
          if (2*i+2 < n
              && fde_compare (a[2*i+2], a[2*i+1]) > 0
              && fde_compare (a[2*i+2], a[i]) > 0)
            {
              SWAP (a[i], a[2*i+2]);
              i = 2*i+2;
            }
          else if (fde_compare (a[2*i+1], a[i]) > 0)
            {
              SWAP (a[i], a[2*i+1]);
              i = 2*i+1;
            }
          else
            break;
        }
    }
#undef SWAP
}

u32 **
libc_2D1FA0 (fde_accumulator *accu, u32 count);

void __register_frame_info(void *fn, void *entry);

void __register_frame(void *fn);

s32 __register_frame_info_table(void *fn, void *entry);

s32 __register_frame_table(void *fn);

void *__deregister_frame_info(void *fn);

void __deregister_frame(void *fn);

s32 libc_2D2728(u32 *p);

void libc_2D2768(u32 *p, fde_vector *list, u32 *pmin, u32 *pmax);

void *libc_2D27F8(u32 *p, u32 addr);

extern u32 **libc_2D1FA0(fde_accumulator *vectors, u32 count);

static inline s32 start_fde_sort(fde_accumulator *vectors, u32 count) {
    vectors->linear.array = count ? malloc(count * sizeof(u32 *)) : NULL;
    vectors->erratic.array = vectors->linear.array ? malloc(count * sizeof(u32 *)) : NULL;
    vectors->linear.count = 0;
    vectors->erratic.count = 0;
    return vectors->linear.array != NULL;
}

void libc_2D2850(object *entry);

u32 *libc_2D29B8(u32 pc);

typedef struct {
    char *augmentation;
    void *ehPointer;
    u32 codeAlignment;
    s32 dataAlignment;
    u32 returnRegister;
} cieInfo_t;

typedef struct __attribute__((packed)) {
    void *value;
} cieEncodedPointer_t;

extern const char libgccCieAugEmpty[];
extern const char libgccCieAugEh[];
extern s32 strcmp(const char *left, const char *right);
extern u32 strlen(const char *text);

u8 *libc_2D2B60(u32 *frame, cieInfo_t *info);

typedef struct {
    void *cfa;
    void *ehPointer;
    s64 cfaOffset;
    s64 baseOffset;
    s64 argumentSize;
    s64 registerOrOffset[123];
    u16 cfaRegister;
    u16 returnColumn;
    u8 saved[123];
    u8 indirect;
} frameState_t;

SIZE_CHECK(frameState_size_must_be_0x478, frameState_t, 0x478);

u8 *libc_2D2C70(u8 *p, frameState_t *state);

typedef struct frameStateInternal {
    frameState_t state;
    struct frameStateInternal *savedState;
} frameStateInternal_t;

SIZE_CHECK(frameStateInternal_size_must_be_0x480, frameStateInternal_t, 0x480);

typedef union __attribute__((packed)) {
    u16 half;
    u32 word;
} cfiEncodedValue_t;

extern const fp_number_type_df libgccDfInvalidResult;

extern const char libgccCieAugEmpty[8];

extern const char libgccCieAugEh[8];

u8 *libc_2D2D90(u8 *p, frameStateInternal_t *state, cieInfo_t *info, u32 *location);

frameState_t *libc_2D31E0(u32 pc, frameState_t *output);

typedef union {
    struct { s32 low, high; } words;
    s64 value;
} libgccWideProduct_t;

s64 __muldi3(s64 left, s64 right);

// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackFloat
void sdfUnpackFloat(const void *input, fp_number_type *number) {
    f32_bits bits;
    u32 exponent;
    u32 fraction;

    bits.f = *(const f32 *)input;
    exponent = (bits.u >> 23) & 0xFF;
    fraction = bits.u & 0x7FFFFF;
    number->sign = bits.u >> 31;
    if (exponent == 0) {
        number->class = 2;
        return;
    }
    number->normal_exp = exponent - 127;
    number->class = 3;
    number->fraction = (fraction << 7) | 0x40000000;
}

f32 sdfPackQuad(s32 kind, s32 sign, s32 exp, u32 mant);

f64 __pack_df(const fp_number_type_df *u);

// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackDouble
void sdfUnpackDouble(const double *x, fp_number_type_df *u) {
    sdfDoubleBits_t input;
    u64 fraction;
    u32 exponent;

    input.value = *x;
    exponent = input.fields.exponent;
    fraction = input.fields.fraction;
    u->sign = input.fields.sign;
    if (exponent == 0) {
        u->class = 2;
    } else if (exponent == 0x7FF) {
        u->normal_exp = 0x3FF;
        if (fraction == 0) {
            u->class = 4;
            u->fraction = (u64)1 << 60;
        } else {
            if (fraction & ((u64)1 << 51)) {
                u->class = 1;
            } else {
                u->class = 0;
            }
            u->fraction = fraction;
        }
    } else {
        fraction = (fraction << 8) | ((u64)1 << 60);
        u->normal_exp = exponent - 0x3FF;
        u->class = 3;
        u->fraction = fraction;
    }
}

s32 __fpcmp_parts_df(const fp_number_type_df *a, const fp_number_type_df *b);

static inline s32 sfIsZero(const fp_number_type *number) {
    return number->class == 2;
}

f32 sdfPackFloat(const fp_number_type *number);
