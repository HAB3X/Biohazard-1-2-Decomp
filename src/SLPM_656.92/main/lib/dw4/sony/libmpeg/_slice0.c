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

extern char D_0021FB08[];
// src: DW4 src/sony/libmpeg/mpc.c _slice0
int _slice0(_sceMpegDecoder *dec, int MBAmax) {
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0)
        return ret;
    dec->error = 0;

    for (;;) {
        if (MBA >= MBAmax)
            return 0;

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdec(dec))
            return dec->abort == 0 ? 2 : 4;

        if (MBAinc == 0) {
            if (!_ipuShowBits(dec, 23) || dec->error) {
                dec->error = 0;
                return 3;
            } else {
                MBAinc = _getMacroblockAddressIncrement(dec);
                if (dec->error)
                    goto resync;
            }
        }

        if (MBA >= MBAmax) {
            _sceMpegError(dec, D_0021FB08 /* "Too many macroblocks in picture" */);
            return 2;
        }

        if (MBAinc == 1) {
            if (!_decMB0(dec, &macroblock_type, &motion_type, &dct_type, PMV, motion_vertical_field_select,
                         dmvector)) {
resync:
                dec->error = 0;
                return 1;
            }
        } else {
            if (!_skipMB0(dec, PMV, &motion_type, motion_vertical_field_select, &macroblock_type))
                goto fail;
        }

        if (!_motionCompensation(dec, MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select,
                                 dmvector)) {
fail:
            dec->error = 0;
            return 2;
        }

        if (MBA)
            _doMC(dec, dec->mb_buffer ^ 1);
        MBA++;
        dec->mb_buffer ^= 1;
        MBAinc--;
    }
}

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
