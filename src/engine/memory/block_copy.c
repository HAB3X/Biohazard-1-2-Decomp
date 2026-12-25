/* BOTH GAMES | engine > memory > block_copy.c */
/* The Capcom library's fast memory copies and fills, in steps of 4, 16, 32 and 64 bytes (flPS2_Mem_move...,
   flPS2_Clear_Mem..., flPS2_Fill_Mem...), and flMemset and flMemcpy. Each fast one takes a count of steps, not of
   bytes, and the count must be at least 1 (0 would run on through memory). They are written by hand in the PS2's own
   instructions (asm): a word is 4 bytes, a doubleword 8, a quadword 16. Many have no caller in the C yet.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
void flPS2_Mem_move64(u128 *src, u128 *dst, s32 n); /* copies n matrices (assembly) */

void flPS2_Mem_move(u32 *src, u32 *dst, u32 count);
/* Copies count words (4 bytes each) from src to dst; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move(u32 *src, u32 *dst, u32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $a2, $a2, -0x1
    sw $v0, 0x0($a1)
    bnez $a2, L_loop
    addiu $a1, $a1, 0x4
    jr $ra
    nop
}

void flPS2_Mem_move16(u32 *src, u32 *dst, s32 count);
/* Copies count 16-byte blocks from src to dst, four words at a time; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move16(u32 *src, u32 *dst, s32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a0)
    lw $t0, 0x8($a0)
    lw $t1, 0xC($a0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $t0, 0x8($a1)
    sw $t1, 0xC($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x10
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

/* A 16-byte block moved as two doublewords. */
typedef struct {
    u64 lo;
    u64 hi;
} Block16;

void flPS2_Mem_move16_8A(Block16 *src, Block16 *dst, s32 count);
/* Copies count 16-byte blocks, each as two doublewords (src and dst on 8-byte bounds); count must be at least 1. No
   caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move16_8A(Block16 *src, Block16 *dst, s32 count) {
    .set noreorder
L_loop:
    ld $v0, 0x0($a0)
    ld $v1, 0x8($a0)
    sd $v0, 0x0($a1)
    sd $v1, 0x8($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x10
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

/* Copies count 16-byte blocks, each as one quadword (src and dst on 16-byte bounds); count must be at least 1. The
   frame, the mesh packets and the lobby's sprites use it.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n) {
    .set noreorder
L_loop:
    addiu $a2, $a2, -0x1
    lq $v0, 0x0($a0)
    addiu $a0, $a0, 0x10
    sq $v0, 0x0($a1)
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

void flPS2_Mem_move32(u32 *src, u32 *dst, s32 count);
/* Copies count 32-byte blocks from src to dst, eight words at a time; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move32(u32 *src, u32 *dst, s32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a0)
    lw $t0, 0x8($a0)
    lw $t1, 0xC($a0)
    lw $t2, 0x10($a0)
    lw $t3, 0x14($a0)
    lw $t4, 0x18($a0)
    lw $t5, 0x1C($a0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $t0, 0x8($a1)
    sw $t1, 0xC($a1)
    sw $t2, 0x10($a1)
    sw $t3, 0x14($a1)
    sw $t4, 0x18($a1)
    sw $t5, 0x1C($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

/* Copies count 32-byte blocks, each as four doublewords; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move32_8A(u64 *src, u64 *dst, s32 count) {
    .set noreorder
L_loop:
    ld $v0, 0x0($a0)
    ld $v1, 0x8($a0)
    ld $t0, 0x10($a0)
    ld $t1, 0x18($a0)
    sd $v0, 0x0($a1)
    sd $v1, 0x8($a1)
    sd $t0, 0x10($a1)
    sd $t1, 0x18($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

void flPS2_Mem_move32_16A(u128 *src, u128 *dst, s32 count);
/* Copies count 32-byte blocks, each as two quadwords; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move32_16A(u128 *src, u128 *dst, s32 count) {
    .set noreorder
L_loop:
    lq $v0, 0x0($a0)
    lq $v1, 0x10($a0)
    sq $v0, 0x0($a1)
    sq $v1, 0x10($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

/* Copies count 64-byte blocks (a 4 by 4 matrix each), each as four quadwords; count must be at least 1. The skeleton
   and movie code use it.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop reads one block from src, writes it to dst, moves both on one block and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Mem_move64(u128 *src, u128 *dst, s32 count) {
    .set noreorder
L_loop:
    lq $v0, 0x0($a0)
    lq $v1, 0x10($a0)
    lq $t0, 0x20($a0)
    lq $t1, 0x30($a0)
    sq $v0, 0x0($a1)
    sq $v1, 0x10($a1)
    sq $t0, 0x20($a1)
    sq $t1, 0x30($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x40
    bnez $a2, L_loop
    addiu $a1, $a1, 0x40
    jr $ra
    nop
}

/* Zeroes count words (4 bytes each) from dst on; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop writes zero into one step's worth of memory at dst, moves on one step and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Clear_Mem(u32 *dst, u32 count) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sw $zero, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x4
    jr $ra
    nop
}

/* Zeroes count quadwords (16 bytes each) from dst on; count must be at least 1. The display code uses it.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop writes zero into one step's worth of memory at dst, moves on one step and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Clear_Mem16_16A(u128 *dst, s32 count) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sq $zero, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x10
    jr $ra
    nop
}

void flPS2_Fill_Mem(u32 *dst, s32 count, u32 value);
/* Stores the 32-bit value into count words in a row; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop writes value into one step's worth of memory at dst, moves on one step and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Fill_Mem(u32 *dst, s32 count, u32 value) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sw $a2, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x4
    jr $ra
    nop
}

/* Stores the 16-byte value into count quadwords in a row; count must be at least 1. No caller in the C yet.
   Name: from Monster Hunter 1's symbols.

   Each pass of its loop writes value into one step's worth of memory at dst, moves on one step and
   counts one down; it stops when the count reaches 0.
   match: Capcom wrote it by hand in the PlayStation 2's machine steps (asm), and it is kept that way.
   Games: Both games.
   Versions: Japanese. */
asm void flPS2_Fill_Mem16_16A(u128 *dst, s32 count, u128 value) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sq $a2, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x10
    jr $ra
    nop
}

/* flMemset: fl stands for Capcom's low-level library.
   Fills size bytes at p with value, one byte at a time. The engine uses it to clear its records (system_work_init,
   flPS2VramInit and others).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void flMemset(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* flMemcpy: fl stands for Capcom's low-level library.
   Copies n bytes from src to dst, one byte at a time. The engine and the game use it for small copies.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017FEB0
// src: MH1-SYM 0x0016F680
void flMemcpy(void *dst, void *src, s32 n) {
    s32 i;
    /* Code note: the two places (where to read, where to write) are kept as a pair, as the same library's records
       in Street Fighter III 3rd Strike have them; kept as two separate places, the rebuilt code differs. */
    s8 *cursor[2];

    cursor[0] = dst;
    cursor[1] = src;
    for (i = 0; i < n; i++) {
        *cursor[0]++ = *cursor[1]++;
    }
}
