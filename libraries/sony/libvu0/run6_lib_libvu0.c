// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > run6_lib_libvu0.c */
/* Sony's libvu0: vector and matrix maths on the VU0 coprocessor, written from the disassembly. The VU0 instructions
   are in asm blocks (the compiler cannot emit them); each function masks interrupts around its block.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/eesdk.h"

/* Words used below. The maths co-processor (VU0) keeps 32 number slots, vf0 to vf31, each holding four numbers: x, y,
   z and w (w, the fourth, is 1 for a position). vf0 always holds (0, 0, 0, 1). ACC is its running total, and Q the
   slot that takes the answer of a division or square root. Names with a dollar sign ($3, $7) are the main processor's
   own working slots. A "matrix" is a grid of 16 numbers (four rows of four) that moves, turns or scales positions.
   Each function turns interruptions (hardware signals that break into the program's work) off while it uses the
   slots, and on again after, so nothing changes the slots in the middle. The "How:" line of each opening says what
   its machine instructions do, for programmers; code notes are for programmers too. */

/* VIF0's two rows of start-up settings, which sceVpu0Reset feeds it. */
extern u128 D_00211F30[2];

/* Moves one position or direction by a matrix: the basic step of placing a model's corner in the world or on the
   screen. In: `v0`, the result; `m0`, the matrix; `v1`, the position. Written in assembly for the maths co-processor.
   How: Load the matrix's four rows and the position; add up x times row 1, y times row 2, z times row 3 and w times
   row 4 in the co-processor's running total; store the answer.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_DrawStripVolume calls it).
   Games: Both games.
   Versions: Japanese. */
void sceVu0ApplyMatrix(f32 *v0, f32 (*m0)[4], f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(m0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Combines two matrices into one that does the work of both in turn. In: `m0`, the result; `m1`, `m2`, the two.
   Written in assembly for the maths co-processor.
   How: Load m1's four rows; then, four times, take the next row of m2, move it by m1 as
   sceVu0ApplyMatrix does, and store it as the next row of the answer.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_DrawStripVolume calls it); sceVu0ViewScreenMatrix calls it too.
   Games: Both games.
   Versions: Japanese. */
void sceVu0MulMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 (*m2)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %2,%2,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1), "r"(m2) : "$7");
    if (ie) {
        EIntr();
    }
}

/* Works out the direction at right angles to two given directions (the "cross product"). The game uses it to find
   which way a surface faces. In: `v0`, the result; `v1`, `v2`, the two directions.
   How: Two of VU0's instructions made for this work out the direction square to both; its fourth number is set to 0.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_LayBufferOverScreen and compute_shadow_normals call it);
   sceVu0CameraMatrix calls it too.
   Games: Both games.
   Versions: Japanese. */
void sceVu0OuterProduct(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vopmula.xyz ACC,vf4,vf5\n\t"
        "vopmsub.xyz vf6,vf5,vf4\n\t"
        "vsub.w vf6,vf6,vf6\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* Works out how far two directions agree (the "dot product"): large when they point the same way, zero at right
   angles, negative when opposed. In: `v0`, `v1`. Out: the number.
   How: Multiply the two part by part, add the x, y and z products together, and give the sum back as the answer.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_DrawStripVolume calls it).
   Games: Both games.
   Versions: Japanese. */
f32 sceVu0InnerProduct(f32 *v0, f32 *v1) {
    f32 ret;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vmul.xyz vf5,vf4,vf5\n\t"
        "vaddy.x vf5,vf5,vf5y\n\t"
        "vaddz.x vf5,vf5,vf5z\n\t"
        "qmfc2 $2,vf5\n\t"
        "mtc1 $2,%0\n\t"
        : "=f"(ret) : "r"(v0), "r"(v1) : "$2");
    if (ie) {
        EIntr();
    }

    return ret;
}

/* Scales a direction to be exactly one unit long, keeping where it points. In: `v0`, the result; `v1`, the direction.
   How: Add up x*x + y*y + z*z; take its square root (the length) into the Q slot; divide 1 by the length; multiply x,
   y and z by that; w becomes 0.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_LayBufferOverScreen and compute_shadow_normals call it);
   sceVu0CameraMatrix and sceVu0NormalLightMatrix call it too.
   Games: Both games.
   Versions: Japanese. */
void sceVu0Normalize(f32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vmul.xyz vf5,vf4,vf4\n\t"
        "vaddy.x vf5,vf5,vf5y\n\t"
        "vaddz.x vf5,vf5,vf5z\n\t"
        /* Code note: the square-root instruction is written as its number, because the usual spelling would set one
           part of it that the original leaves clear. */
        ".word 0x4A0503BD\n\t"
        "vwaitq\n\t"
        "vaddq.x vf5,vf0,Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vsub.xyzw vf6,vf0,vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf6,vf4,Q\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Swaps a matrix's rows and columns. In: `m0`, the result; `m1`, the matrix.
   How: Done on the main processor, which can move 16 bytes at once; its "pack" instructions mix the four rows'
   numbers so that rows become columns.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0NormalLightMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0TransposeMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lq $11,0x30(%1)\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "pcpyud $11,$13,$15\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sq $11,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
    if (ie) {
        EIntr();
    }
}

/* Works out the matrix that undoes a turn-and-move matrix, for example to go from the world to a camera's own view.
   In: `m0`, the result; `m1`, the matrix.
   How: Works for a matrix that only turns and moves (no stretching): the turning part's rows and columns are swapped,
   as in sceVu0TransposeMatrix, and the new moving part is minus the old one moved by the swapped turning part. The
   last row keeps its fourth number (w).
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0CameraMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0InversMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lqc2 vf4,0x30(%1)\n\t"
        "vmove.xyzw vf5,vf4\n\t"
        "vsub.xyz vf4,vf4,vf4\n\t"
        "vmove.xyzw vf9,vf4\n\t"
        "qmfc2 $11,vf4\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "qmtc2 $8,vf6\n\t"
        "qmtc2 $9,vf7\n\t"
        "qmtc2 $10,vf8\n\t"
        "vmulax.xyz ACC,vf6,vf5x\n\t"
        "vmadday.xyz ACC,vf7,vf5y\n\t"
        "vmaddz.xyz vf4,vf8,vf5z\n\t"
        "vsub.xyz vf4,vf9,vf4\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sqc2 vf4,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
    if (ie) {
        EIntr();
    }
}

/* Divides all four numbers of a position or direction by one number. In: `v0`, the result; `v1`; `q`, the divisor.
   How: Work out 1 / q in the Q slot, then multiply all four parts by it.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0DivVector(f32 *v0, f32 *v1, f32 q) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw vf4,vf4,Q\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(q) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Divides the first three numbers (x, y, z) of a position or direction by one number. In: `v0`, the result; `v1`; `q`,
   the divisor.
   How: As sceVu0DivVector, but only x, y and z are divided; w is kept.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0DivVectorXYZ(f32 *v0, f32 *v1, f32 q) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf4,vf4,Q\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(q) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Finds a point part-way between two points. In: `v0`, the result; `v1`, `v2`, the two points; `t`, how much of `v1`
   to take, from 0 (all `v2`) to 1 (all `v1`).
   How: Work out 1 - t (using vf0's fourth number, which is always 1), then the answer is v1 times t plus v2 times
   (1 - t), all four parts.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0InterVector(f32 *v0, f32 *v1, f32 *v2, f32 t) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2 $8,vf6\n\t"
        "vaddw.x vf7,vf0,vf0w\n\t"
        "vsub.x vf8,vf7,vf6\n\t"
        "vmulax.xyzw ACC,vf4,vf6x\n\t"
        "vmaddx.xyzw vf9,vf5,vf8x\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Adds two positions or directions, number by number. In: `v0`, the result; `v1`, `v2`.
   How: Load both, add part by part, store.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0AddVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vadd.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* Subtracts one position or direction from another, number by number. The result is the direction and distance from
   the second to the first. In: `v0`, the result; `v1`, `v2`.
   How: Load both, subtract part by part, store.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0SubVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vsub.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* Multiplies two sets of four numbers, number by number (for example, to tint one colour by another). In: `v0`, the
   result; `v1`, `v2`.
   How: Load both, multiply part by part, store.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0MulVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vmul.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* Multiplies all four numbers of a position or direction by one number. In: `v0`, the result; `v1`; `s`, the number.
   How: Move s into the co-processor and multiply all four parts by it.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0NormalLightMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0ScaleVector(f32 *v0, f32 *v1, f32 s) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vmulx.xyzw vf6,vf4,vf5x\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(s) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Adds a move to a matrix: what it places ends up shifted by `tv`. In: `m0`, the result; `m1`, the matrix; `tv`, the
   shift.
   How: Copy m1's first three rows as they are; add tv's x, y and z to its last row (the place part) and store that.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0CameraMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0TransMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 *tv) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%2)\n\t"
        "lqc2 vf5,0x30(%1)\n\t"
        "lq $7,0x0(%1)\n\t"
        "lq $8,0x10(%1)\n\t"
        "lq $9,0x20(%1)\n\t"
        "vadd.xyz vf5,vf5,vf4\n\t"
        "sq $7,0x0(%0)\n\t"
        "sq $8,0x10(%0)\n\t"
        "sq $9,0x20(%0)\n\t"
        "sqc2 vf5,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1), "r"(tv) : "$7", "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* Copies the four numbers of a position or direction. In: `v0`, to; `v1`, from.
   How: One 16-byte copy on the main processor.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0LightColorMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0CopyVector(f32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $6,0x0(%1)\n\t"
        "sq $6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1) : "$6");
    if (ie) {
        EIntr();
    }
}

/* Copies a matrix (16 numbers). In: `m0`, to; `m1`, from.
   How: Four 16-byte loads, then four stores, on the main processor.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0CopyMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $6,0x0(%1)\n\t"
        "lq $7,0x10(%1)\n\t"
        "lq $8,0x20(%1)\n\t"
        "lq $9,0x30(%1)\n\t"
        "sq $6,0x0(%0)\n\t"
        "sq $7,0x10(%0)\n\t"
        "sq $8,0x20(%0)\n\t"
        "sq $9,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$6", "$7", "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* Turns four decimal numbers into whole numbers that count in sixteenths, the form the graphics chip wants for screen
   positions. In: `v0`, the result; `v1`.
   How: One instruction: each number times 16, kept as a whole number (so 2.5 becomes 40).
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0FTOI4Vector(s32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vftoi4.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Turns four decimal numbers into whole numbers, dropping the fraction. In: `v0`, the result; `v1`.
   How: One instruction: each number cut to a whole number.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0FTOI0Vector(s32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vftoi0.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Turns four whole numbers that count in sixteenths back into decimal numbers. In: `v0`, the result; `v1`.
   How: One instruction: each whole number divided by 16 back into a decimal number (the reverse of
   sceVu0FTOI4Vector).
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0ITOF4Vector(f32 *v0, s32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vitof4.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Turns four whole numbers into decimal numbers. In: `v0`, the result; `v1`.
   How: One instruction: each whole number turned into a decimal number.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0ITOF0Vector(f32 *v0, s32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vitof0.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Fills a matrix with the "no change" values: a position moved by it stays where it is. The starting point for
   building any other matrix. In: `m0`, the matrix.
   How: Build (0, 0, 0, 1) and store it as the last row; turning the four numbers round one place each time gives
   (0, 0, 1, 0), (0, 1, 0, 0) and (1, 0, 0, 0) for the rows above.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0CameraMatrix and sceVu0ViewScreenMatrix call it, and nothing in the game calls those.
   Games: Both games.
   Versions: Japanese. */
void sceVu0UnitMatrix(f32 (*m0)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "vadd.w vf4,vf4,vf0\n\t"
        "vmr32.xyzw vf5,vf4\n\t"
        "vmr32.xyzw vf6,vf5\n\t"
        "vmr32.xyzw vf7,vf6\n\t"
        "sqc2 vf4,0x30(%0)\n\t"
        "sqc2 vf5,0x20(%0)\n\t"
        "sqc2 vf6,0x10(%0)\n\t"
        "sqc2 vf7,0x0(%0)\n\t"
        : : "r"(m0));
    if (ie) {
        EIntr();
    }
}

/* Turns a matrix about the z axis. In: `m0`, the result; `m1`, the matrix; `r`, the angle in radians.
   How: First the angle is put in the form _sceVu0ecossin reads (a quarter turn, pi/2, minus the angle's size, and
   whether the angle is below zero), and _sceVu0ecossin works out its sine and cosine. Then the turning rows (cos,
   sin, 0, 0), (-sin, cos, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1) are built, and each row of m1 is moved by them into m0.
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0RotMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0RotMatrixZ(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* put the angle in the form _sceVu0ecossin reads: a quarter turn minus its size, and its sign */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf9,vf0\n\t"
        "vsub.xyz vf9,vf9,vf9\n\t"
        "vmr32.xyzw vf8,vf9\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vaddx.y vf6,vf5,vf4x\n\t"
        "vaddy.x vf6,vf5,vf4y\n\t"
        "vsubx.x vf7,vf5,vf4x\n\t"
        "vaddy.y vf7,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* Turns a matrix about the x axis. In: `m0`, the result; `m1`, the matrix; `r`, the angle in radians.
   How: As sceVu0RotMatrixZ, with the rows for the x axis: (1, 0, 0, 0), (0, cos, sin, 0), (0, -sin, cos, 0), (0, 0, 0,
   1).
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0RotMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0RotMatrixX(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* put the angle in the form _sceVu0ecossin reads: a quarter turn minus its size, and its sign */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf8,vf5\n\t"
        "vmove.xyzw vf9,vf5\n\t"
        "vaddw.x vf6,vf5,vf0w\n\t"
        "vaddw.w vf9,vf5,vf0w\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vaddx.z vf7,vf5,vf4x\n\t"
        "vaddy.y vf7,vf5,vf4y\n\t"
        "vsubx.y vf8,vf5,vf4x\n\t"
        "vaddy.z vf8,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* Turns a matrix about the y axis (the upright one). In: `m0`, the result; `m1`, the matrix; `r`, the angle in
   radians.
   How: As sceVu0RotMatrixZ, with the rows for the y axis: (cos, 0, -sin, 0), (0, 1, 0, 0), (sin, 0, cos, 0), (0, 0, 0,
   1).
   Name: from Sony's library names (libvu0, whose code this is).
   Only sceVu0RotMatrix calls it, and nothing in the game calls that.
   Games: Both games.
   Versions: Japanese. */
void sceVu0RotMatrixY(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* put the angle in the form _sceVu0ecossin reads: a quarter turn minus its size, and its sign */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf8,vf5\n\t"
        "vmove.xyzw vf9,vf5\n\t"
        "vaddw.y vf7,vf5,vf0w\n\t"
        "vaddw.w vf9,vf5,vf0w\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vsubx.z vf6,vf5,vf4x\n\t"
        "vaddy.x vf6,vf5,vf4y\n\t"
        "vaddx.x vf8,vf5,vf4x\n\t"
        "vaddy.z vf8,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* Holds each of four numbers between a lowest and a highest value (for example, to keep colours in range). In: `v0`,
   the result; `v1`; `min`, `max`.
   How: Raise each part to at least min, then lower it to at most max.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0ClampVector(f32 *v0, f32 *v1, f32 min, f32 max) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "mfc1 $8,%2\n\t"
        "mfc1 $9,%3\n\t"
        "lqc2 vf6,0x0(%1)\n\t"
        "qmtc2 $8,vf4\n\t"
        "qmtc2 $9,vf5\n\t"
        "vmaxx.xyzw vf6,vf6,vf4x\n\t"
        "vminix.xyzw vf6,vf6,vf5x\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(min), "f"(max) : "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* Works out where a list of points appears on the screen: each is moved by the matrix and divided by its distance, so
   far things come out smaller. In: `v0`, the screen positions; `m0`, the matrix; `v1`, `n`, the points; `mode`, how
   depth is written.
   How: Load the matrix; for each point: move it by the matrix, divide x, y and z by its fourth number (its distance),
   and turn all four into whole numbers that count in sixteenths (times 16), the form the graphics chip wants. With
   `mode` not 0, z and w are made plain whole numbers instead. Then step on to the next point, n times.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0RotTransPersN(s32 (*v0)[4], f32 (*m0)[4], f32 (*v1)[4], s32 n, s32 mode) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "1:\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "vdiv Q,vf0w,vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf9,vf9,Q\n\t"
        "vftoi4.xyzw vf10,vf9\n\t"
        "beqz %4,2f\n\t"
        "vftoi0.zw vf10,vf9\n\t"
        "2:\n\t"
        "sqc2 vf10,0x0(%0)\n\t"
        "addi %3,%3,-1\n\t"
        "addi %2,%2,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,%3,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(n), "r"(mode));
    if (ie) {
        EIntr();
    }
}

/* Works out where one point appears on the screen: it is moved by the matrix and divided by its distance. In: `v0`,
   the screen position; `m0`, the matrix; `v1`, the point; `mode`, how depth is written (see How).
   How: As sceVu0RotTransPersN, for one point: mode 0 counts all four parts in sixteenths; any other mode makes z and
   w plain whole numbers.
   Name: from Sony's library names (libvu0, whose code this is).
   The game uses it while it draws shadows (Shadow_DrawStripVolume calls it).
   Games: Both games.
   Versions: Japanese. */
void sceVu0RotTransPers(s32 *v0, f32 (*m0)[4], f32 *v1, s32 mode) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "vdiv Q,vf0w,vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf9,vf9,Q\n\t"
        "vftoi4.xyzw vf10,vf9\n\t"
        "beqz %3,2f\n\t"
        "vftoi0.zw vf10,vf9\n\t"
        "2:\n\t"
        "sqc2 vf10,0x0(%0)\n\t"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(mode));
    if (ie) {
        EIntr();
    }
}

/* Finds a point part-way between two points, for the first three numbers (x, y, z); the fourth comes from `v1`. In:
   `v0`, the result; `v1`, `v2`; `t`, how much of `v1` to take, 0 to 1.
   How: As sceVu0InterVector for x, y and z; the answer's w is v1's.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0InterVectorXYZ(f32 *v0, f32 *v1, f32 *v2, f32 t) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2 $8,vf6\n\t"
        "vmove.w vf9,vf4\n\t"
        "vaddw.x vf7,vf0,vf0w\n\t"
        "vsub.x vf8,vf7,vf6\n\t"
        "vmulax.xyz ACC,vf4,vf6x\n\t"
        "vmaddx.xyz vf9,vf5,vf8x\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Multiplies the first three numbers (x, y, z) of a position or direction by one number. In: `v0`, the result; `v1`;
   `s`.
   How: Multiply x, y and z by s; w is kept.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVu0ScaleVectorXYZ(f32 *v0, f32 *v1, f32 s) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vmulx.xyz vf4,vf4,vf5x\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(s) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Says whether a screen position lies outside the area the graphics chip can draw in. In: `v0`, the position. Out:
   non-zero when outside.
   How: The drawing area is 4,096 by 4,096 (the code holds the number 4,096.0 twice in one 8-byte value). Clear VU0's
   result marks; take 0 from x, y and w, and x and y from 4,096. Any result at zero or below sets a mark, and the
   answer keeps just those marks. So the answer is not 0 when x or y lies outside 0 to 4,096, or w is not above 0.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
s32 sceVu0ClipScreen(f32 *v0) {
    /* Code note: the marks are read into one of the main processor's working slots ($3) and copied out after; only
       this spelling rebuilds the original. */
    register s32 clip __asm__("$3");
    s32 flags;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "li $3,0x4580000045800000\n\t"
        "lqc2 vf7,0x0(%1)\n\t"
        "qmtc2 $3,vf6\n\t"
        "ctc2 $0,$vi16\n\t"
        "vsub.xyw vf5,vf7,vf4\n\t"
        "vsub.xy vf5,vf6,vf7\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi16\n\t"
        "andi %0,%0,0xc0\n\t"
        : "=r"(clip) : "r"(v0));
    flags = clip;
    if (ie) {
        EIntr();
    }
    return flags;
}

/* Says whether any of a triangle's three corners lies outside the area the graphics chip can draw in. In: the three
   positions. Out: non-zero when one is outside.
   How: The same test as sceVu0ClipScreen, done on all three corners before the marks are read, so one corner outside
   is enough.
   Name: from Sony's library names (libvu0, whose code this is).
   No C or asm code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
s32 sceVu0ClipScreen3(f32 *v0, f32 *v1, f32 *v2) {
    /* Code note: the marks are read into one of the main processor's working slots ($3) and copied out after; only
       this spelling rebuilds the original. */
    register s32 clip __asm__("$3");
    s32 flags;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "li $3,0x4580000045800000\n\t"
        "lqc2 vf6,0x0(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "lqc2 vf9,0x0(%3)\n\t"
        "qmtc2 $3,vf7\n\t"
        "ctc2 $0,$vi16\n\t"
        "vsub.xyw vf5,vf6,vf4\n\t"
        "vsub.xy vf5,vf7,vf6\n\t"
        "vsub.xyw vf5,vf8,vf4\n\t"
        "vsub.xy vf5,vf7,vf8\n\t"
        "vsub.xyw vf5,vf9,vf4\n\t"
        "vsub.xy vf5,vf7,vf9\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi16\n\t"
        "andi %0,%0,0xc0\n\t"
        : "=r"(clip) : "r"(v0), "r"(v1), "r"(v2));
    flags = clip;
    if (ie) {
        EIntr();
    }
    return flags;
}

/* Resets the first vector unit (VU0) and the unit that feeds it (VIF0), and loads VIF0's start-up settings. The game
   calls it once at start-up.
   Name: from Sony's library names (libvu0, whose code this is).
   init_iop_and_graphics_hardware calls it.
   Games: Both games.
   Versions: Japanese. */
void sceVpu0Reset(void) {
    /* Step 1. Interruptions off. */
    s32 ie = DIntr();

    /* Step 2. Clear VIF0's mark word and fault settings, and reset it by writing 1 to its reset word (hardware
       words at fixed addresses). */
    *(volatile u32 *)0x10003830 = 0;
    *(volatile u32 *)0x10003820 = 0;
    *(volatile u32 *)0x10003810 = 1;
    /* Step 3. Reset VU0: turn on its reset switch in the switch word both vector units share. That word can only be
       read and written with the co-processor's own instructions, which C has no words for. */
    __asm__ __volatile__("cfc2 $8,$vi28\n\tori $8,$8,0x2\n\tctc2 $8,$vi28\n\tsync.p" : : : "$8");
    /* Step 4. Feed VIF0 its two rows of start-up settings (16 bytes each) through its input. */
    *(volatile u128 *)0x10004000 = D_00211F30[0];
    *(volatile u128 *)0x10004000 = D_00211F30[1];
    /* Step 5. Allow interruptions again. */
    if (ie) {
        EIntr();
    }
}
