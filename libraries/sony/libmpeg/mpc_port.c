// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > mpc_port.c */
/* The movie decoder's sixteen fetchers. A movie block is mostly "like this area of an earlier picture"; each fetcher
   reads one such area into the work area where the block is built (mpc.c explains the words and picks the fetcher from
   its two tables, _rix and _ri0). Their makers wrote them in assembly; the bodies here are that assembly pasted into C,
   not C the compiler turned into it.

   How the names work (_getRef0 in mpc.c picks the entry by the same three choices):
     _rix  brightness: one area 16 pixels wide        _ri0  colour: two areas 8 pixels wide, one after the other
     first digit 1   average the area with what the work area already holds (a second picture); 0 just stores it
     second digit 1  the area starts half a pixel across: each pixel is averaged with the one to its right
     third digit 1   the area starts half a pixel down: each pixel is averaged with the one below it

   How the bodies work: $4 is `fetch`. $14 is its dst, $13 its column, $7 its rows and later its rows_below, $5 and $6
   its left and right. Each row is cut from the 16 bytes at left and right (8 and 8 for colour) from byte `column` on,
   and its bytes are widened to 16-bit numbers. A picture is stored as blocks of 384 bytes (256 brightness, then 64 and
   64 colour), so going on into the block below skips 128 bytes (brightness) or 320 (colour).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/mpc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"

/* Reads the brightness of an area of an earlier picture, at whole-pixel places, into the work area. In: `fetch`,
   what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_000
void _rix_000(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "sll $11,$12,0x1\n"
        "li $15,-1\n"
        "mtsab $13,0\n"
        /* One row a pass. */
        "1:\n"
        "lq $8,0($5)\n"
        "addi $7,$7,-1\n"
        "lq $9,0($6)\n"
        "addu $5,$5,$12\n"
        "qfsrv $10,$9,$8\n"
        "pextlb $8,$0,$10\n"
        "pextub $9,$0,$10\n"
        "sq $8,0($14)\n"
        "addu $6,$6,$12\n"
        "sq $9,16($14)\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$11\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$15,$7\n"
        "bne $10,$0,1b\n"
        "daddu $15,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, at whole-pixel places, into the work area. In:
   `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_000
void _ri0_000(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "sll $11,$12,0x1\n"
        "mtsab $13,0\n"
        "addiu $24,$0,-1\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "li $15,-1\n"
        /* One row a pass. */
        "2:\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $9,$8,$8\n"
        "pextlb $8,$0,$9\n"
        "sq $8,0($14)\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$12\n"
        "addu $14,$14,$11\n"
        "bgtz $7,2b\n"
        "addu $6,$6,$12\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$15,$7\n"
        "bne $10,$0,2b\n"
        "daddu $15,$0,$0\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "bne $24,$0,1b\n"
        "daddu $24,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel down, into the work area. In: `fetch`, what to
   read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_001
void _rix_001(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $24,16($4)\n"
        "lq $8,0($5)\n"
        "sll $12,$24,0x1\n"
        "lq $9,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $10,$9,$8\n"
        "pextlb $8,$0,$10\n"
        "addiu $11,$0,-1\n"
        "beq $7,$0,2f\n"
        "pextub $9,$0,$10\n"
        /* One row a pass. */
        "1:\n"
        "addu $5,$5,$24\n"
        "addu $6,$6,$24\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "qfsrv $2,$15,$10\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "paddh $2,$8,$10\n"
        "paddh $3,$9,$15\n"
        "por $8,$10,$0\n"
        "por $9,$15,$0\n"
        "paddh $2,$2,$25\n"
        "paddh $3,$3,$25\n"
        "psrlh $2,$2,0x1\n"
        "psrlh $3,$3,0x1\n"
        "sq $2,0($14)\n"
        "sq $3,16($14)\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$12\n"
        "2:\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel down, into the work area. In: `fetch`,
   what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_001
void _ri0_001(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "addiu $11,$0,1\n"
        "sll $24,$12,0x1\n"
        "mtsab $13,0\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "ori $11,$11,0x8000\n"
        "beq $7,$0,3f\n"
        "pextlb $15,$0,$8\n"
        /* One row a pass. */
        "2:\n"
        "addu $5,$5,$12\n"
        "addu $6,$6,$12\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $10,$0,$8\n"
        "addi $7,$7,-1\n"
        "paddh $9,$10,$15\n"
        "por $15,$10,$0\n"
        "paddh $10,$9,$25\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$24\n"
        "3:\n"
        "psrah $10,$11,0xf\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "andi $10,$11,0x1\n"
        "bne $10,$0,1b\n"
        "andi $11,$11,0xfffe\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel across, into the work area. In: `fetch`, what
   to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_010
void _rix_010(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "addiu $24,$0,1\n"
        "lw $9,16($4)\n"
        "sll $8,$9,0x1\n"
        "addiu $11,$0,-1\n"
        /* One row a pass. */
        "1:\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $2,$15,$10\n"
        "qfsrv $3,$10,$15\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "mtsab $24,0\n"
        "qfsrv $3,$3,$2\n"
        "pextlb $2,$0,$3\n"
        "pextub $3,$0,$3\n"
        "paddh $10,$10,$2\n"
        "paddh $15,$15,$3\n"
        "paddh $2,$10,$25\n"
        "paddh $3,$15,$25\n"
        "psrlh $2,$2,0x1\n"
        "psrlh $3,$3,0x1\n"
        "sq $2,0($14)\n"
        "sq $3,16($14)\n"
        "addu $5,$5,$9\n"
        "addu $6,$6,$9\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$8\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel across, into the work area. In: `fetch`,
   what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_010
void _ri0_010(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "addiu $24,$0,1\n"
        "addiu $12,$0,-1\n"
        "lw $3,16($4)\n"
        "sll $2,$3,0x1\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
        /* One row a pass. */
        "2:\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$3\n"
        "addu $6,$6,$3\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "paddh $10,$9,$8\n"
        "paddh $10,$10,$25\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$2\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "bne $12,$0,1b\n"
        "daddu $12,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel across and half a pixel down, into the work
   area. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_011
void _rix_011(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "psllh $25,$25,0x1\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "addiu $24,$0,1\n"
        "lq $8,0($5)\n"
        "lq $9,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $10,$9,$8\n"
        "qfsrv $15,$8,$9\n"
        "pextlb $8,$0,$10\n"
        "pextub $9,$0,$10\n"
        "addiu $11,$0,-1\n"
        "mtsab $24,0\n"
        "qfsrv $15,$15,$10\n"
        "pextlb $10,$0,$15\n"
        "pextub $15,$0,$15\n"
        "paddh $8,$8,$10\n"
        "beq $7,$0,2f\n"
        "paddh $9,$9,$15\n"
        /* One row a pass. */
        "1:\n"
        "addu $5,$5,$12\n"
        "addu $6,$6,$12\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $2,$15,$10\n"
        "qfsrv $3,$10,$15\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "mtsab $24,0\n"
        "qfsrv $3,$3,$2\n"
        "pextlb $2,$0,$3\n"
        "pextub $3,$0,$3\n"
        "paddh $10,$10,$2\n"
        "paddh $15,$15,$3\n"
        "paddh $2,$8,$10\n"
        "paddh $3,$9,$15\n"
        "por $8,$10,$0\n"
        "por $9,$15,$0\n"
        "paddh $2,$2,$25\n"
        "paddh $3,$3,$25\n"
        "psrlh $2,$2,0x2\n"
        "psrlh $3,$3,0x2\n"
        "sq $2,0($14)\n"
        "sll $10,$12,0x1\n"
        "sq $3,16($14)\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$10\n"
        "2:\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel across and half a pixel down, into the
   work area. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_011
void _ri0_011(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "psllh $25,$25,0x1\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "addiu $24,$0,1\n"
        "addiu $11,$0,1\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addu $5,$5,$12\n"
        "ori $11,$11,0x8000\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "beq $7,$0,3f\n"
        "paddh $15,$9,$8\n"
        /* One row a pass. */
        "2:\n"
        "addu $6,$6,$12\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$12\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "paddh $10,$9,$8\n"
        "paddh $9,$10,$15\n"
        "por $15,$10,$0\n"
        "paddh $10,$9,$25\n"
        "sll $8,$12,0x1\n"
        "psrlh $10,$10,0x2\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$8\n"
        "3:\n"
        "psrah $10,$11,0xf\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "andi $10,$11,0x1\n"
        "bne $10,$0,1b\n"
        "andi $11,$11,0xfffe\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, at whole-pixel places, and averages it with what the work
   area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_100
void _rix_100(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $9,16($4)\n"
        "sll $8,$9,0x1\n"
        "addiu $11,$0,-1\n"
        "mtsab $13,0\n"
        /* One row a pass. */
        "1:\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "qfsrv $2,$15,$10\n"
        "pextlb $10,$0,$2\n"
        "pextub $15,$0,$2\n"
        /* Average with what the work area holds. */
        "lq $2,0($14)\n"
        "lq $3,16($14)\n"
        "paddh $2,$2,$10\n"
        "paddh $3,$3,$15\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "paddh $10,$2,$25\n"
        "psrlh $2,$10,0x1\n"
        "paddh $10,$3,$25\n"
        "psrlh $3,$10,0x1\n"
        "sq $2,0($14)\n"
        "sq $3,16($14)\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$9\n"
        "addu $14,$14,$8\n"
        "bgtz $7,1b\n"
        "addu $6,$6,$9\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, at whole-pixel places, and averages them with what
   the work area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_100
void _ri0_100(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "addiu $12,$0,-1\n"
        "lw $3,16($4)\n"
        "sll $2,$3,0x1\n"
        "mtsab $13,0\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
        /* One row a pass. */
        "2:\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$3\n"
        "addu $6,$6,$3\n"
        /* Average with what the work area holds. */
        "lq $8,0($14)\n"
        "paddh $10,$9,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$2\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "bne $12,$0,1b\n"
        "daddu $12,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel down, and averages it with what the work area
   holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_101
void _rix_101(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "lq $8,0($5)\n"
        "lq $9,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $10,$9,$8\n"
        "sll $24,$12,0x1\n"
        "pextlb $8,$0,$10\n"
        "addiu $11,$0,-1\n"
        "beq $7,$0,2f\n"
        "pextub $9,$0,$10\n"
        /* One row a pass. */
        "1:\n"
        "addu $5,$5,$12\n"
        "addu $6,$6,$12\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "qfsrv $2,$15,$10\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "paddh $2,$8,$10\n"
        "paddh $3,$9,$15\n"
        "por $8,$10,$0\n"
        "por $9,$15,$0\n"
        "paddh $2,$2,$25\n"
        "paddh $3,$3,$25\n"
        "psrlh $2,$2,0x1\n"
        "psrlh $3,$3,0x1\n"
        /* Average with what the work area holds. */
        "lq $10,0($14)\n"
        "lq $15,16($14)\n"
        "paddh $2,$2,$10\n"
        "paddh $3,$3,$15\n"
        "paddh $10,$2,$25\n"
        "psrlh $2,$10,0x1\n"
        "pcgth $10,$3,$0\n"
        "psrlh $10,$10,0xf\n"
        "paddh $10,$3,$10\n"
        "psrlh $3,$10,0x1\n"
        "sq $2,0($14)\n"
        "sq $3,16($14)\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$24\n"
        "2:\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel down, and averages them with what the
   work area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_101
void _ri0_101(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "addiu $11,$0,1\n"
        "sll $24,$12,0x1\n"
        "mtsab $13,0\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "ori $11,$11,0x8000\n"
        "beq $7,$0,3f\n"
        "pextlb $15,$0,$8\n"
        /* One row a pass. */
        "2:\n"
        "addu $5,$5,$12\n"
        "addu $6,$6,$12\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $10,$0,$8\n"
        "addi $7,$7,-1\n"
        "paddh $9,$10,$15\n"
        "por $15,$10,$0\n"
        "paddh $10,$9,$25\n"
        "psrlh $10,$10,0x1\n"
        /* Average with what the work area holds. */
        "lq $8,0($14)\n"
        "paddh $10,$10,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$24\n"
        "3:\n"
        "psrah $10,$11,0xf\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "andi $10,$11,0x1\n"
        "bne $10,$0,1b\n"
        "andi $11,$11,0xfffe\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel across, and averages it with what the work
   area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_110
void _rix_110(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "addiu $24,$0,1\n"
        "lw $9,16($4)\n"
        "sll $8,$9,0x1\n"
        "addiu $11,$0,-1\n"
        /* One row a pass. */
        "1:\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $2,$15,$10\n"
        "qfsrv $3,$10,$15\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "mtsab $24,0\n"
        "qfsrv $3,$3,$2\n"
        "pextlb $2,$0,$3\n"
        "pextub $3,$0,$3\n"
        "paddh $10,$10,$2\n"
        "paddh $15,$15,$3\n"
        "paddh $2,$10,$25\n"
        "paddh $3,$15,$25\n"
        "psrlh $2,$2,0x1\n"
        "psrlh $3,$3,0x1\n"
        /* Average with what the work area holds. */
        "lq $10,0($14)\n"
        "lq $15,16($14)\n"
        "paddh $2,$2,$10\n"
        "paddh $3,$3,$15\n"
        "paddh $10,$2,$25\n"
        "psrlh $2,$10,0x1\n"
        "pcgth $10,$3,$0\n"
        "psrlh $10,$10,0xf\n"
        "paddh $10,$3,$10\n"
        "psrlh $3,$10,0x1\n"
        "sq $2,0($14)\n"
        "sq $3,16($14)\n"
        "addu $5,$5,$9\n"
        "addu $6,$6,$9\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$8\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel across, and averages them with what the
   work area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_110
void _ri0_110(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "addiu $24,$0,1\n"
        "addiu $12,$0,-1\n"
        "lw $3,16($4)\n"
        "sll $2,$3,0x1\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
        /* One row a pass. */
        "2:\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$3\n"
        "addu $6,$6,$3\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "paddh $10,$9,$8\n"
        "paddh $10,$10,$25\n"
        "psrlh $10,$10,0x1\n"
        /* Average with what the work area holds. */
        "lq $8,0($14)\n"
        "paddh $10,$10,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$2\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "bne $12,$0,1b\n"
        "daddu $12,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the brightness of an area of an earlier picture, half a pixel across and half a pixel down, and averages it
   with what the work area holds. In: `fetch`, what to read and where to.
   @bug: the number added before dividing by 4, so that the result rounds to the nearest, is 2 for the first row
   only: the averaging step reuses its register ($25) and leaves 1 there. Later rows can come out one step of
   brightness too dark.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _rix_111
void _rix_111(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "psllh $25,$25,0x1\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $7,8($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $24,16($4)\n"
        "addiu $12,$0,1\n"
        "lq $8,0($5)\n"
        "lq $9,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $10,$9,$8\n"
        "qfsrv $15,$8,$9\n"
        "pextlb $8,$0,$10\n"
        "pextub $9,$0,$10\n"
        "addiu $11,$0,-1\n"
        "mtsab $12,0\n"
        "qfsrv $15,$15,$10\n"
        "pextlb $10,$0,$15\n"
        "pextub $15,$0,$15\n"
        "paddh $8,$8,$10\n"
        "beq $7,$0,2f\n"
        "paddh $9,$9,$15\n"
        /* One row a pass. */
        "1:\n"
        "addu $5,$5,$24\n"
        "addu $6,$6,$24\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "mtsab $13,0\n"
        "qfsrv $2,$15,$10\n"
        "qfsrv $3,$10,$15\n"
        "pextlb $10,$0,$2\n"
        "addi $7,$7,-1\n"
        "pextub $15,$0,$2\n"
        "mtsab $12,0\n"
        "qfsrv $3,$3,$2\n"
        "pextlb $2,$0,$3\n"
        "pextub $3,$0,$3\n"
        "paddh $10,$10,$2\n"
        "paddh $15,$15,$3\n"
        "paddh $2,$8,$10\n"
        "paddh $3,$9,$15\n"
        "por $8,$10,$0\n"
        "por $9,$15,$0\n"
        "paddh $2,$2,$25\n"
        "paddh $3,$3,$25\n"
        "psrlh $2,$2,0x2\n"
        "psrlh $3,$3,0x2\n"
        /* Average with what the work area holds. */
        "lq $10,0($14)\n"
        "lq $15,16($14)\n"
        "paddh $2,$2,$10\n"
        "paddh $3,$3,$15\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "paddh $10,$2,$25\n"
        "psrlh $2,$10,0x1\n"
        "paddh $10,$3,$25\n"
        "psrlh $3,$10,0x1\n"
        "sq $2,0($14)\n"
        "sll $10,$24,0x1\n"
        "sq $3,16($14)\n"
        "bgtz $7,1b\n"
        "addu $14,$14,$10\n"
        "2:\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

/* Reads the two colour parts of an area of an earlier picture, half a pixel across and half a pixel down, and
   averages them with what the work area holds. In: `fetch`, what to read and where to.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with mtsab, qfsrv and other 128-bit instructions,
   and the compiler has no C form for those. */
// src: DW4 src/sony/libmpeg/mpc.c _ri0_111
void _ri0_111(_sceMpegMcFetch *fetch)  {
    __asm__(
        ".set noreorder\n"
        "pnor $25,$0,$0\n"
        "psrlh $25,$25,0xf\n"
        "psllh $25,$25,0x1\n"
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "lw $13,4($4)\n"
        "lw $12,16($4)\n"
        "addiu $24,$0,1\n"
        "addiu $11,$0,1\n"
        /* One colour a pass. */
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addu $5,$5,$12\n"
        "ori $11,$11,0x8000\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "beq $7,$0,3f\n"
        "paddh $15,$9,$8\n"
        /* One row a pass. */
        "2:\n"
        "addu $6,$6,$12\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "mtsab $13,0\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$12\n"
        "mtsab $24,0\n"
        "qfsrv $10,$0,$8\n"
        "pextlb $8,$0,$10\n"
        "paddh $10,$9,$8\n"
        "paddh $9,$10,$15\n"
        "por $15,$10,$0\n"
        "paddh $10,$9,$25\n"
        "psrlh $10,$10,0x2\n"
        /* Average with what the work area holds. */
        "lq $8,0($14)\n"
        "paddh $10,$10,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "sll $8,$12,0x1\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$8\n"
        "3:\n"
        "psrah $10,$11,0xf\n"
        /* Once more, for the rows in the block below. */
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
        /* Once more, for the second colour. */
        "lw $5,20($4)\n"
        "lw $6,24($4)\n"
        "lw $14,0($4)\n"
        "addiu $5,$5,64\n"
        "addiu $6,$6,64\n"
        "addiu $14,$14,128\n"
        "andi $10,$11,0x1\n"
        "bne $10,$0,1b\n"
        "andi $11,$11,0xfffe\n"
        ".set reorder\n"
    );
}
