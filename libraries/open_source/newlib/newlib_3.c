// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_3.c */
/* C library (newlib): strchr, strcmp and strncpy. Their makers wrote them in assembly with the EE's 128-bit
   instructions; the bodies here are that assembly pasted into C, not C the compiler turned into it. The arguments
   are read from the registers they arrive in ($4 to $6).
   How the wide loops test 8 or 16 bytes at once: (x - 0x0101...) & ~x & 0x8080... is 0 only when no byte of x is 0.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_3.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef int s32;
typedef unsigned int u32;

/* Finds the first character `c` in the text `s` (the C library's strchr), 16 or 8 bytes at a time when `s` is aligned
   for it. Out: where it is; 0 when there is none.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (pcpyld, psubb,
   pnor and others), and the compiler has no C form for those. */
// src: DOTR src/sdk/newlib_3.c strchr
char *strchr(char *s, s32 c) {
    register char *ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* Not 8-byte aligned: byte by byte. $6 is 0x01s, $8 is 0x80s, $7 is 8 copies of the character. */
        "	andi	$2,$4,0x7\n"
        "	bnez	$2,.Lstrchr_bytes\n"
        "	andi	$5,$5,0xFF\n"
        "	dsll	$3,$5,8\n"
        "	lui	$6,(0x1010101 >> 16)\n"
        "	ori	$6,$6,(0x1010101 & 0xFFFF)\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x101\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x101\n"
        "	daddu	$10,$3,$5\n"
        "	andi	$3,$4,0xF\n"
        "	dsll	$2,$10,16\n"
        "	lui	$8,(0x80808080 >> 16)\n"
        "	ori	$8,$8,(0x80808080 & 0xFFFF)\n"
        "	dsll	$8,$8,16\n"
        "	ori	$8,$8,0x8080\n"
        "	dsll	$8,$8,16\n"
        "	ori	$8,$8,0x8080\n"
        "	daddu	$2,$2,$10\n"
        "	dsll32	$10,$2,0\n"
        "	bnez	$3,.Lstrchr_8\n"
        "	daddu	$7,$2,$10\n"
        /* 16 bytes a pass: stop at a block that holds the text's end or the character. */
        ".Lstrchr_16_loop:\n"
        "	lq	$9,0x0($4)\n"
        "	pcpyld	$10,$6,$6\n"
        "	pnor	$3,$0,$9\n"
        "	psubb	$2,$9,$10\n"
        "	pcpyld	$6,$8,$8\n"
        "	pand	$2,$2,$3\n"
        "	pcpyld	$8,$7,$7\n"
        "	pand	$2,$2,$6\n"
        "	pcpyud	$3,$2,$7\n"
        "	or	$3,$2,$3\n"
        "	bnel	$3,$0,.Lstrchr_test_end\n"
        "	lbu	$2,0x0($4)\n"
        "	pxor	$2,$9,$8\n"
        "	psubb	$3,$2,$10\n"
        "	pnor	$2,$0,$2\n"
        "	lui	$8,(0x80808080 >> 16)\n"
        "	ori	$8,$8,(0x80808080 & 0xFFFF)\n"
        "	dsll	$8,$8,16\n"
        "	ori	$8,$8,0x8080\n"
        "	dsll	$8,$8,16\n"
        "	ori	$8,$8,0x8080\n"
        "	pand	$3,$3,$2\n"
        "	pand	$3,$3,$6\n"
        "	lui	$6,(0x1010101 >> 16)\n"
        "	ori	$6,$6,(0x1010101 & 0xFFFF)\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x101\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x101\n"
        "	pcpyud	$2,$3,$5\n"
        "	or	$3,$2,$3\n"
        "	beql	$3,$0,.Lstrchr_16_loop\n"
        "	addiu	$4,$4,0x10\n"
        "	b	.Lstrchr_test_end\n"
        "	lbu	$2,0x0($4)\n"
        /* The same test, 8 bytes at a time. */
        ".Lstrchr_8:\n"
        "	ld	$9,0x0($4)\n"
        "	nor	$3,$0,$9\n"
        "	dsubu	$2,$9,$6\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	bnel	$2,$0,.Lstrchr_test_end\n"
        "	lbu	$2,0x0($4)\n"
        "	xor	$2,$9,$7\n"
        "	dsubu	$3,$2,$6\n"
        "	nor	$2,$0,$2\n"
        "	and	$3,$3,$2\n"
        "	and	$3,$3,$8\n"
        "	bnel	$3,$0,.Lstrchr_test_end\n"
        "	lbu	$2,0x0($4)\n"
        "	daddu	$9,$6,$0\n"
        "	addiu	$4,$4,0x8\n"
        ".Lstrchr_8_loop:\n"
        "	ld	$6,0x0($4)\n"
        "	dsubu	$2,$6,$9\n"
        "	nor	$3,$0,$6\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	bnez	$2,.Lstrchr_bytes\n"
        "	xor	$2,$6,$7\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$9\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	beql	$2,$0,.Lstrchr_8_loop\n"
        "	addiu	$4,$4,0x8\n"
        "	b	.Lstrchr_test_end\n"
        "	lbu	$2,0x0($4)\n"
        /* Byte by byte, to the character or the end of the text. */
        ".Lstrchr_byte_loop:\n"
        "	beql	$2,$5,.Lstrchr_answer\n"
        "	lbu	$3,0x0($4)\n"
        "	addiu	$4,$4,0x1\n"
        ".Lstrchr_bytes:\n"
        "	lbu	$2,0x0($4)\n"
        ".Lstrchr_test_end:\n"
        "	bnez	$2,.Lstrchr_byte_loop\n"
        "	nop\n"
        "	lbu	$3,0x0($4)\n"
        /* Give the place if the character is there, else 0. */
        ".Lstrchr_answer:\n"
        "	daddu	$2,$0,$0\n"
        "	.set	reorder\n"
        "	xor	$3,$3,$5\n"
        "	movz	$2,$4,$3\n"
        : "=r"(ret));
    return ret;
}

/* Compares two texts (the C library's strcmp). Out: negative, 0 or positive as `a` comes before, equals or comes
   after `b`. It compares 16 or 8 bytes at a time while both texts are aligned for it.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (pcpyld, psubb,
   pnor and others), and the compiler has no C form for those. */
// src: DOTR src/sdk/newlib_3.c strcmp
s32 strcmp(const char *a, const char *b) {
    register s32 ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* Either text not 8-byte aligned: byte by byte. $7 is 0x01s, $6 is 0x80s. */
        "	or	$8,$4,$5\n"
        "	andi	$2,$8,0x7\n"
        "	bnel	$2,$0,.Lstrcmp_bytes\n"
        "	lb	$2,0x0($4)\n"
        "	andi	$9,$8,0xF\n"
        "	lui	$7,(0x1010101 >> 16)\n"
        "	ori	$7,$7,(0x1010101 & 0xFFFF)\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
        "	lui	$6,(0x80808080 >> 16)\n"
        "	ori	$6,$6,(0x80808080 & 0xFFFF)\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x8080\n"
        "	dsll	$6,$6,16\n"
        "	ori	$6,$6,0x8080\n"
        "	bnez	$9,.Lstrcmp_8\n"
        "	ld	$2,0x0($5)\n"
        "	lq	$3,0x0($4)\n"
        "	pcpyld	$8,$7,$7\n"
        "	lq	$2,0x0($5)\n"
        "	pcpyld	$10,$6,$6\n"
        "	psubw	$7,$2,$3\n"
        "	pcpyud	$6,$7,$4\n"
        "	or	$3,$6,$7\n"
        "	bnel	$3,$0,.Lstrcmp_bytes\n"
        "	lb	$2,0x0($4)\n"
        "	lq	$2,0x0($4)\n"
        "	pnor	$3,$0,$2\n"
        /* 16 bytes a pass, while the blocks are equal. An equal block that holds the end: give 0. */
        ".Lstrcmp_16_loop:\n"
        "	psubb	$2,$2,$8\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$10\n"
        "	pcpyud	$3,$2,$4\n"
        "	or	$6,$3,$2\n"
        "	beqz	$6,.Lstrcmp_16_next\n"
        "	addiu	$4,$4,0x10\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".Lstrcmp_16_next:\n"
        "	addiu	$5,$5,0x10\n"
        "	lq	$2,0x0($4)\n"
        "	lq	$3,0x0($5)\n"
        "	psubw	$7,$2,$3\n"
        "	pcpyud	$6,$7,$4\n"
        "	or	$9,$6,$7\n"
        "	beql	$9,$0,.Lstrcmp_16_loop\n"
        "	pnor	$3,$0,$2\n"
        "	b	.Lstrcmp_bytes\n"
        "	lb	$2,0x0($4)\n"
        /* The same, 8 bytes at a time. */
        ".Lstrcmp_8:\n"
        "	ld	$3,0x0($4)\n"
        "	bnel	$3,$2,.Lstrcmp_bytes\n"
        "	lb	$2,0x0($4)\n"
        "	ld	$2,0x0($4)\n"
        "	nor	$8,$0,$2\n"
        ".Lstrcmp_8_loop:\n"
        "	dsubu	$2,$2,$7\n"
        "	and	$2,$2,$8\n"
        "	and	$2,$2,$6\n"
        "	beqz	$2,.Lstrcmp_8_next\n"
        "	addiu	$4,$4,0x8\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".Lstrcmp_8_next:\n"
        "	addiu	$5,$5,0x8\n"
        "	ld	$2,0x0($4)\n"
        "	ld	$3,0x0($5)\n"
        "	beql	$3,$2,.Lstrcmp_8_loop\n"
        "	nor	$8,$0,$2\n"
        "	b	.Lstrcmp_bytes\n"
        "	lb	$2,0x0($4)\n"
        /* Byte by byte, to the first difference or the end of the text. */
        ".Lstrcmp_byte_loop:\n"
        "	sll	$2,$3,24\n"
        "	lb	$3,0x0($5)\n"
        "	sra	$2,$2,24\n"
        "	bnel	$2,$3,.Lstrcmp_answer\n"
        "	lbu	$3,0x0($4)\n"
        "	addiu	$4,$4,0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	lb	$2,0x0($4)\n"
        ".Lstrcmp_bytes:\n"
        "	bnez	$2,.Lstrcmp_byte_loop\n"
        "	lbu	$3,0x0($4)\n"
        "	.set	reorder\n"
        /* Give the difference of the two characters. */
        ".Lstrcmp_answer:\n"
        "	lbu	$2,0x0($5)\n"
        "	subu	$2,$3,$2\n"
        : "=r"(ret));
    return ret;
}

/* Copies at most `n` characters of `src` to `dst` and fills the rest of the `n` with zeros (the C library's
   strncpy). Out: `dst`.
   When both are 16-byte aligned, it first tests 16 bytes for the text's end with the wrong value (the flipped bytes,
   not the bytes themselves). Any plain letter among them then counts as the end, so such a text is copied byte by byte:
   slower, but the copy is right.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (pcpyld, psubb,
   pnor and others), and the compiler has no C form for those. */
// src: DOTR src/sdk/newlib_3.c strncpy
void *strncpy(void *dst, const void *src, u32 n) {
    register void *result __asm__("$8");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* $9 is the step: 16 or 8 by how both are aligned. Not aligned, or n smaller than the step: byte by byte. */
        "	daddu	$8,$4,$0\n"
        "	or	$7,$5,$4\n"
        "	addiu	$10,$0,0x10\n"
        "	andi	$2,$7,0x7\n"
        "	addiu	$9,$0,0x8\n"
        "	bnez	$2,.Lstrncpy_byte_loop\n"
        "	andi	$2,$7,0xF\n"
        "	movz	$9,$10,$2\n"
        "	bnez	$2,.Lstrncpy_8\n"
        "	sltu	$2,$6,$9\n"
        "	bnez	$2,.Lstrncpy_byte_loop\n"
        "	nop\n"
        "	lui	$7,(0x1010101 >> 16)\n"
        "	ori	$7,$7,(0x1010101 & 0xFFFF)\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
        /* The first 16 bytes. The test that uses the flipped bytes is this one. */
        "	lq	$3,0x0($5)\n"
        "	pcpyld	$9,$7,$7\n"
        "	pnor	$3,$0,$3\n"
        "	lui	$7,(0x80808080 >> 16)\n"
        "	ori	$7,$7,(0x80808080 & 0xFFFF)\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x8080\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x8080\n"
        "	psubb	$2,$3,$9\n"
        "	pcpyld	$10,$7,$7\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$10\n"
        "	pcpyud	$3,$2,$4\n"
        "	or	$3,$2,$3\n"
        "	bnez	$3,.Lstrncpy_rest\n"
        "	daddu	$7,$8,$0\n"
        "	lq	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x10\n"
        "	addiu	$5,$5,0x10\n"
        "	sltiu	$2,$6,0x10\n"
        "	sq	$3,0x0($7)\n"
        "	bnez	$2,.Lstrncpy_rest\n"
        "	addiu	$7,$7,0x10\n"
        "	lq	$2,0x0($5)\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$9\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$10\n"
        "	pcpyud	$3,$2,$4\n"
        "	or	$2,$2,$3\n"
        "	beql	$2,$0,.Lstrncpy_8_loop\n"
        "	lq	$3,0x0($5)\n"
        "	b	.Lstrncpy_byte_loop\n"
        "	daddu	$4,$7,$0\n"
        /* Aligned to 8 only: test the first 8 bytes for the text's end. */
        ".Lstrncpy_8:\n"
        "	bnez	$2,.Lstrncpy_byte_loop\n"
        "	nop\n"
        "	ld	$3,0x0($5)\n"
        "	lui	$9,(0x1010101 >> 16)\n"
        "	ori	$9,$9,(0x1010101 & 0xFFFF)\n"
        "	dsll	$9,$9,16\n"
        "	ori	$9,$9,0x101\n"
        "	dsll	$9,$9,16\n"
        "	ori	$9,$9,0x101\n"
        "	lui	$10,(0x80808080 >> 16)\n"
        "	ori	$10,$10,(0x80808080 & 0xFFFF)\n"
        "	dsll	$10,$10,16\n"
        "	ori	$10,$10,0x8080\n"
        "	dsll	$10,$10,16\n"
        "	ori	$10,$10,0x8080\n"
        "	dsubu	$2,$3,$9\n"
        "	nor	$3,$0,$3\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$10\n"
        "	bnez	$2,.Lstrncpy_rest\n"
        "	daddu	$7,$8,$0\n"
        "	ld	$3,0x0($5)\n"
        "	nop\n"
        /* 8 bytes a pass, until the end of the text is in the next 8 or fewer than 8 are left. */
        ".Lstrncpy_8_loop:\n"
        "	addiu	$6,$6,-0x8\n"
        "	addiu	$5,$5,0x8\n"
        "	sltiu	$2,$6,0x8\n"
        "	sd	$3,0x0($7)\n"
        "	bnez	$2,.Lstrncpy_rest\n"
        "	addiu	$7,$7,0x8\n"
        "	ld	$2,0x0($5)\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$9\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$10\n"
        "	beql	$2,$0,.Lstrncpy_8_loop\n"
        "	ld	$3,0x0($5)\n"
        ".Lstrncpy_rest:\n"
        "	daddu	$4,$7,$0\n"
        /* Byte by byte, to the end of the text. */
        ".Lstrncpy_byte_loop:\n"
        "	beqz	$6,.Lstrncpy_done\n"
        "	daddu	$2,$6,$0\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	sb	$2,0x0($4)\n"
        "	sll	$2,$2,24\n"
        "	bnez	$2,.Lstrncpy_byte_loop\n"
        "	addiu	$4,$4,0x1\n"
        "	daddu	$2,$6,$0\n"
        "	beqz	$2,.Lstrncpy_done\n"
        "	addiu	$6,$6,-0x1\n"
        /* Fill what is left of the n with zeros. */
        ".Lstrncpy_zero_loop:\n"
        "	sb	$0,0x0($4)\n"
        "	daddu	$2,$6,$0\n"
        "	addiu	$4,$4,0x1\n"
        "	addiu	$6,$6,-0x1\n"
        "	nop\n"
        "	bnez	$2,.Lstrncpy_zero_loop\n"
        "	nop\n"
        ".Lstrncpy_done:\n"
        "	.set	reorder\n"
        : "=r"(result));
    return result;
}
