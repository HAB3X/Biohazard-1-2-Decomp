// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define func_0011B970 __fixunsdfdi
#define func_0011BA88 __fixdfdi

__asm__(".set nomove");  /* the original was assembled without delay-slot filling */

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

// src: SYPHON src/lib/libgcc/libgcc.c func_0011BA88
DItype func_0011BA88(DFtype a) {
  if (a < 0)
    return - func_0011B970 (-a);
  return func_0011B970 (a);
}

__asm__(".set nomove");  /* the original was assembled without delay-slot filling */
UDItype func_0011BB00(SFtype original_a);

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BC28;
typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BC28;
__inline__ int fp_iszero(fpn_0011BC28 *x);

float SoftFloat_PackFloat(fpn_0011BC28 *src);

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BCE0;
typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BCE0;
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst);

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
        fractype fraction:52 __attribute__((packed));
        unsigned int exp:11 __attribute__((packed));
        unsigned int sign:1 __attribute__((packed));
    } bits;
} FLO_union_type;
__inline__ int isinf_(fp_number_type *x);
__inline__ int iszero_(fp_number_type *x);
DFtype SoftFloat_PackDouble(fp_number_type *src);

void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst);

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

