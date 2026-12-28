// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > mpc_2.c */
/* The movie decoder's _copyAddRefImage. Its makers wrote it in assembly with the EE's 128-bit instructions; the
   body here is that assembly pasted into C, not C the compiler turned into it.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is LICENSES/borrowed-kfiv.txt):
   src/sce/libmpeg/mpc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg/libmpeg_2.h"
#include "sdk/libmpeg/libmpeg_internal.h"
#include "sdk/libkernl/eeregs_2.h"
#include "sdk/libkernl/eekernel_5.h"
#include "libc/stdio_3.h"

/* Builds one 16-by-16 block of the picture (384 bytes: 256 of brightness, 128 of colour) from an area of an earlier
   picture plus the stored changes: adds the two, keeps each sum between 0 and 255 (D_00143CB0 holds the 255s), and
   packs the result from 16-bit numbers to bytes. In: `dst`, where the block goes; `ref`, the earlier picture's area;
   `diff`, the changes. _doMC in mpc.c calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (paddh, pminh,
   pmaxh and ppacb), and the compiler has no C form for those. */
// src: KFIV src/sce/libmpeg/mpc.c _copyAddRefImage
void _copyAddRefImage(void *dst, void *ref, void *diff) {
    __asm__ __volatile__(".set noreorder\n"
                         "addiu $12, $0, 0x18\n"
                         "lui $10, %%hi(D_00143CB0)\n"
                         "addiu $10, $10, %%lo(D_00143CB0)\n"
                         "lq $11, 0x0($10)\n"
                         /* 24 passes: add 16 numbers, keep each from 0 to 255, store them as 16 bytes. */
                         "1:\n"
                         "lq $8, 0x0($5)\n"
                         "addi $12, $12, -0x1\n"
                         "lq $13, 0x0($6)\n"
                         "addiu $4, $4, 0x10\n"
                         "lq $9, 0x10($5)\n"
                         "paddh $8, $8, $13\n"
                         "lq $2, 0x10($6)\n"
                         "pminh $8, $8, $11\n"
                         "paddh $9, $9, $2\n"
                         "pmaxh $8, $8, $0\n"
                         "pminh $9, $9, $11\n"
                         "addiu $5, $5, 0x20\n"
                         "pmaxh $9, $9, $0\n"
                         "addiu $6, $6, 0x20\n"
                         "ppacb $10, $9, $8\n"
                         "bnez $12, 1b\n"
                         "sq $10, -0x10($4)\n"
                         ".set reorder\n" ::
                             : "$2", "$8", "$9", "$10", "$11", "$12", "$13", "memory");
}
