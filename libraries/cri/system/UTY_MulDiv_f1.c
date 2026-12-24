// cc: ee-gcc2.96 -O2 -g3
/* FILE 1 ONLY | libraries > cri > system > UTY_MulDiv_f1.c */
/* CRI utilities: a multiplication and a division without overflow.
   From a matched decomp.me scratch (decomp.me/scratch/Cuit8).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef int Sint32;
typedef long int Sint64;

/* Works out value times factor divided by divident, with the fraction dropped; the product is held in 64 bits so it
   cannot overflow. Dividing by 0 gives the largest or the smallest number there is, by the sign the answer would have.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME Cuit8.c UTY_MulDiv
Sint32 UTY_MulDiv(Sint32 value, Sint32 factor, Sint32 divident) {
    if (divident == 0) {
        return ((value ^ factor) < 0) ? 0x80000000 : 0x7FFFFFFF;
    }
    return ((Sint64)value * (Sint64)factor) / (Sint64)divident;
}
