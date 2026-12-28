// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_2.c */
/* C library (newlib): memchr (Libc_Memchr) and memmove. Both bodies are the game's own assembly pasted into C, not C
   the compiler turned into it: memchr was written in assembly with the EE's 128-bit instructions, and memmove was built
   by a compiler we do not have (its match note). The arguments are read from the registers they arrive in ($4 to $6).
   How the wide loops test 8 or 16 bytes at once: (x - 0x0101...) & ~x & 0x8080... is 0 only when no byte of x is 0.
   memcpy, before it in the game, is in memcpy.c.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef int s32;
typedef unsigned int u32;

void *memchr(const void *s, s32 c, u32 n) __asm__("Libc_Memchr");

/* Finds the first byte `c` among the `n` bytes at `s` (the C library's memchr). Out: where it is; 0 when there is none.
   Name: the C library's memchr; Outbreak's symbol lists call it Libc_Memchr, and the declaration near the top of this
   file gives it that name.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (pcpyld, psubb,
   pnor and others), and the compiler has no C form for those. */
// src: DOTR src/sdk/newlib_2.c memchr
void *memchr(const void *s, s32 c, u32 n) {
    register void *found __asm__("$4");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* Fewer than 16 bytes, or not 16-byte aligned: byte by byte. */
        "	sltiu	$2,$6,0x10\n"
        "	bnez	$2,.Lmemchr_bytes\n"
        "	andi	$5,$5,0xFF\n"
        "	andi	$2,$4,0xF\n"
        "	bnez	$2,.Lmemchr_bytes\n"
        /* Fill $9 with 16 copies of the byte, $4 with 0x01s and $8 with 0x80s. */
        "	daddu	$7,$4,$0\n"
        "	dsll	$3,$5,8\n"
        "	lui	$2,(0x1010101 >> 16)\n"
        "	ori	$2,$2,(0x1010101 & 0xFFFF)\n"
        "	dsll	$2,$2,16\n"
        "	ori	$2,$2,0x101\n"
        "	dsll	$2,$2,16\n"
        "	ori	$2,$2,0x101\n"
        "	daddu	$10,$3,$5\n"
        "	lui	$3,(0x80808080 >> 16)\n"
        "	ori	$3,$3,(0x80808080 & 0xFFFF)\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x8080\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x8080\n"
        "	pcpyh	$8,$10\n"
        "	pcpyld	$9,$8,$8\n"
        "	daddu	$4,$2,$0\n"
        "	pcpyld	$8,$3,$3\n"
        /* 16 bytes a pass: stop at a block that holds the byte, or with fewer than 16 left. */
        ".Lmemchr_wide_loop:\n"
        "	lq	$2,0x0($7)\n"
        "	pxor	$2,$2,$9\n"
        "	pcpyld	$10,$4,$4\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$10\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$8\n"
        "	pcpyud	$3,$2,$9\n"
        "	or	$2,$2,$3\n"
        "	bnel	$2,$0,.Lmemchr_bytes\n"
        "	daddu	$4,$7,$0\n"
        "	addiu	$6,$6,-0x10\n"
        "	sltiu	$2,$6,0x10\n"
        "	beqz	$2,.Lmemchr_wide_loop\n"
        "	addiu	$7,$7,0x10\n"
        "	daddu	$4,$7,$0\n"
        /* Byte by byte, until the byte is found or none are left. */
        ".Lmemchr_bytes:\n"
        "	lui	$2,(0xFFFFFFFF >> 16)\n"
        "	addiu	$6,$6,-0x1\n"
        "	ori	$2,$2,(0xFFFFFFFF & 0xFFFF)\n"
        "	beq	$6,$2,.Lmemchr_none\n"
        "	nop\n"
        "	lui	$3,(0xFFFFFFFF >> 16)\n"
        "	ori	$3,$3,(0xFFFFFFFF & 0xFFFF)\n"
        ".Lmemchr_byte_loop:\n"
        "	lbu	$2,0x0($4)\n"
        "	beq	$2,$5,.Lmemchr_found\n"
        "	addiu	$6,$6,-0x1\n"
        "	bne	$6,$3,.Lmemchr_byte_loop\n"
        "	addiu	$4,$4,0x1\n"
        /* Not there: give 0. */
        ".Lmemchr_none:\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".Lmemchr_found:\n"
        "	.set	reorder\n"
        : "=r"(found));
    return found;
}

/* Copies bytes from one place to another, safely even when the two areas overlap (the C library's memmove). In: `dst`,
   `src`, `n`. Out: `dst`.
   It copies from the last byte backwards when `dst` starts inside the source area, so no byte is overwritten before it
   is copied. Otherwise it copies forwards: 32 bytes at a time when both are 16-byte aligned, then 8, then single bytes.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it. The online code calls it: the web
   address code (addresses.c), the message queues (packet_queue_send_receive.c) and the memory block resizer
   (resizing_a_memory_block.c).
   Games: Both games.
   Versions: Japanese. */
// src: DOTR src/sdk/newlib_2.c memmove
void *memmove(void *dst, const void *src, u32 n) {
    /* match: pasted assembly. Newlib's own C for this (the same three forward loops and the backward one) comes out as
       72 instructions for the game's 65 with ee-gcc 2.96, and as 72 to 76 with 2.9: other registers, and other fillers
       in the short loops. Sony built its C library with another compiler (docs/KNOWN_GAPS.md). */
    register void *result __asm__("$8");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* Backwards only when src < dst < src + n. */
        "	daddu	$8,$4,$0\n"
        "	sltu	$2,$5,$8\n"
        "	beqz	$2,.Lmemmove_forward\n"
        "	daddu	$3,$8,$0\n"
        "	addu	$7,$5,$6\n"
        "	sltu	$2,$8,$7\n"
        "	beqz	$2,.Lmemmove_forward\n"
        "	addiu	$2,$0,-0x1\n"
        "	addu	$3,$8,$6\n"
        "	addiu	$6,$6,-0x1\n"
        "	beq	$6,$2,.Lmemmove_done\n"
        "	daddu	$5,$7,$0\n"
        "	daddu	$4,$2,$0\n"
        /* Backwards, one byte a pass. */
        ".Lmemmove_back_loop:\n"
        "	addiu	$5,$5,-0x1\n"
        "	addiu	$3,$3,-0x1\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	sb	$2,0x0($3)\n"
        "	bne	$6,$4,.Lmemmove_back_loop\n"
        "	nop\n"
        "	jr	$31\n"
        "	daddu	$2,$8,$0\n"
        /* Forwards. Fewer than 32 bytes, or either address not 16-byte aligned: byte by byte. */
        ".Lmemmove_forward:\n"
        "	sltiu	$2,$6,0x20\n"
        "	bnel	$2,$0,.Lmemmove_bytes\n"
        "	addiu	$6,$6,-0x1\n"
        "	or	$2,$5,$3\n"
        "	andi	$2,$2,0xF\n"
        "	bnel	$2,$0,.Lmemmove_bytes\n"
        "	addiu	$6,$6,-0x1\n"
        "	daddu	$7,$3,$0\n"
        /* 32 bytes a pass. */
        ".Lmemmove_32_loop:\n"
        "	lq	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x20\n"
        "	addiu	$5,$5,0x10\n"
        "	sltiu	$4,$6,0x20\n"
        "	sq	$3,0x0($7)\n"
        "	addiu	$7,$7,0x10\n"
        "	lq	$2,0x0($5)\n"
        "	addiu	$5,$5,0x10\n"
        "	sq	$2,0x0($7)\n"
        "	beqz	$4,.Lmemmove_32_loop\n"
        "	addiu	$7,$7,0x10\n"
        "	sltiu	$2,$6,0x8\n"
        "	bnez	$2,.Lmemmove_rest\n"
        "	daddu	$3,$7,$0\n"
        /* 8 bytes a pass. */
        ".Lmemmove_8_loop:\n"
        "	ld	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x8\n"
        "	addiu	$5,$5,0x8\n"
        "	sltiu	$2,$6,0x8\n"
        "	sd	$3,0x0($7)\n"
        "	beqz	$2,.Lmemmove_8_loop\n"
        "	addiu	$7,$7,0x8\n"
        "	daddu	$3,$7,$0\n"
        ".Lmemmove_rest:\n"
        "	addiu	$6,$6,-0x1\n"
        ".Lmemmove_bytes:\n"
        "	addiu	$2,$0,-0x1\n"
        "	beq	$6,$2,.Lmemmove_done\n"
        "	daddu	$4,$2,$0\n"
        /* What is left, one byte a pass. */
        ".Lmemmove_byte_loop:\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	sb	$2,0x0($3)\n"
        "	addiu	$3,$3,0x1\n"
        "	bne	$6,$4,.Lmemmove_byte_loop\n"
        "	nop\n"
        ".Lmemmove_done:\n"
        "	.set	reorder\n"
        : "=r"(result));
    return result;
}
