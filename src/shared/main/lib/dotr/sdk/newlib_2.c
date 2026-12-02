// cc: ee-gcc2.96 -O2 -G0
/* From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "dotr/common.h"
#include "dotr/sce/libc.h"

void _getenv_r(s32 reent, s32 name);

char *func_001976D8(char *arg0, s32 arg1);

s32 _setlocale_r(s32 p, s32 category, s32 locale);

s32 *_localeconv_r(void);

void setlocale(s32 category, s32 locale);

s32 *localeconv(void);

s32 _lseek_r(s32 *ptr, s32 fd, s32 pos, s32 whence);

typedef struct mb_reent { u8 pad0[0x3C]; s32 (*__cleanup)(s32); } mb_reent;
typedef struct mb_sbuf { u8 *_base; s32 _size; } mb_sbuf;
typedef struct mb_FILE {
    u8 *_p;
    s32 _r;
    s32 _w;
    s16 _flags;
    s16 _file;
    mb_sbuf _bf;
    s32 _lbfsize;
    void *_cookie;
    void *_read;
    void *_write;
    void *_seek;
    void *_close;
    mb_sbuf _ub;
    u8 *_up;
    s32 _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    mb_sbuf _lb;
    s32 _blksize;
    s32 _offset;
    mb_reent *_data;
} mb_FILE;
typedef struct mb_stat { s16 st_dev; u16 st_ino; u32 st_mode; u8 pad8[0x68]; } mb_stat;

void __smakebuf(void *fpIn);

void *func_00197990(s32 arg0, s32 arg1);

typedef struct ma_chunk {
    u32 prev_size;
    u32 size;
    struct ma_chunk *fd;
    struct ma_chunk *bk;
} ma_chunk;

#define ma_mem2chunk(mem) ((ma_chunk *)((char *)(mem) - 8))
#define ma_chunk2mem(p) ((void *)((char *)(p) + 8))
#define ma_chunksize(p) ((p)->size & ~(0x1 | 0x2))
#define ma_set_head(p, s) ((p)->size = (s))
#define ma_set_head_size(p, s) ((p)->size = (((p)->size & 0x1) | (s)))
#define ma_set_inuse_bit_at_offset(p, s) (((ma_chunk *)(((char *)(p)) + (s)))->size |= 0x1)
#define ma_chunk_at_offset(p, s) ((ma_chunk *)(((char *)(p)) + (s)))
#define ma_request2size(req) \
    (((unsigned long)((req) + (4 + 15)) < (unsigned long)(16 + 15)) ? 16 : (((req) + (4 + 15)) & ~(15)))
#define ma_long_sub_size_t(x, y) \
    (sizeof(long) > sizeof(u32) && x < y ? -(long)(y - x) : (long)(x - y))

void *_memalign_r(s32 reent_ptr, s32 alignmentIn, s32 bytesIn);

s32 func_00197BC0(s32 arg0);

s32 func_00197C18(s32 arg0);

#define malloc_unlock(r) ((void (*)(s32))func_00198A88)(r)
#define SIZE_SZ (sizeof(INTERNAL_SIZE_T))
#define PREV_INUSE 0x1
#define SIZE_BITS 0x3
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define bin_at(i) ((mchunkptr)((char *)&(D_0028FAA8[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define MAX_SMALLBIN_SIZE 512
#define BINBLOCKWIDTH 4
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz)                                                                              \
    ((((sz) >> 9) == 0)      ? ((sz) >> 3)                                                         \
     : (((sz) >> 9) <= 4)    ? 56 + ((sz) >> 6)                                                    \
     : (((sz) >> 9) <= 20)   ? 91 + ((sz) >> 9)                                                    \
     : (((sz) >> 9) <= 84)   ? 110 + ((sz) >> 12)                                                  \
     : (((sz) >> 9) <= 340)  ? 119 + ((sz) >> 15)                                                  \
     : (((sz) >> 9) <= 1364) ? 124 + ((sz) >> 18)                                                  \
                             : 126)
#define idx2binblock(ix) ((unsigned long)1 << ((ix) / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD)                                                                          \
    {                                                                                              \
        BK = P->bk;                                                                                \
        FD = P->fd;                                                                                \
        FD->bk = BK;                                                                               \
        BK->fd = FD;                                                                               \
    }
#define link_last_remainder(P)                                                                     \
    {                                                                                              \
        last_remainder->fd = last_remainder->bk = P;                                               \
        P->fd = P->bk = last_remainder;                                                            \
    }
#define frontlink(P, S, IDX, BK, FD)                                                               \
    {                                                                                              \
        if (S < MAX_SMALLBIN_SIZE) {                                                               \
            IDX = smallbin_index(S);                                                               \
            mark_binblock(IDX);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        } else {                                                                                   \
            IDX = bin_index(S);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            if (FD == BK) {                                                                        \
                mark_binblock(IDX);                                                                \
            } else {                                                                               \
                while (FD != BK && S < chunksize(FD))                                              \
                    FD = FD->fd;                                                                   \
                BK = FD->bk;                                                                       \
            }                                                                                      \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        }                                                                                          \
    }
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MINSIZE (sizeof(struct malloc_chunk))
#define chunk2mem(p) ((void *)((char *)(p) + 2 * SIZE_SZ))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define initial_top ((mchunkptr)(bin_at(0)))

void malloc_extend_top(s32 reent_ptr, u32 nb);

#undef malloc_unlock
#undef SIZE_SZ
#undef PREV_INUSE
#undef SIZE_BITS
#undef chunksize
#undef set_head
#undef set_foot
#undef chunk_at_offset
#undef bin_at
#undef top
#undef last_remainder
#undef binblocks
#undef MAX_SMALLBIN_SIZE
#undef BINBLOCKWIDTH
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef frontlink
#undef MALLOC_ALIGNMENT
#undef MALLOC_ALIGN_MASK
#undef MINSIZE
#undef chunk2mem
#undef set_head_size
#undef initial_top

#define malloc_unlock(r) ((void (*)(s32))func_00198A88)(r)
#define SIZE_SZ (sizeof(INTERNAL_SIZE_T))
#define PREV_INUSE 0x1
#define SIZE_BITS 0x3
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define bin_at(i) ((mchunkptr)((char *)&(D_0028FAA8[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define MAX_SMALLBIN_SIZE 512
#define BINBLOCKWIDTH 4
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz)                                                                              \
    ((((sz) >> 9) == 0)      ? ((sz) >> 3)                                                         \
     : (((sz) >> 9) <= 4)    ? 56 + ((sz) >> 6)                                                    \
     : (((sz) >> 9) <= 20)   ? 91 + ((sz) >> 9)                                                    \
     : (((sz) >> 9) <= 84)   ? 110 + ((sz) >> 12)                                                  \
     : (((sz) >> 9) <= 340)  ? 119 + ((sz) >> 15)                                                  \
     : (((sz) >> 9) <= 1364) ? 124 + ((sz) >> 18)                                                  \
                             : 126)
#define idx2binblock(ix) ((unsigned long)1 << ((ix) / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD)                                                                          \
    {                                                                                              \
        BK = P->bk;                                                                                \
        FD = P->fd;                                                                                \
        FD->bk = BK;                                                                               \
        BK->fd = FD;                                                                               \
    }
#define link_last_remainder(P)                                                                     \
    {                                                                                              \
        last_remainder->fd = last_remainder->bk = P;                                               \
        P->fd = P->bk = last_remainder;                                                            \
    }
#define frontlink(P, S, IDX, BK, FD)                                                               \
    {                                                                                              \
        if (S < MAX_SMALLBIN_SIZE) {                                                               \
            IDX = smallbin_index(S);                                                               \
            mark_binblock(IDX);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        } else {                                                                                   \
            IDX = bin_index(S);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            if (FD == BK) {                                                                        \
                mark_binblock(IDX);                                                                \
            } else {                                                                               \
                while (FD != BK && S < chunksize(FD))                                              \
                    FD = FD->fd;                                                                   \
                BK = FD->bk;                                                                       \
            }                                                                                      \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        }                                                                                          \
    }
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MINSIZE (sizeof(struct malloc_chunk))
#define chunk2mem(p) ((void *)((char *)(p) + 2 * SIZE_SZ))
#define request2size(req)                                                                          \
    (((long)((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) < (long)(MINSIZE + MALLOC_ALIGN_MASK))         \
         ? ((MINSIZE + MALLOC_ALIGN_MASK) & ~(MALLOC_ALIGN_MASK))                                  \
         : (((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) & ~(MALLOC_ALIGN_MASK)))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)(((char *)(p)) + (s)))->size |= PREV_INUSE)
#define next_bin(b) ((mchunkptr)((char *)(b) + 2 * sizeof(mchunkptr)))
#define prev_bin(b) ((mchunkptr)((char *)(b) - 2 * sizeof(mchunkptr)))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define MAX_SMALLBIN ((MAX_SMALLBIN_SIZE / 8) - 1)
#define is_small_request(nb) (nb < MAX_SMALLBIN_SIZE - 8)
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define long_sub_size_t(x, y) ((x < y) ? -((long)(y - x)) : (x - y));

void *_malloc_r(s32 reent_ptr, s32 bytes);

#undef malloc_unlock
#undef SIZE_SZ
#undef PREV_INUSE
#undef SIZE_BITS
#undef chunksize
#undef set_head
#undef set_foot
#undef chunk_at_offset
#undef bin_at
#undef top
#undef last_remainder
#undef binblocks
#undef MAX_SMALLBIN_SIZE
#undef BINBLOCKWIDTH
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef frontlink
#undef MALLOC_ALIGNMENT
#undef MALLOC_ALIGN_MASK
#undef MINSIZE
#undef chunk2mem
#undef request2size
#undef set_inuse_bit_at_offset
#undef next_bin
#undef prev_bin
#undef first
#undef last
#undef MAX_SMALLBIN
#undef is_small_request
#undef clear_last_remainder
#undef long_sub_size_t

s32 _mbtowc_r(void *r, s32 *pwc, const char *s, u32 n, s32 *state);

// src: DOTR src/sdk/newlib_2.c memchr
void *memchr(const void *s, s32 c, u32 n) __asm__("Libc_Memchr");
void *memchr(const void *s, s32 c, u32 n) {
    register s32 r4 __asm__("$4");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	sltiu	$2,$6,0x10\n"
        "	bnez	$2,.L_func_00198618_001986B8\n"
        "	andi	$5,$5,0xFF\n"
        "	andi	$2,$4,0xF\n"
        "	bnez	$2,.L_func_00198618_001986B8\n"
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
        ".L_func_00198618_00198678:\n"
        "	lq	$2,0x0($7)\n"
        "	pxor	$2,$2,$9\n"
        "	pcpyld	$10,$4,$4\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$10\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$8\n"
        "	pcpyud	$3,$2,$9\n"
        "	or	$2,$2,$3\n"
        "	bnel	$2,$0,.L_func_00198618_001986B8\n"
        "	daddu	$4,$7,$0\n"
        "	addiu	$6,$6,-0x10\n"
        "	sltiu	$2,$6,0x10\n"
        "	beqz	$2,.L_func_00198618_00198678\n"
        "	addiu	$7,$7,0x10\n"
        "	daddu	$4,$7,$0\n"
        ".L_func_00198618_001986B8:\n"
        "	lui	$2,(0xFFFFFFFF >> 16)\n"
        "	addiu	$6,$6,-0x1\n"
        "	ori	$2,$2,(0xFFFFFFFF & 0xFFFF)\n"
        "	beq	$6,$2,.L_func_00198618_001986E8\n"
        "	nop\n"
        "	lui	$3,(0xFFFFFFFF >> 16)\n"
        "	ori	$3,$3,(0xFFFFFFFF & 0xFFFF)\n"
        ".L_func_00198618_001986D4:\n"
        "	lbu	$2,0x0($4)\n"
        "	beq	$2,$5,.L_func_00198618_001986F0\n"
        "	addiu	$6,$6,-0x1\n"
        "	bne	$6,$3,.L_func_00198618_001986D4\n"
        "	addiu	$4,$4,0x1\n"
        ".L_func_00198618_001986E8:\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".L_func_00198618_001986F0:\n"
        "	.set	reorder\n"
        : "=r"(r4));
    return (void *)r4;
}

s32 memcmp(s32 *a, s32 *b, s32 n);

void *memcpy(void *dst, const void *src, s32 n);

// src: DOTR src/sdk/newlib_2.c memmove
s32 memmove(s32 dst, s32 src) {
    register s32 r8 __asm__("$8");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	daddu	$8,$4,$0\n"
        "	sltu	$2,$5,$8\n"
        "	beqz	$2,.L_func_00198840_00198898\n"
        "	daddu	$3,$8,$0\n"
        "	addu	$7,$5,$6\n"
        "	sltu	$2,$8,$7\n"
        "	beqz	$2,.L_func_00198840_00198898\n"
        "	addiu	$2,$0,-0x1\n"
        "	addu	$3,$8,$6\n"
        "	addiu	$6,$6,-0x1\n"
        "	beq	$6,$2,.L_func_00198840_0019893C\n"
        "	daddu	$5,$7,$0\n"
        "	daddu	$4,$2,$0\n"
        ".L_func_00198840_00198874:\n"
        "	addiu	$5,$5,-0x1\n"
        "	addiu	$3,$3,-0x1\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	sb	$2,0x0($3)\n"
        "	bne	$6,$4,.L_func_00198840_00198874\n"
        "	nop\n"
        "	jr	$31\n"
        "	daddu	$2,$8,$0\n"
        ".L_func_00198840_00198898:\n"
        "	sltiu	$2,$6,0x20\n"
        "	bnel	$2,$0,.L_func_00198840_00198914\n"
        "	addiu	$6,$6,-0x1\n"
        "	or	$2,$5,$3\n"
        "	andi	$2,$2,0xF\n"
        "	bnel	$2,$0,.L_func_00198840_00198914\n"
        "	addiu	$6,$6,-0x1\n"
        "	daddu	$7,$3,$0\n"
        ".L_func_00198840_001988B8:\n"
        "	lq	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x20\n"
        "	addiu	$5,$5,0x10\n"
        "	sltiu	$4,$6,0x20\n"
        "	sq	$3,0x0($7)\n"
        "	addiu	$7,$7,0x10\n"
        "	lq	$2,0x0($5)\n"
        "	addiu	$5,$5,0x10\n"
        "	sq	$2,0x0($7)\n"
        "	beqz	$4,.L_func_00198840_001988B8\n"
        "	addiu	$7,$7,0x10\n"
        "	sltiu	$2,$6,0x8\n"
        "	bnez	$2,.L_func_00198840_00198910\n"
        "	daddu	$3,$7,$0\n"
        ".L_func_00198840_001988F0:\n"
        "	ld	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x8\n"
        "	addiu	$5,$5,0x8\n"
        "	sltiu	$2,$6,0x8\n"
        "	sd	$3,0x0($7)\n"
        "	beqz	$2,.L_func_00198840_001988F0\n"
        "	addiu	$7,$7,0x8\n"
        "	daddu	$3,$7,$0\n"
        ".L_func_00198840_00198910:\n"
        "	addiu	$6,$6,-0x1\n"
        ".L_func_00198840_00198914:\n"
        "	addiu	$2,$0,-0x1\n"
        "	beq	$6,$2,.L_func_00198840_0019893C\n"
        "	daddu	$4,$2,$0\n"
        ".L_func_00198840_00198920:\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	sb	$2,0x0($3)\n"
        "	addiu	$3,$3,0x1\n"
        "	bne	$6,$4,.L_func_00198840_00198920\n"
        "	nop\n"
        ".L_func_00198840_0019893C:\n"
        "	.set	reorder\n"
        : "=r"(r8));
    return r8;
}

void *memset(void *dst, s32 c, u32 n);

void func_00198A08(s32 r);

s32 func_00198A88(s32 r);

i2b_Bigint *_Balloc(void *ptr, s32 k);

void _Bfree(void *ptr, void *v);

i2b_Bigint *func_00198BB0(void *ptr, i2b_Bigint *b, s32 m, s32 a);

i2b_Bigint *func_00198CB8(void *ptr, const char *s, s32 nd0, s32 nd, u32 y9);

s32 func_00198DE8(u32 x);

s32 func_00198E68(u32 *y);

i2b_Bigint *func_00198F28(void *ptr, s32 i);

#define MU_Storeinc(a, b, c) (((u16 *)a)[1] = (u16)b, ((u16 *)a)[0] = (u16)c, a++)

i2b_Bigint *func_00198F60(void *ptr, i2b_Bigint *a, i2b_Bigint *b);

i2b_Bigint *func_00199170(void *arg0, i2b_Bigint *b, s32 k);

i2b_Bigint *func_00199270(void *ptr, i2b_Bigint *b, s32 k);

s32 func_001993C8(mcmp_Bigint *a, mcmp_Bigint *b);

#define md_Storeinc(a, b, c) (((u16 *)a)[1] = (u16)b, ((u16 *)a)[0] = (u16)c, a++)

i2b_Bigint *func_00199430(void *ptr, i2b_Bigint *a, i2b_Bigint *b);

double func_001995C0(double _x);

double func_00199690(i2b_Bigint *a, s32 *e);

typedef union {
    double d;
    unsigned int i[2];
} MpDouble_00199828;

#define word0_00199828(x) ((x).i[1])
#define word1_00199828(x) ((x).i[0])

i2b_Bigint *func_00199828(void *ptr, double dd, s32 *e, s32 *bits);

#undef word0_00199828
#undef word1_00199828

double func_001999B0(i2b_Bigint *a, i2b_Bigint *b);

double func_00199A80(s32 dig);

s32 func_00199AF0(vf_reent *ptr, const char *fmt, ...);

typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start((v), l)
#define va_end(v) __builtin_va_end(v)

void func_00199B50(const char *fmt, ...);

typedef s32 (*cmp_t_00199BC0)(const void *, const void *);

#define min(a, b) (a) < (b) ? a : b

#define swapcode(TYPE, parmi, parmj, n) {         \
        long i = (n) / sizeof(TYPE);              \
        register TYPE *pi = (TYPE *)(parmi);      \
        register TYPE *pj = (TYPE *)(parmj);      \
        do {                                      \
            register TYPE t = *pi;                \
            *pi++ = *pj;                          \
            *pj++ = t;                            \
        } while (--i > 0);                        \
    }

#define SWAPINIT(a, es) swaptype = ((char *)a - (char *)0) % sizeof(long) || \
    es % sizeof(long) ? 2 : es == sizeof(long) ? 0 : 1;

static inline void swapfunc_00199BC0(char *a, char *b, int n, int swaptype) {
    if (swaptype <= 1)
        swapcode(long, a, b, n)
    else
        swapcode(char, a, b, n)
}

#define swap(a, b)                          \
    if (swaptype == 0) {                    \
        long t = *(long *)(a);              \
        *(long *)(a) = *(long *)(b);        \
        *(long *)(b) = t;                   \
    } else                                  \
        swapfunc_00199BC0(a, b, es, swaptype)

#define vecswap(a, b, n) if ((n) > 0) swapfunc_00199BC0(a, b, n, swaptype)

static inline char *med3_00199BC0(char *a, char *b, char *c, cmp_t_00199BC0 cmp) {
    return cmp(a, b) < 0 ?
           (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a))
           : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}

void func_00199BC0(s32 arg0, u32 n, u32 es, void (*arg3)(void));

#undef min
#undef swapcode
#undef SWAPINIT
#undef swap
#undef vecswap

void func_0019A5B0(s64 arg0);

s32 func_0019A5C8(void);

s64 func_0019A630(s32 *ptr, s32 fd, s32 buf, s32 cnt);

#define malloc_unlock(r) ((void (*)(s32))func_00198A88)(r)
#define SIZE_SZ (sizeof(INTERNAL_SIZE_T))
#define PREV_INUSE 0x1
#define SIZE_BITS 0x3
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define bin_at(i) ((mchunkptr)((char *)&(D_0028FAA8[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define MAX_SMALLBIN_SIZE 512
#define BINBLOCKWIDTH 4
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz)                                                                              \
    ((((sz) >> 9) == 0)      ? ((sz) >> 3)                                                         \
     : (((sz) >> 9) <= 4)    ? 56 + ((sz) >> 6)                                                    \
     : (((sz) >> 9) <= 20)   ? 91 + ((sz) >> 9)                                                    \
     : (((sz) >> 9) <= 84)   ? 110 + ((sz) >> 12)                                                  \
     : (((sz) >> 9) <= 340)  ? 119 + ((sz) >> 15)                                                  \
     : (((sz) >> 9) <= 1364) ? 124 + ((sz) >> 18)                                                  \
                             : 126)
#define idx2binblock(ix) ((unsigned long)1 << ((ix) / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD)                                                                          \
    {                                                                                              \
        BK = P->bk;                                                                                \
        FD = P->fd;                                                                                \
        FD->bk = BK;                                                                               \
        BK->fd = FD;                                                                               \
    }
#define link_last_remainder(P)                                                                     \
    {                                                                                              \
        last_remainder->fd = last_remainder->bk = P;                                               \
        P->fd = P->bk = last_remainder;                                                            \
    }
#define frontlink(P, S, IDX, BK, FD)                                                               \
    {                                                                                              \
        if (S < MAX_SMALLBIN_SIZE) {                                                               \
            IDX = smallbin_index(S);                                                               \
            mark_binblock(IDX);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        } else {                                                                                   \
            IDX = bin_index(S);                                                                    \
            BK = bin_at(IDX);                                                                      \
            FD = BK->fd;                                                                           \
            if (FD == BK) {                                                                        \
                mark_binblock(IDX);                                                                \
            } else {                                                                               \
                while (FD != BK && S < chunksize(FD))                                              \
                    FD = FD->fd;                                                                   \
                BK = FD->bk;                                                                       \
            }                                                                                      \
            P->bk = BK;                                                                            \
            P->fd = FD;                                                                            \
            FD->bk = BK->fd = P;                                                                   \
        }                                                                                          \
    }
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MINSIZE (sizeof(struct malloc_chunk))
#define chunk2mem(p) ((void *)((char *)(p) + 2 * SIZE_SZ))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define initial_top ((mchunkptr)(bin_at(0)))
#define request2size(req)                                                                              (((long)((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) < (long)(MINSIZE + MALLOC_ALIGN_MASK))                  ? ((MINSIZE + MALLOC_ALIGN_MASK) & ~(MALLOC_ALIGN_MASK))                                           : (((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) & ~(MALLOC_ALIGN_MASK)))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)(((char *)(p)) + (s)))->size |= PREV_INUSE)
#define long_sub_size_t(x, y) ((x < y) ? -((long)(y - x)) : (x - y));
#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - 2 * SIZE_SZ))
#define next_chunk(p) ((mchunkptr)(((char *)(p)) + ((p)->size & ~PREV_INUSE)))
#define prev_chunk(p) ((mchunkptr)(((char *)(p)) - ((p)->prev_size)))
#define inuse(p) ((((mchunkptr)(((char *)(p)) + ((p)->size & ~PREV_INUSE)))->size) & PREV_INUSE)
#define prev_inuse(p) ((p)->size & PREV_INUSE)
#define MALLOC_COPY(dest, src, nbytes) do {                                                                                                      INTERNAL_SIZE_T mcsz = (nbytes);                                                                   if (mcsz <= 9 * sizeof(mcsz)) {                                                                        INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(src);                                                 INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(dest);                                                if (mcsz >= 5 * sizeof(mcsz)) {                                                                        *mcdst++ = *mcsrc++;                                                                               *mcdst++ = *mcsrc++;                                                                               if (mcsz >= 7 * sizeof(mcsz)) {                                                                        *mcdst++ = *mcsrc++;                                                                               *mcdst++ = *mcsrc++;                                                                               if (mcsz >= 9 * sizeof(mcsz)) {                                                                        *mcdst++ = *mcsrc++;                                                                               *mcdst++ = *mcsrc++;                                                                           }                                                                                              }                                                                                              }                                                                                                  *mcdst++ = *mcsrc++;                                                                               *mcdst++ = *mcsrc++;                                                                               *mcdst = *mcsrc;                                                                               } else                                                                                                 func_00198790(dest, src, mcsz);                                                            } while (0)

void *func_0019A690(void *reent, void *oldmem, s32 bytes);

#undef malloc_unlock
#undef SIZE_SZ
#undef PREV_INUSE
#undef SIZE_BITS
#undef chunksize
#undef set_head
#undef set_foot
#undef chunk_at_offset
#undef bin_at
#undef top
#undef last_remainder
#undef binblocks
#undef MAX_SMALLBIN_SIZE
#undef BINBLOCKWIDTH
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef frontlink
#undef MALLOC_ALIGNMENT
#undef MALLOC_ALIGN_MASK
#undef MINSIZE
#undef chunk2mem
#undef set_head_size
#undef initial_top
#undef mem2chunk
#undef request2size
#undef set_inuse_bit_at_offset
#undef long_sub_size_t
#undef next_chunk
#undef prev_chunk
#undef inuse
#undef prev_inuse
#undef MALLOC_COPY

s32 func_0019AC30(void *arg0);

typedef struct sr_reent { u8 pad0[0x38]; s32 __sdidinit; } sr_reent;
typedef struct sr_sbuf { u8 *_base; s32 _size; } sr_sbuf;
typedef struct sr_FILE {
    u8 *_p;
    s32 _r;
    s32 _w;
    s16 _flags;
    s16 _file;
    sr_sbuf _bf;
    s32 _lbfsize;
    void *_cookie;
    s32 (*_read)(void *, char *, s32);
    s32 (*_write)(void *, const char *, s32);
    void *_seek;
    void *_close;
    sr_sbuf _ub;
    u8 *_up;
    s32 _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    sr_sbuf _lb;
    s32 _blksize;
    s32 _offset;
    sr_reent *_data;
} sr_FILE;

s32 func_0019AC68(void *arg0);

double func_0019ADE8(double x, double y);

s32 func_0019AE30(double x);
