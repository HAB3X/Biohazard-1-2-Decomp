// cc: ee-gcc2.96 -O2 -G0
/* From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "dotr/common.h"
#include "dotr/sce/libc.h"

s32 func_0019AE78(double x);

#define sb_EXTRACT_WORDS(ix0, ix1, d) \
    do { nl_dshape ew_u; ew_u.value = (d); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0)
#define sb_GET_HIGH_WORD(i, d) \
    do { nl_dshape gh_u; gh_u.value = (d); (i) = gh_u.parts.msw; } while (0)
#define sb_SET_HIGH_WORD(d, v) \
    do { nl_dshape sh_u; sh_u.value = (d); sh_u.parts.msw = (v); (d) = sh_u.value; } while (0)

extern const double D_002BD3C8;
extern const double D_002BD3D0;

double func_0019AEB8(double x, s32 n);

void *func_0019B0A0(s32 *ptr, s32 incr);

void func_0019B0F8(s32 arg0, s32 arg1, s32 arg2);

void func_0019B128(s32 arg0);

s32 func_0019B148(s32 reent_ptr, s32 name, s32 arg2, s32 rewrite);

s32 func_0019B418(s32 reent_ptr, s32 name);

f32 func_0019B4B8(f32 fparg0, f32 fparg1);

f32 func_0019B4F8(f32 x, s32 n);

s32 func_0019B5C0(void *ptr, char *str, const char *fmt, ...);

s32 func_0019B648(char *str, const char *fmt, ...);

s32 eofread(void);

s32 sscanf(const char *str, const char *fmt, ...);

s32 __sread(void *cookie, char *buf, s32 n);

s32 __swrite(void *cookie, s32 buf, s32 n);

s64 __sseek(void *cookie, s64 offset, s32 whence);

void __sclose(void *cookie);

#define tolower_0019B8F8(c) ({ int __x = (c); ((D_002BD0C0 + 1)[(int)(__x)] & 01) ? (__x - 'A' + 'a') : __x; })

s32 strcasecmp(const char *s1, const char *s2);

#undef tolower_0019B8F8

char *strcat(char *dst, const char *src);

// src: DOTR src/sdk/newlib_3.c strchr
char *strchr(char *s, s32 c) {
    register char *ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	andi	$2,$4,0x7\n"
        "	bnez	$2,.L_func_0019BB00_0019BC70\n"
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
        "	bnez	$3,.L_func_0019BB00_0019BBE8\n"
        "	daddu	$7,$2,$10\n"
        ".L_func_0019BB00_0019BB5C:\n"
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
        "	bnel	$3,$0,.L_func_0019BB00_0019BC74\n"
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
        "	beql	$3,$0,.L_func_0019BB00_0019BB5C\n"
        "	addiu	$4,$4,0x10\n"
        "	b	.L_func_0019BB00_0019BC74\n"
        "	lbu	$2,0x0($4)\n"
        ".L_func_0019BB00_0019BBE8:\n"
        "	ld	$9,0x0($4)\n"
        "	nor	$3,$0,$9\n"
        "	dsubu	$2,$9,$6\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	bnel	$2,$0,.L_func_0019BB00_0019BC74\n"
        "	lbu	$2,0x0($4)\n"
        "	xor	$2,$9,$7\n"
        "	dsubu	$3,$2,$6\n"
        "	nor	$2,$0,$2\n"
        "	and	$3,$3,$2\n"
        "	and	$3,$3,$8\n"
        "	bnel	$3,$0,.L_func_0019BB00_0019BC74\n"
        "	lbu	$2,0x0($4)\n"
        "	daddu	$9,$6,$0\n"
        "	addiu	$4,$4,0x8\n"
        ".L_func_0019BB00_0019BC28:\n"
        "	ld	$6,0x0($4)\n"
        "	dsubu	$2,$6,$9\n"
        "	nor	$3,$0,$6\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	bnez	$2,.L_func_0019BB00_0019BC70\n"
        "	xor	$2,$6,$7\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$9\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	beql	$2,$0,.L_func_0019BB00_0019BC28\n"
        "	addiu	$4,$4,0x8\n"
        "	b	.L_func_0019BB00_0019BC74\n"
        "	lbu	$2,0x0($4)\n"
        ".L_func_0019BB00_0019BC64:\n"
        "	beql	$2,$5,.L_func_0019BB00_0019BC80\n"
        "	lbu	$3,0x0($4)\n"
        "	addiu	$4,$4,0x1\n"
        ".L_func_0019BB00_0019BC70:\n"
        "	lbu	$2,0x0($4)\n"
        ".L_func_0019BB00_0019BC74:\n"
        "	bnez	$2,.L_func_0019BB00_0019BC64\n"
        "	nop\n"
        "	lbu	$3,0x0($4)\n"
        ".L_func_0019BB00_0019BC80:\n"
        "	daddu	$2,$0,$0\n"
        "	.set	reorder\n"
        "	xor	$3,$3,$5\n"
        "	movz	$2,$4,$3\n"
        : "=r"(ret));
    return ret;
}

// src: DOTR src/sdk/newlib_3.c strcmp
s32 strcmp(const char *a, const char *b) {
    register s32 ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	or	$8,$4,$5\n"
        "	andi	$2,$8,0x7\n"
        "	bnel	$2,$0,.L_func_0019BC90_0019BDC0\n"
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
        "	bnez	$9,.L_func_0019BC90_0019BD54\n"
        "	ld	$2,0x0($5)\n"
        "	lq	$3,0x0($4)\n"
        "	pcpyld	$8,$7,$7\n"
        "	lq	$2,0x0($5)\n"
        "	pcpyld	$10,$6,$6\n"
        "	psubw	$7,$2,$3\n"
        "	pcpyud	$6,$7,$4\n"
        "	or	$3,$6,$7\n"
        "	bnel	$3,$0,.L_func_0019BC90_0019BDC0\n"
        "	lb	$2,0x0($4)\n"
        "	lq	$2,0x0($4)\n"
        "	pnor	$3,$0,$2\n"
        ".L_func_0019BC90_0019BD08:\n"
        "	psubb	$2,$2,$8\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$10\n"
        "	pcpyud	$3,$2,$4\n"
        "	or	$6,$3,$2\n"
        "	beqz	$6,.L_func_0019BC90_0019BD2C\n"
        "	addiu	$4,$4,0x10\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".L_func_0019BC90_0019BD2C:\n"
        "	addiu	$5,$5,0x10\n"
        "	lq	$2,0x0($4)\n"
        "	lq	$3,0x0($5)\n"
        "	psubw	$7,$2,$3\n"
        "	pcpyud	$6,$7,$4\n"
        "	or	$9,$6,$7\n"
        "	beql	$9,$0,.L_func_0019BC90_0019BD08\n"
        "	pnor	$3,$0,$2\n"
        "	b	.L_func_0019BC90_0019BDC0\n"
        "	lb	$2,0x0($4)\n"
        ".L_func_0019BC90_0019BD54:\n"
        "	ld	$3,0x0($4)\n"
        "	bnel	$3,$2,.L_func_0019BC90_0019BDC0\n"
        "	lb	$2,0x0($4)\n"
        "	ld	$2,0x0($4)\n"
        "	nor	$8,$0,$2\n"
        ".L_func_0019BC90_0019BD68:\n"
        "	dsubu	$2,$2,$7\n"
        "	and	$2,$2,$8\n"
        "	and	$2,$2,$6\n"
        "	beqz	$2,.L_func_0019BC90_0019BD84\n"
        "	addiu	$4,$4,0x8\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".L_func_0019BC90_0019BD84:\n"
        "	addiu	$5,$5,0x8\n"
        "	ld	$2,0x0($4)\n"
        "	ld	$3,0x0($5)\n"
        "	beql	$3,$2,.L_func_0019BC90_0019BD68\n"
        "	nor	$8,$0,$2\n"
        "	b	.L_func_0019BC90_0019BDC0\n"
        "	lb	$2,0x0($4)\n"
        ".L_func_0019BC90_0019BDA0:\n"
        "	sll	$2,$3,24\n"
        "	lb	$3,0x0($5)\n"
        "	sra	$2,$2,24\n"
        "	bnel	$2,$3,.L_func_0019BC90_0019BDC8\n"
        "	lbu	$3,0x0($4)\n"
        "	addiu	$4,$4,0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	lb	$2,0x0($4)\n"
        ".L_func_0019BC90_0019BDC0:\n"
        "	bnez	$2,.L_func_0019BC90_0019BDA0\n"
        "	lbu	$3,0x0($4)\n"
        "	.set	reorder\n"
        ".L_func_0019BC90_0019BDC8:\n"
        "	lbu	$2,0x0($5)\n"
        "	subu	$2,$3,$2\n"
        : "=r"(ret));
    return ret;
}

char *strcpy(char *dst, const char *src);

s32 strlen(const char *s);

#define tolower_0019C028(c) __extension__({ int __x = (c); ((D_002BD0C0 + 1)[(unsigned)(__x)] & 01) ? (__x - 'A' + 'a') : __x; })

s32 strncasecmp(const char *s1, const char *s2, u32 n);

#undef tolower_0019C028

s32 strncmp(const char *a, const char *b, u32 n);

// src: DOTR src/sdk/newlib_3.c strncpy
void *strncpy(void *dst, const void *src, u32 n) {
    register s32 r8 __asm__("$8");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	daddu	$8,$4,$0\n"
        "	or	$7,$5,$4\n"
        "	addiu	$10,$0,0x10\n"
        "	andi	$2,$7,0x7\n"
        "	addiu	$9,$0,0x8\n"
        "	bnez	$2,.L_func_0019C2B8_0019C420\n"
        "	andi	$2,$7,0xF\n"
        "	movz	$9,$10,$2\n"
        "	bnez	$2,.L_func_0019C2B8_0019C38C\n"
        "	sltu	$2,$6,$9\n"
        "	bnez	$2,.L_func_0019C2B8_0019C420\n"
        "	nop\n"
        "	lui	$7,(0x1010101 >> 16)\n"
        "	ori	$7,$7,(0x1010101 & 0xFFFF)\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
        "	dsll	$7,$7,16\n"
        "	ori	$7,$7,0x101\n"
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
        "	bnez	$3,.L_func_0019C2B8_0019C41C\n"
        "	daddu	$7,$8,$0\n"
        "	lq	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x10\n"
        "	addiu	$5,$5,0x10\n"
        "	sltiu	$2,$6,0x10\n"
        "	sq	$3,0x0($7)\n"
        "	bnez	$2,.L_func_0019C2B8_0019C41C\n"
        "	addiu	$7,$7,0x10\n"
        "	lq	$2,0x0($5)\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$9\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$10\n"
        "	pcpyud	$3,$2,$4\n"
        "	or	$2,$2,$3\n"
        "	beql	$2,$0,.L_func_0019C2B8_0019C3E8\n"
        "	lq	$3,0x0($5)\n"
        "	b	.L_func_0019C2B8_0019C420\n"
        "	daddu	$4,$7,$0\n"
        ".L_func_0019C2B8_0019C38C:\n"
        "	bnez	$2,.L_func_0019C2B8_0019C420\n"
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
        "	bnez	$2,.L_func_0019C2B8_0019C41C\n"
        "	daddu	$7,$8,$0\n"
        "	ld	$3,0x0($5)\n"
        "	nop\n"
        ".L_func_0019C2B8_0019C3E8:\n"
        "	addiu	$6,$6,-0x8\n"
        "	addiu	$5,$5,0x8\n"
        "	sltiu	$2,$6,0x8\n"
        "	sd	$3,0x0($7)\n"
        "	bnez	$2,.L_func_0019C2B8_0019C41C\n"
        "	addiu	$7,$7,0x8\n"
        "	ld	$2,0x0($5)\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$9\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$10\n"
        "	beql	$2,$0,.L_func_0019C2B8_0019C3E8\n"
        "	ld	$3,0x0($5)\n"
        ".L_func_0019C2B8_0019C41C:\n"
        "	daddu	$4,$7,$0\n"
        ".L_func_0019C2B8_0019C420:\n"
        "	beqz	$6,.L_func_0019C2B8_0019C46C\n"
        "	daddu	$2,$6,$0\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	sb	$2,0x0($4)\n"
        "	sll	$2,$2,24\n"
        "	bnez	$2,.L_func_0019C2B8_0019C420\n"
        "	addiu	$4,$4,0x1\n"
        "	daddu	$2,$6,$0\n"
        "	beqz	$2,.L_func_0019C2B8_0019C46C\n"
        "	addiu	$6,$6,-0x1\n"
        ".L_func_0019C2B8_0019C450:\n"
        "	sb	$0,0x0($4)\n"
        "	daddu	$2,$6,$0\n"
        "	addiu	$4,$4,0x1\n"
        "	addiu	$6,$6,-0x1\n"
        "	nop\n"
        "	bnez	$2,.L_func_0019C2B8_0019C450\n"
        "	nop\n"
        ".L_func_0019C2B8_0019C46C:\n"
        "	.set	reorder\n"
        : "=r"(r8));
    return (void *)r8;
}

char *strrchr(const char *s, s32 i);
