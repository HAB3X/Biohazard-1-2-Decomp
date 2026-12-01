// cc: ee-gcc2.9-991111 -O2 -G0
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's folder): src/sce/libmpeg/mpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define _maxval D_00143CB0

#include "kfiv/sce/libmpeg/libmpeg.h"
#include "kfiv/sce/libmpeg/libmpeg_internal.h"
#include "kfiv/sce/libkernl/eeregs.h"
#include "kfiv/sce/libkernl/eekernel.h"
#include "kfiv/sce/libc/stdio.h"

extern MCState _mbcont;

int _motionComp0(int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector);

void _getAllRefs(int x, int y, int mbflags, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector);

void _rix_000();
void _rix_001();
void _rix_010();
void _rix_011();
void _rix_100();
void _rix_101();
void _rix_110();
void _rix_111();
void _ri0_000();
void _ri0_001();
void _ri0_010();
void _ri0_011();
void _ri0_100();
void _ri0_101();
void _ri0_110();
void _ri0_111();

extern void (*lumaCopy[8])();

extern void (*chromaCopy[8])();

void _getRef0(int *img, int lineOff, int predIdx, int yoff, int h, int x, int y, int mvx, int mvy,
              int fld, int avg);

void _doMC(int idx);

















// src: KFIV src/sce/libmpeg/mpc.c _copyAddRefImage
void _copyAddRefImage(void *dst, void *ref, void *diff) {
    __asm__ __volatile__(".set noreorder\n"
                         "addiu $12, $0, 0x18\n"
                         "lui $10, %%hi(D_00143CB0)\n"
                         "addiu $10, $10, %%lo(D_00143CB0)\n"
                         "lq $11, 0x0($10)\n"
                         "1:\n"
                         "lq $8, 0x0($5)\n"
                         "addi $12, $12, -0x1\n"
                         "lq $13, 0x0($6)\n"
                         "addiu $4, $4, 0x10\n"
                         "lq $9, 0x10($5)\n"
                         "paddh $8, $8, $13\n"
                         "lq $2, 0x10($6)\n"
                         "pminh $8, $8, $11\n"
                         "paddh $9, $9, $2\n"
                         "pmaxh $8, $8, $0\n"
                         "pminh $9, $9, $11\n"
                         "addiu $5, $5, 0x20\n"
                         "pmaxh $9, $9, $0\n"
                         "addiu $6, $6, 0x20\n"
                         "ppacb $10, $9, $8\n"
                         "bnez $12, 1b\n"
                         "sq $10, -0x10($4)\n"
                         ".set reorder\n" ::
                             : "$2", "$8", "$9", "$10", "$11", "$12", "$13", "memory");
}

void _copyRefImage(void *dst, void *src);

void _ipuSetMPEG1(int on);

int _waitBdecOut(void);

int _dmVector(void);

void _dualPrimeVector(int *DMV, int *dmvector, int mvx, int mvy);

int _mbAddressIncrement(void);

int _pictureData0(int frame);

int _sliceA0(int total, int *mba, int *inc, int PMV[2][2][2]);

int _slice0(int frame, int total);

int _skipMB0(int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *mb_type);

int _decMB0(int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2], int mv_field_sel[2][2],
            int *dmvector);

void _decode_motion_vector(int *pred, int r_size, int motion_code, int motion_r, int full_pel);

void _motionVectors(int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s, int mv_count,
                    int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

void _motionVector(int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel);

extern int top32Dirty[10];

void _sendIpuCommand(unsigned int cmd);

void _waitIpuIdle(void);

long long _waitIpuIdle64(void);

int _ipuVdec(int tbl);

int _peepBit(int bits);

void _flushBuf(int bits);

unsigned int _nextBit(int bits);

void _nextStartCode(void);

int _sliceB(void);

int _nextHeader(void);

void _pictureHeader(void);

extern int _tmpRefBase;

extern int _trFrameNumberA;

extern int _tmpRefGOPreset;

void _quantMatrixExtension(void);
void _copyrightExtension(void);
void _pictureDisplayExtension(void);
void _pictureCodingExtension(void);

extern void (*extHandler[11])(void);

void _extensionAndUserData(void);

void _pictureCodingExtension(void);

void _extrainfo(void);

void _updateTempTackData(void);

void _groupOfPicturesHeader(void);

void _quantMatrixExtension(void);

void _pictureDisplayExtension(void);

void _copyrightExtension(void);

int _decPicture(int frame, int refCount);

void _outputFrame(int frame, int refCount);

int _updateRefImage(int second);

int _isOutSizeOK(int *p);

void _cpr8(int *im);

int _markOutput(void);

void _getPtsDtsFlags(int *img, long long *pts, long long *dts, long long *flags);

extern unsigned int _showCount[16];

void _dispRefImage(int *img, int frame);

void _dispRefImageField(int *top, int *bot, int frame);
