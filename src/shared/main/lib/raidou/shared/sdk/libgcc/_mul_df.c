// cc: ee-gcc2.96 -O2 -G0 -DASM_ROOT -DVERSION_ -DSKIP_ASM
/* From Raidou's decomp (Megami-Decomps/raidou-decomp, used with the author's permission): src/shared/sdk/libgcc/_mul_df.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define __pack_df __pack_d
#define libgccDfInvalidResult __thenan_df
#define sdfUnpackDouble __unpack_d
#include "raidou/common.h"
#include "raidou/ps2asm.h"
#include "raidou/sdk_libc.h"
#include "raidou/sdk_libkernl.h"

typedef struct _reent _reent;

typedef struct __sbuf {
    u8 *_base;
    s32 _size;
} __sbuf;

typedef struct __sFILE {
    u8 *_p;
    s32 _r;
    s32 _w;
    s16 _flags;
    s16 _file;
    __sbuf _bf;
    s32 _lbfsize;
    void *_cookie;
    s32 (*_read)(void *cookie, char *buf, s32 n);
    s32 (*_write)(void *cookie, const char *buf, s32 n);
    long (*_seek)(void *cookie, s32 offset, s32 whence);
    s32 (*_close)(void *cookie);
    __sbuf _ub;
    u8 *_up;
    s32 _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    __sbuf _lb;
    s32 _blksize;
    s32 _offset;
    _reent *_data;
} FILE;

typedef struct __siov {
    void *iov_base;
    u32 iov_len;
} __siov;

typedef struct __suio {
    __siov *uio_iov;
    s32 uio_iovcnt;
    s32 uio_resid;
} __suio;

typedef struct _Bigint {
    struct _Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} _Bigint;

typedef struct _glue {
    struct _glue *next;
    s32 niobs;
    FILE *iobs;
} _glue;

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

typedef struct _atexit {
    struct _atexit *_next;
    s32 _ind;
    void (*_fns[32])(void);
} _atexit;

extern struct _reent {
    s32 _errno;
    FILE *_stdin;
    FILE *_stdout;
    FILE *_stderr;
    s32 _inc;
    char _emergency[25];
    s32 _current_category;
    const char *_current_locale;
    s32 __sdidinit;
    void (*__cleanup)(struct _reent *r);
    _Bigint *_result;
    s32 _result_k;
    _Bigint *_p5s;
    _Bigint **_freelist;
    u8 _unused[0xF8];
    _atexit *_atexit;
    _atexit _atexit0;
    void (**_sig_func)(s32 sig);
    struct _glue __sglue;
    FILE __sf[3];
};

typedef struct fp_number_type {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u32 fraction;
} fp_number_type;

#define va_start(ap, last) __builtin_stdarg_start((ap), last)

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
extern void sdfUnpackDouble(const double *x, fp_number_type_df *u);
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

static inline s32 fde_compare(u32 *left, u32 *right) {
    return (s32)(left[2] - right[2]);
}

typedef struct {
    fde_vector linear;
    fde_vector erratic;
} fde_accumulator;

static inline s32 start_fde_sort(fde_accumulator *vectors, u32 count) {
    vectors->linear.array = count ? malloc(count * sizeof(u32 *)) : NULL;
    vectors->erratic.array = vectors->linear.array ? malloc(count * sizeof(u32 *)) : NULL;
    vectors->linear.count = 0;
    vectors->erratic.count = 0;
    return vectors->linear.array != NULL;
}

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

typedef struct frameStateInternal {
    frameState_t state;
    struct frameStateInternal *savedState;
} frameStateInternal_t;

SIZE_CHECK(frameStateInternal_size_must_be_0x480, frameStateInternal_t, 0x480);

typedef union __attribute__((packed)) {
    u16 half;
    u32 word;
} cfiEncodedValue_t;

f64 __pack_df(const fp_number_type_df *u);
void sdfUnpackDouble(const double *x, fp_number_type_df *u);

static inline s32 sfIsZero(const fp_number_type *number) {
    return number->class == 2;
}

// src: RAIDOU src/shared/sdk/libgcc/_mul_df.c dpmul
f64 dpmul(f64 a, f64 b) {
    fp_number_type_df left;
    fp_number_type_df right;
    fp_number_type_df result;

    sdfUnpackDouble(&a, &left);
    sdfUnpackDouble(&b, &right);
    return __pack_df(dfMultiplyParts(&left, &right, &result));
}
