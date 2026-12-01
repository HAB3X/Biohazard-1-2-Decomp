// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/dp_bit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/support/dp_bit.h"
#include "dw4/support/softfloat.h"

#define MAX_SI_INT ((SItype)((unsigned)(~0) >> 1))
#define MAX_USI_INT ((USItype)~0)
#define F_D_BITOFF (52 + 8 - (23 + 7))

FLO_type __pack_d(fp_number_type *src);

void __unpack_d(FLO_union_type *src, fp_number_type *dst);

fp_number_type *_fpadd_parts(fp_number_type *a, fp_number_type *b, fp_number_type *tmp);

FLO_type dpadd(FLO_type arg_a, FLO_type arg_b);

FLO_type dpsub(FLO_type arg_a, FLO_type arg_b);

FLO_type dpmul(FLO_type arg_a, FLO_type arg_b);

FLO_type dpdiv(FLO_type arg_a, FLO_type arg_b);

int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);


// src: DW4 src/libgcc/dp_bit.c dpcmp
SItype dpcmp(FLO_type arg_a, FLO_type arg_b) {
    fp_number_type a;
    fp_number_type b;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    __unpack_d((FLO_union_type *)&arg_b, &b);
    return __fpcmp_parts_d(&a, &b);
}

FLO_type litodp(SItype arg_a);

SItype dptoli(FLO_type arg_a);

DFtype __make_dp(fp_class_type class, unsigned int sign, int exp, UDItype frac);

SFtype dptofp(DFtype arg_a);

USItype dptoul(FLO_type arg_a);
