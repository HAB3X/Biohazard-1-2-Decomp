// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef int SItype;
typedef unsigned int USItype;
typedef long DItype;
typedef unsigned long UDItype;
typedef float SFtype;
typedef double DFtype;

#define WORD_SIZE (sizeof (SItype) * 8)
#define HIGH_HALFWORD_COEFF (((UDItype) 1) << (WORD_SIZE / 2))
#define HIGH_WORD_COEFF (((UDItype) 1) << WORD_SIZE)
extern UDItype func_0011B970(DFtype a);

DItype func_0011BA88(DFtype a);

UDItype func_0011BB00(SFtype original_a);

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BC28;
typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BC28;
__inline__ int fp_iszero(fpn_0011BC28 *x);

float SoftFloat_PackFloat(fpn_0011BC28 *src);

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BCE0;
typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BCE0;

// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackFloat
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst) __asm__("__unpack_f");
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst) {
  unsigned int fraction = src->bits.fraction;
  int exp = src->bits.exp;
  int sign = src->bits.sign;

  dst->sign = sign;
  if (exp == 0)
    {
      dst->class = 2;
    }
  else
    {
      dst->normal_exp = exp - 127;
      dst->class = 3;
      dst->fraction.ll = (fraction << 7) | (1 << 30);
    }
}

#include "syphon/types.h"
typedef struct { int a; int b; int c; int d; } ReqBD40;
#if 0 /* merge_units */
extern void SoftFloat_PackFloat(ReqBD40* req);
#endif /* merge_units */
#define SoftFloat_PackFloat(a0) ((void)SoftFloat_PackFloat((fpn_0011BC28 *)(a0))) /* merge_units */

void SoftFloat_MakeFloat(int a, int b, int c, int d);
#undef SoftFloat_PackFloat /* merge_units */

typedef union { float value; unsigned int value_raw; } FLO_0011BD70;
typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BD70;
#if 0 /* merge_units */
extern void SoftFloat_UnpackFloat(FLO_0011BD70 *src, fpn_0011BD70 *dst);
#endif /* merge_units */
#define SoftFloat_UnpackFloat(a0, a1) (SoftFloat_UnpackFloat((FLO_0011BCE0 *)(a0), (fpn_0011BCE0 *)(a1))) /* merge_units */

extern double SoftFloat_MakeDouble(int class, unsigned int sign, int exp, unsigned long long frac);
double SoftFloat_FloatToDouble(float arg_a);
#undef SoftFloat_UnpackFloat /* merge_units */

typedef unsigned long fractype;
typedef unsigned int halffractype;
typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;
typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union { fractype ll; halffractype l[2]; } fraction;
} fp_number_type;
typedef union {
    DFtype value;
    fractype value_raw;
    struct {
        fractype fraction:52 ;
        unsigned int exp:11 ;
        unsigned int sign:1 ;
    } bits;
} FLO_union_type;
__inline__ int isinf_(fp_number_type *x);
__inline__ int iszero_(fp_number_type *x);
DFtype SoftFloat_PackDouble(fp_number_type *src);


/* merge_units: end func_0011BDB0 */

/* merge_units: begin sceSifStopModule */
// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackDouble
void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst) __asm__("__unpack_d");
void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst) {
    fractype fraction = src->bits.fraction;
    int exp = src->bits.exp;
    int sign = src->bits.sign;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    } else if (exp == 0x7FF) {
        dst->normal_exp = 0x3FF;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = (fractype)1 << 60;
        } else {
            if (fraction & ((fractype)1 << 51))
                dst->class = CLASS_QNAN;
            else
                dst->class = CLASS_SNAN;
            dst->fraction.ll = fraction;
        }
    } else {
        dst->normal_exp = exp - 0x3FF;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << 8) | ((fractype)1 << 60);
    }
}

typedef long intfrac;
extern fp_number_type D_00499270;
#define fp_isnan(x) ((x)->class == CLASS_QNAN || (x)->class == CLASS_SNAN)
__inline__ int fp_isinf(fp_number_type *x);
__inline__ int fp_iszero_0011BF48(fp_number_type *x);
#define LSHIFT(X) X = ((X) & 1) | ((X) >> 1)
fp_number_type *_fpadd_parts(fp_number_type *a, fp_number_type *b, fp_number_type *tmp);

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C1A8;
#if 0 /* merge_units */
extern void SoftFloat_UnpackDouble(FLO_union_type_0011C1A8* src, fp_number_type* dst);
#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */

extern DFtype SoftFloat_PackDouble(fp_number_type* src);
extern fp_number_type* _fpadd_parts(fp_number_type* a, fp_number_type* b, fp_number_type* tmp);
DFtype SoftFloat_DoubleAdd(DFtype arg_a, DFtype arg_b);
#undef SoftFloat_UnpackDouble /* merge_units */

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C200;
#if 0 /* merge_units */
extern void SoftFloat_UnpackDouble(FLO_union_type_0011C200* src, fp_number_type* dst);
#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */

DFtype SoftFloat_DoubleSub(DFtype arg_a, DFtype arg_b);
#undef SoftFloat_UnpackDouble /* merge_units */

