// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/mpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"

#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CMD64 (*(volatile long long *)0x10002000)
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile unsigned int *)0x10002020)
#define IPU_TOP64 (*(long long *)0x10002030)
#define D3_CHCR (*(volatile unsigned int *)0x1000b000)
#define D3_QWC (*(volatile unsigned int *)0x1000b020)
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D9_CHCR (*(volatile unsigned int *)0x1000d400)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)

#define IPU_CTRL_BUSY 0x80000000
#define IPU_CTRL_ECD 0x4000
#define IPU_CTRL_RST 0x40000000
#define IPU_CTRL_MP1_SHIFT 23
#define IPU_CTRL_PCT_SHIFT 24
#define D_ENABLE_CPND 0x10000
#define D_CHCR_STR 0x100

#define IPU_BCLR 0x00000000
#define IPU_BDEC 0x20000000
#define IPU_VDEC 0x30000000
#define IPU_FDEC 0x40000000

#define VDEC_MBAI 0
#define VDEC_MB_TYPE 1
#define VDEC_MOTION_CODE 2
#define VDEC_DMVECTOR 3

#define MB_INTRA 1
#define MB_PATTERN 2
#define MB_MOTION_BACKWARD 4
#define MB_MOTION_FORWARD 8
#define MB_QUANT 0x10

#define I_TYPE 1
#define P_TYPE 2
#define B_TYPE 3

#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8 2
#define MC_DMV 3

#define MBAI_STUFFING 34
#define MBAI_ESCAPE 35
#define MPEG1_STUFFING_CODE 15

#define POLLS_PER_NODATA 5000

void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int dmvector[2]);
void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows, int x,
              int y, int mvx, int mvy, int fieldMode, int average);
void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _ipuVdec(_sceMpegDecoder *dec, int table);
void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector);

void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy);

void _rix_000(_sceMpegMcFetch *fetch);
void _ri0_000(_sceMpegMcFetch *fetch);
void _rix_001(_sceMpegMcFetch *fetch);
void _ri0_001(_sceMpegMcFetch *fetch);
void _rix_010(_sceMpegMcFetch *fetch);
void _ri0_010(_sceMpegMcFetch *fetch);
void _rix_011(_sceMpegMcFetch *fetch);
void _ri0_011(_sceMpegMcFetch *fetch);
void _rix_100(_sceMpegMcFetch *fetch);
void _ri0_100(_sceMpegMcFetch *fetch);
void _rix_101(_sceMpegMcFetch *fetch);
void _ri0_101(_sceMpegMcFetch *fetch);
void _rix_110(_sceMpegMcFetch *fetch);
void _ri0_110(_sceMpegMcFetch *fetch);
void _rix_111(_sceMpegMcFetch *fetch);
void _ri0_111(_sceMpegMcFetch *fetch);
void _copyAddRefImage(unsigned char *dst, short *src, short *pred);
void _copyRefImage(unsigned char *dst, short *src);

extern _sceMpegMcKernel _rix[8];
extern _sceMpegMcKernel _ri0[8];

extern int _invalidatesBits[10];

#define ABORT_IPU()                                         \
    {                                                       \
        int intr = DIntr();                                 \
        D_ENABLEW = D_ENABLER | D_ENABLE_CPND;              \
        D4_CHCR = 0;                                        \
        D3_CHCR = 0;                                        \
        D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;             \
        if (intr) {                                         \
            EIntr();                                        \
        }                                                   \
        D3_QWC = 0;                                         \
        D4_QWC = 0;                                         \
        IPU_CTRL = IPU_CTRL_RST;                            \
    }

#define IPU_WAIT(dec)                                                                    \
    {                                                                                    \
        int polls = 0;                                                                   \
        while ((IPU_CTRL & (IPU_CTRL_BUSY | IPU_CTRL_ECD)) == IPU_CTRL_BUSY && !(dec)->abort) { \
            if (polls++ > POLLS_PER_NODATA) {                                            \
                _sceMpegDispatchMpegCbNodata((dec)->mp);                                 \
                polls = 0;                                                               \
            }                                                                            \
        }                                                                                \
    }

int _motionCompensation(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int mv_field_sel[2][2], int dmvector[2]);

void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                      int mv_field_sel[2][2], int dmvector[2]);

void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows,
              int x, int y, int mvx, int mvy, int fieldMode, int average);

void _doMC(_sceMpegDecoder *dec, int buffer);

// src: DW4 src/sony/libmpeg/mpc.c _rix_000
void _rix_000(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$15,$7\n"
        "bne $10,$0,1b\n"
        "daddu $15,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_000
void _ri0_000(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "li $15,-1\n"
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
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$15,$7\n"
        "bne $10,$0,2b\n"
        "daddu $15,$0,$0\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_001
void _rix_001(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_001
void _ri0_001(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "ori $11,$11,0x8000\n"
        "beq $7,$0,3f\n"
        "pextlb $15,$0,$8\n"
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
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_010
void _rix_010(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_010
void _ri0_010(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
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
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_011
void _rix_011(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_011
void _ri0_011(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_100
void _rix_100(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lq $10,0($5)\n"
        "lq $15,0($6)\n"
        "qfsrv $2,$15,$10\n"
        "pextlb $10,$0,$2\n"
        "pextub $15,$0,$2\n"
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_100
void _ri0_100(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
        "2:\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "pextlb $9,$0,$8\n"
        "addi $7,$7,-1\n"
        "addu $5,$5,$3\n"
        "addu $6,$6,$3\n"
        "lq $8,0($14)\n"
        "paddh $10,$9,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$2\n"
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_101
void _rix_101(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_101
void _ri0_101(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "ld $8,0($5)\n"
        "ld $9,0($6)\n"
        "pcpyld $8,$9,$8\n"
        "qfsrv $8,$8,$8\n"
        "ori $11,$11,0x8000\n"
        "beq $7,$0,3f\n"
        "pextlb $15,$0,$8\n"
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
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_110
void _rix_110(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $12,$11,$7\n"
        "bne $12,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_110
void _ri0_110(_sceMpegMcFetch *fetch) {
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
        "1:\n"
        "lw $7,8($4)\n"
        "addiu $11,$0,-1\n"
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
        "lq $8,0($14)\n"
        "paddh $10,$10,$8\n"
        "pcgth $9,$10,$0\n"
        "psrlh $9,$9,0xf\n"
        "paddh $10,$10,$9\n"
        "psrlh $10,$10,0x1\n"
        "sq $10,0($14)\n"
        "bgtz $7,2b\n"
        "addu $14,$14,$2\n"
        "addiu $5,$5,320\n"
        "addiu $6,$6,320\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,2b\n"
        "daddu $11,$0,$0\n"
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

// src: DW4 src/sony/libmpeg/mpc.c _rix_111
void _rix_111(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,128\n"
        "addiu $6,$6,128\n"
        "lw $7,12($4)\n"
        "and $10,$11,$7\n"
        "bne $10,$0,1b\n"
        "daddu $11,$0,$0\n"
        ".set reorder\n"
    );
}

// src: DW4 src/sony/libmpeg/mpc.c _ri0_111
void _ri0_111(_sceMpegMcFetch *fetch) {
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
        "addiu $5,$5,320\n"
        "lw $7,12($4)\n"
        "addiu $6,$6,320\n"
        "and $10,$10,$7\n"
        "bne $10,$0,2b\n"
        "andi $11,$11,0x7fff\n"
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

void _copyAddRefImage(unsigned char *dst, short *src, short *pred);

void _copyRefImage(unsigned char *dst, short *src);

void _ipuSetMpeg1(int mpeg1);

int _waitBdec(_sceMpegDecoder *dec);

int _getDmvector(_sceMpegDecoder *dec);

void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy);

int _getMacroblockAddressIncrement(_sceMpegDecoder *dec);

int _slice0(_sceMpegDecoder *dec, int MBAmax);

int _pictureData(_sceMpegDecoder *dec);

int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2]);

int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type);
int _decMB0(_sceMpegDecoder *dec, int *macroblock_type, int *motion_type, int *dct_type, int PMV[2][2][2],
            int mv_field_sel[2][2], int dmvector[2]);

int _slice0(_sceMpegDecoder *dec, int MBAmax);

int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type);

void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector);

void _decodeMotionVector(int *pred, int r_size, int motion_code, int motion_residual, int full_pel_vector);

void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector);

void _ipuCommand(_sceMpegDecoder *dec, unsigned int cmd);

void _sceMpegWaitIpuIdle(_sceMpegDecoder *dec);

long long _ipuWaitResult(_sceMpegDecoder *dec);

int _ipuVdec(_sceMpegDecoder *dec, int table);

unsigned int _ipuShowBits(_sceMpegDecoder *dec, int n);

void _ipuFlushBits(_sceMpegDecoder *dec, int n);

unsigned int _ipuGetBits(_sceMpegDecoder *dec, int n);
