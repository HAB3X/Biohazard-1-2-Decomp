// cc: ee-gcc2.96 -O2 -G0
/* From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define func_0019BDD8 strcpy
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

// src: DOTR src/sdk/newlib_3.c strcat
char *strcat(char *dst, const char *src) {
    register char *ret __asm__("$2");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	addiu	$29,$29,-0x20\n"
        "	sq	$16,0x0($29)\n"
        "	daddu	$16,$4,$0\n"
        "	andi	$2,$16,0x7\n"
        "	bnez	$2,.L_func_0019B9D0_0019BAC4\n"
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
        "	bnez	$2,.L_func_0019B9D0_0019BA80\n"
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
        "	bnez	$3,.L_func_0019B9D0_0019BAC4\n"
        "	daddu	$4,$16,$0\n"
        "	addiu	$6,$4,0x10\n"
        ".L_func_0019B9D0_0019BA54:\n"
        "	lq	$2,0x0($6)\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$7\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$8\n"
        "	pcpyud	$3,$2,$2\n"
        "	or	$2,$2,$3\n"
        "	beql	$2,$0,.L_func_0019B9D0_0019BA54\n"
        "	addiu	$6,$6,0x10\n"
        "	b	.L_func_0019B9D0_0019BAC4\n"
        "	daddu	$4,$6,$0\n"
        ".L_func_0019B9D0_0019BA80:\n"
        "	daddu	$7,$3,$0\n"
        "	daddu	$8,$4,$0\n"
        "	dsubu	$3,$6,$3\n"
        "	nor	$2,$0,$6\n"
        "	and	$3,$3,$2\n"
        "	and	$3,$3,$4\n"
        "	bnez	$3,.L_func_0019B9D0_0019BAC4\n"
        "	daddu	$4,$16,$0\n"
        "	addiu	$6,$16,0x8\n"
        ".L_func_0019B9D0_0019BAA4:\n"
        "	ld	$2,0x0($6)\n"
        "	nor	$3,$0,$2\n"
        "	dsubu	$2,$2,$7\n"
        "	and	$2,$2,$3\n"
        "	and	$2,$2,$8\n"
        "	beql	$2,$0,.L_func_0019B9D0_0019BAA4\n"
        "	addiu	$6,$6,0x8\n"
        "	daddu	$4,$6,$0\n"
        ".L_func_0019B9D0_0019BAC4:\n"
        "	lb	$2,0x0($4)\n"
        "	nop\n"
        "	nop\n"
        "	nop\n"
        "	nop\n"
        "	bnel	$2,$0,.L_func_0019B9D0_0019BAC4\n"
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

char *strchr(char *s, s32 c);

s32 strcmp(const char *a, const char *b);

char *strcpy(char *dst, const char *src);

s32 strlen(const char *s);

#define tolower_0019C028(c) __extension__({ int __x = (c); ((D_002BD0C0 + 1)[(unsigned)(__x)] & 01) ? (__x - 'A' + 'a') : __x; })

s32 strncasecmp(const char *s1, const char *s2, u32 n);

#undef tolower_0019C028

s32 strncmp(const char *a, const char *b, u32 n);

void *strncpy(void *dst, const void *src, u32 n);

char *strrchr(const char *s, s32 i);
