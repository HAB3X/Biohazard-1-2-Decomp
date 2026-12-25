// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > system > UTY_MulDivRound_f2.c */
/* CRI utilities: a multiplication and a division, rounded.
   From a matched decomp.me scratch (decomp.me/scratch/IeX9K).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef double Float64;

Float64 floor(Float64);

/* Works out `value` times `factor` divided by `divident` (the code's spelling of "divisor"), rounded to the nearest
   whole number. Dividing by 0 gives the largest or the smallest number there is, by the sign the answer would have.
   Name: CRI's, from Monster Hunter's symbol list. The movie decoder uses it while a movie plays, to turn its time
   stamps into time codes (sfmpv_Pts2Tc, sfmpv_ReformTc).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME IeX9K.c UTY_MulDivRound
Sint32 UTY_MulDivRound(Sint32 value, Sint32 factor, Sint32 divident) {
    Float64 result;

    if (divident == 0) {
        return ((value ^ factor) >= 0) ? 0x7FFFFFFF : 0x80000000;
    }

    result =  (((Float64)value * (Float64)factor) / divident) + 0.5;
    result = floor(result);
    return result;
}
