// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_9.c */
/* C library (newlib): strcat. Its makers wrote it in assembly with the EE's 128-bit instructions; the body here is
   that assembly pasted into C, not C the compiler turned into it. The arguments are read from the registers they arrive
   in ($4 and $5).
   How the wide loops test 8 or 16 bytes at once: (x - 0x0101...) & ~x & 0x8080... is 0 only when no byte of x is 0.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_3.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Puts the text `src` behind the text in `dst` (the C library's strcat). It finds the end of `dst` 16 or 8 bytes at a
   time when `dst` is aligned, else byte by byte; then strcpy copies `src` there. Out: `dst`.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it.
   Games: Both games.
   Versions: Japanese. */
/* match: pasted assembly. The makers wrote this function in assembly with the EE's 128-bit instructions (pcpyld, psubb,
   pnor and others), and the compiler has no C form for those. */
// src: DOTR src/sdk/newlib_3.c strcat
char *strcat(char *dst, const char *src) {
    register char *ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        /* Keep dst in $16. Not 8-byte aligned: byte by byte. $3 is 0x01s, $4 is 0x80s. */
        "	addiu	$29,$29,-0x20\n"
        "	sq	$16,0x0($29)\n"
        "	daddu	$16,$4,$0\n"
        "	andi	$2,$16,0x7\n"
        "	bnez	$2,.Lstrcat_byte_loop\n"
        "	sq	$31,0x10($29)\n"
        "	andi	$2,$16,0xF\n"
        "	lui	$3,(0x1010101 >> 16)\n"
        "	ori	$3,$3,(0x1010101 & 0xFFFF)\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x101\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x101\n"
        "	lui	$4,(0x80808080 >> 16)\n"
        "	ori	$4,$4,(0x80808080 & 0xFFFF)\n"
        "	dsll	$4,$4,16\n"
        "	ori	$4,$4,0x8080\n"
        "	dsll	$4,$4,16\n"
        "	ori	$4,$4,0x8080\n"
        "	bnez	$2,.Lstrcat_8\n"
        "	ld	$6,0x0($16)\n"
        "	lq	$2,0x0($16)\n"
        "	pcpyld	$7,$3,$3\n"
        "	pcpyld	$8,$4,$4\n"
        "	psubb	$3,$2,$7\n"
        "	pnor	$2,$0,$2\n"
        "	pand	$3,$3,$2\n"
        "	pand	$3,$3,$8\n"
        "	pcpyud	$2,$3,$3\n"
        "	or	$3,$2,$3\n"
        "	bnez	$3,.Lstrcat_byte_loop\n"
        "	daddu	$4,$16,$0\n"
        "	addiu	$6,$4,0x10\n"
        /* 16 bytes a pass, to the block that holds the end of dst. */
        ".Lstrcat_16_loop:\n"
        "	lq	$2,0x0($6)\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$7\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$8\n"
        "	pcpyud	$3,$2,$2\n"
        "	or	$2,$2,$3\n"
        "	beql	$2,$0,.Lstrcat_16_loop\n"
        "	addiu	$6,$6,0x10\n"
        "	b	.Lstrcat_byte_loop\n"
        "	daddu	$4,$6,$0\n"
        /* The same, 8 bytes at a time. */
        ".Lstrcat_8:\n"
        "	daddu	$7,$3,$0\n"
        "	daddu	$8,$4,$0\n"
        "	dsubu	$3,$6,$3\n"
        "	nor	$2,$0,$6\n"
        "	and	$3,$3,$2\n"
        "	and	$3,$3,$4\n"
        "	bnez	$3,.Lstrcat_byte_loop\n"
        "	daddu	$4,$16,$0\n"
        "	addiu	$6,$16,0x8\n"
        ".Lstrcat_8_loop:\n"
        "	ld	$2,0x0($6)\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$7\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	beql	$2,$0,.Lstrcat_8_loop\n"
        "	addiu	$6,$6,0x8\n"
        "	daddu	$4,$6,$0\n"
        /* Byte by byte to the end itself; then strcpy(end, src). */
        ".Lstrcat_byte_loop:\n"
        "	lb	$2,0x0($4)\n"
        "	nop\n"
        "	nop\n"
        "	nop\n"
        "	nop\n"
        "	bnel	$2,$0,.Lstrcat_byte_loop\n"
        "	addiu	$4,$4,0x1\n"
        "	jal	strcpy\n"
        "	nop\n"
        "	daddu	$2,$16,$0\n"
        "	lq	$31,0x10($29)\n"
        "	.set	reorder\n"
        "	lq	$16,0x0($29)\n"
        "	addiu	$29,$29,0x20\n"
        : "=r"(ret));
    return ret;
}
