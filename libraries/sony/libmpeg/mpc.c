// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > mpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/mpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _copyRefImage func_00143C68
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00143C68 _copyRefImage
#endif
#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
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

void _copyAddRefImage(unsigned char *dst, short *src, short *pred);

void _copyRefImage(unsigned char *dst, short *src);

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

_sceMpegMcKernel _rix[8] = {
    (_sceMpegMcKernel)_rix_000, (_sceMpegMcKernel)_rix_001,
    (_sceMpegMcKernel)_rix_010, (_sceMpegMcKernel)_rix_011,
    (_sceMpegMcKernel)_rix_100, (_sceMpegMcKernel)_rix_101,
    (_sceMpegMcKernel)_rix_110, (_sceMpegMcKernel)_rix_111,
};

_sceMpegMcKernel _ri0[8] = {
    (_sceMpegMcKernel)_ri0_000, (_sceMpegMcKernel)_ri0_001,
    (_sceMpegMcKernel)_ri0_010, (_sceMpegMcKernel)_ri0_011,
    (_sceMpegMcKernel)_ri0_100, (_sceMpegMcKernel)_ri0_101,
    (_sceMpegMcKernel)_ri0_110, (_sceMpegMcKernel)_ri0_111,
};

int _invalidatesBits[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 };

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

/* Places the decoded macroblock: starts motion compensation for a predicted one and points its buffer at
   its spot in the picture being decoded. */
const char D_0021F9A8[] = "Invalid modion type -- ignored(%d)";

/* Gets one 16-by-16 block of a movie picture ready to be built. A block stored whole needs nothing fetched. A block
   stored as a change needs the matching area of an earlier or later picture, found by following its motion vectors
   (how far the contents moved).
   In: `dec`, the decoder; `MBA`, the block's number; `MBAinc`, how many blocks were moved on; the block's kind and
   motion vectors. Out: 1, or 0 on a bad motion type.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _motionCompensation
int _motionCompensation(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int mv_field_sel[2][2], int dmvector[2])  {
    /* Where the block sits in the picture, in blocks and in dots. */
    int intra = macroblock_type & MB_INTRA;
    int bx = MBA % dec->mb_width;
    int by = MBA / dec->mb_width;
    int x = bx * 16;
    int y = by * 16;
    _sceMpegPicture *picture;

    /* Stored whole: wait for the fetch before, and note that nothing is predicted. */
    if (intra) {
        while ((D9_CHCR >> 8) & 1)
            ;
        dec->spr[dec->mb_buffer].predicted = 0;
    /* Stored as a change: check the motion type, work out which areas to fetch, wait for the fetch before, and start
       this one. */
    } else {
        if ((unsigned int)(motion_type - 1) >= 3) {
            _sceMpegError1(dec, D_0021F9A8 /* "Invalid modion type -- ignored(%d)" */, motion_type);
            dec->error = 1;
            return 0;
        }
        _getAllRefs(dec, x, y, macroblock_type, motion_type, PMV, mv_field_sel, dmvector);
        while ((D9_CHCR >> 8) & 1)
            ;
        dmaRefImage(dec);
        dec->spr[dec->mb_buffer].predicted = 1;
    }
    /* Note whether the block has stored changes to add. */
    if (MBAinc == 1 && (macroblock_type & MB_PATTERN)) {
        dec->spr[dec->mb_buffer].skipped = MBAinc;
    } else {
        dec->spr[dec->mb_buffer].skipped = 0;
    }
    /* Note where in the new picture the block goes: in the frame, or in the top or bottom half. */
    dec->spr[dec->mb_buffer].intra = intra;
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        dec->spr[dec->mb_buffer].dest =
            dec->slots[0].decode->base + (bx * dec->slots[0].decode->mb_height + by) * 384;
    } else {
        picture = dec->picture_structure == MPEG_BOTTOM_FIELD ? dec->slots[2].decode : dec->slots[1].decode;
        dec->spr[dec->mb_buffer].dest = picture->base + (bx * picture->mb_height + by) * 384;
    }
    return 1;
}

/* Fetches the reference blocks a predicted macroblock is built from: forward, then backward averaged with it. */
const char D_0021F9D0[] = "(a) invalid motion_type(%d)-0";

const char D_0021F9F0[] = "(b) invalid motion_type(%d)-1";

const char D_0021FA10[] = "(c) invalid motion_type(%d)-2";

/* Works out which areas of the earlier and later pictures one block is built from, and queues a fetch for each. The
   choice depends on the picture's kind, on whether it is a whole frame or one interlaced half, and on the block's
   motion type.
   In: `dec`, the decoder; `x`, `y`, the block's place; its kind, motion type and motion vectors.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _getAllRefs
void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                      int mv_field_sel[2][2], int dmvector[2])  {
    int bottom;
    int dstParity = 1;
    int average = 0;
    int DMV[2][2];
    _sceMpegPicture *refs[2][2];

    /* No fetches queued yet. */
    dec->spr[dec->mb_buffer].pred_count = 0;
    /* From the earlier picture ("forward"). */
    if ((macroblock_type & MB_MOTION_FORWARD) || dec->picture_coding_type == P_TYPE) {
        /* A whole-frame picture: one fetch of 16 rows; or two of 8 rows, one for each interlaced half; or the "dual
           prime" form, which fetches each half twice and averages. */
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (motion_type == MC_FRAME || !(macroblock_type & MB_MOTION_FORWARD)) {
                _getRef0(dec, dec->slots[0].ref_image, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == MC_FIELD) {
                _getRef0(dec, dec->slots[0].ref_image, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0],
             PMV[0][0][1] >> 1, MC_FIELD, 0);
                _getRef0(dec, dec->slots[0].ref_image, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0],
             PMV[1][0][1] >> 1, MC_FIELD, 0);
            } else if (motion_type == MC_DMV) {
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(dec, dec->slots[0].ref_image, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1, 0);
                _getRef0(dec, dec->slots[0].ref_image, 1, 0, 0, 8, x, y, DMV[0][0], DMV[0][1], 1, 1);
                _getRef0(dec, dec->slots[0].ref_image, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1, 0);
                _getRef0(dec, dec->slots[0].ref_image, 0, 1, 0, 8, x, y, DMV[1][0], DMV[1][1], 1, 1);
            } else {
                _sceMpegError1(dec, D_0021F9D0 /* "(a) invalid motion_type(%d)-0" */, motion_type);
            }
        /* A picture that is one interlaced half: the area may come from either half of the earlier frame, or from the
           first half of this same frame. One fetch of 16 rows, two of 8 rows, or the "dual prime" pair. */
        } else {
            refs[0][0] = dec->slots[1].ref_image;
            refs[0][1] = dec->slots[2].ref_image;
            refs[1][0] = dec->slots[1].prev_image;
            refs[1][1] = dec->slots[2].prev_image;
            bottom = dec->picture_structure == MPEG_BOTTOM_FIELD;
            if (dec->picture_coding_type == P_TYPE && dec->second_field && bottom != mv_field_sel[0][0]) {
                dstParity = 1;
            } else {
                dstParity = 0;
            }
            if (motion_type == MC_FIELD || !(macroblock_type & MB_MOTION_FORWARD)) {
                _getRef0(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0,
             0);
            } else if (motion_type == MC_16X8) {
                _getRef0(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1], 0,
             0);
                if (dec->picture_coding_type == P_TYPE && dec->second_field && bottom != mv_field_sel[1][0]) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                _getRef0(dec, refs[dstParity][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0], PMV[1][0][1], 0,
             0);
            } else if (motion_type == MC_DMV) {
                if (dec->second_field) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(dec, refs[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(dec, refs[dstParity][!bottom], 0, 0, 0, 16, x, y, DMV[0][0], DMV[0][1], 0, 1);
            } else {
                _sceMpegError1(dec, D_0021F9F0 /* "(b) invalid motion_type(%d)-1" */, motion_type);
            }
        }
        /* Anything fetched after this is averaged with what came from the earlier picture. */
        average = 1;
    }
    /* From the later picture ("backward"), in the same forms. */
    if (macroblock_type & MB_MOTION_BACKWARD) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            dstParity = 1;
            if (motion_type == MC_FRAME) {
                _getRef0(dec, dec->slots[0].prev_image, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
            } else {
                _getRef0(dec, dec->slots[0].prev_image, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0],
             PMV[0][1][1] >> 1, dstParity, average);
                _getRef0(dec, dec->slots[0].prev_image, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0],
             PMV[1][1][1] >> 1, dstParity, average);
            }
        } else if (motion_type == MC_FIELD) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 0, 16, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, average);
        } else if (motion_type == MC_16X8) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 0, 8, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, average);
            _getRef0(dec, mv_field_sel[1][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 8, 8, x, y,
                     PMV[1][1][0], PMV[1][1][1], 0, average);
        } else {
            _sceMpegError1(dec, D_0021FA10 /* "(c) invalid motion_type(%d)-2" */, motion_type);
        }
    }
}

/* Queues one fetch from an earlier or later picture: the area a motion vector points at, for both brightness and
   colour. It also picks the small routine that will blend the fetched dots into place.
   In: `dec`, the decoder; `ref`, the picture to fetch from; `refParity`, `dstParity`, which interlaced lines;
   `dstRow`, `rows`, which rows of the block; `x`, `y`, the block's place; `mvx`, `mvy`, the motion vector in half
   dots; `fieldMode`, `average`, how to read and blend.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _getRef0
void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows,
              int x, int y, int mvx, int mvy, int fieldMode, int average)  {
    unsigned int work;
    int n;
    _sceMpegMcFetch *luma;
    _sceMpegMcFetch *chroma;
    int lx;
    int ly;
    int lbx;
    int lby;
    int ry;
    int hx;
    int hy;
    int mode;
    int block;
    unsigned char *buffer;
    unsigned char *cbuffer;
    int cmvx;
    int cmvy;
    int cbx;
    int cby;
    int crow;
    int crows;

    /* Step 1. The next free fetch record of this block. */
    work = dec->mc_work;
    n = dec->spr[dec->mb_buffer].pred_count;
    luma = &dec->spr[dec->mb_buffer].luma[n];
    chroma = &dec->spr[dec->mb_buffer].chroma[n];
    /* Step 2. Brightness. Add the whole-dot part of the vector to the block's place. The odd half-dot parts are kept:
       they say the area lies between dots and must be averaged. */
    lx = (mvx >> 1) + x;
    if (fieldMode) {
        ly = ((mvy >> 1) << 1) + (dstRow + refParity) + y;
    } else {
        ly = (mvy >> 1) + (dstRow + refParity) + y;
    }
    hy = mvy & 1;
    hx = mvx & 1;
    /* Which 16-by-16 block of the picture that lands in, and where inside it. */
    lbx = lx >> 4;
    lby = ly >> 4;
    block = lbx * ref->mb_height + lby;
    luma->column = lx - (lbx << 4);
    luma->dst = (short *)(work + ((dstParity + dstRow) << 5));
    ry = ly - (lby << 4);
    /* How many of the rows lie in that block and how many spill into the block below. A half-dot vector needs one row
       more. */
    if (hy) {
        if (ry + (rows << fieldMode) >= 16) {
            luma->rows = (16 >> fieldMode) - (ry >> fieldMode) - 1;
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    } else {
        if (ry + (rows << fieldMode) >= 17) {
            luma->rows = (16 >> fieldMode) - (ry >> fieldMode);
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    }
    /* Where the fetched block will be in the scratch memory. */
    buffer = (unsigned char *)dec->spr[dec->mb_buffer].src + n * 1536;
    luma->left = buffer + ry * 16;
    luma->right = buffer + (ry * 16 + 768);
    luma->pitch = 16 << fieldMode;
    /* Pick the blend routine by: averaged or not, half dot sideways, half dot down. */
    mode = (average << 2) | (hx << 1) | hy;
    /* The chroma fetch reuses the luma coordinates, half-sample flags and (for the row) ly. */
    /* matching construct: gen.py statement-order search — order of the chroma setup statements */
    /* Step 3. Colour. The same sums at half size, since colour is stored at half the detail. */
    cmvy = mvy / 2;
    crows = rows >> 1;
    cmvx = mvx / 2;
    lx = (cmvx >> 1) + (x >> 1);
    crow = dstRow >> 1;
    if (fieldMode) {
        ly = ((cmvy >> 1) << 1) + (crow + refParity) + (y >> 1);
    } else {
        ly = (cmvy >> 1) + (crow + refParity) + (y >> 1);
    }
    cby = ly >> 3;
    ly -= cby << 3;
    cbx = lx >> 3;
    hx = cmvx & 1;
    hy = cmvy & 1;
    chroma->column = lx - (cbx << 3);
    chroma->dst = (short *)(work + 512 + ((dstParity + crow) << 4));
    if (hy) {
        if (ly + (crows << fieldMode) >= 8) {
            chroma->rows = (8 >> fieldMode) - (ly >> fieldMode) - 1;
            chroma->rows_below = crows - chroma->rows;
        } else {
            chroma->rows = crows;
            chroma->rows_below = 0;
        }
    } else {
        if (ly + (crows << fieldMode) >= 9) {
            chroma->rows = (8 >> fieldMode) - (ly >> fieldMode);
            chroma->rows_below = crows - chroma->rows;
        } else {
            chroma->rows = crows;
            chroma->rows_below = 0;
        }
    }
    cbuffer = buffer + ((cbx - lbx) * 2 + (cby - lby)) * 384;
    chroma->left = cbuffer + (ly * 8 + 256);
    chroma->right = cbuffer + (ly * 8 + 1024);
    chroma->pitch = 8 << fieldMode;
    /* Step 4. Note the two blocks of the picture to fetch (this one and its right neighbour), the two blend routines,
       and count the fetch. */
    dec->spr[dec->mb_buffer].block[n] = (unsigned char *)ref->base + block * 384;
    dec->spr[dec->mb_buffer].block_right[n] = (unsigned char *)ref->base + (block + ref->mb_height) * 384;
    dec->spr[dec->mb_buffer].luma_kernel[n] = _rix[mode];
    dec->spr[dec->mb_buffer].chroma_kernel[n] = _ri0[(average << 2) | (hx << 1) | hy];
    dec->spr[dec->mb_buffer].pred_count++;
}

/* Runs the prediction kernels of a decoded macroblock and adds the coefficients into its picture. */
const char D_0021FA30[] = "intra && skip MB";

/* Finishes one 16-by-16 block of a movie picture. A movie stores most blocks as "like this part of an earlier picture,
   plus these changes"; this builds the block from those parts and writes it into the new picture.
   In: `dec`, the decoder; `buffer`, which of the two work slots.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _doMC
void _doMC(_sceMpegDecoder *dec, int buffer)  {
    int n;

    /* Step 1. Blend the fetched parts of the earlier or later pictures into the work area, brightness and colour
       separately. */
    if (dec->spr[buffer].predicted) {
        for (n = 0; n < dec->spr[buffer].pred_count; n++) {
            dec->spr[buffer].luma_kernel[n](&dec->spr[buffer].luma[n]);
            dec->spr[buffer].chroma_kernel[n](&dec->spr[buffer].chroma[n]);
        }
    }
    /* Step 2. A block cannot be both "stored whole" and "passed over": report it. */
    if (dec->spr[buffer].intra && dec->spr[buffer].empty) {
        _sceMpegError(dec, D_0021FA30 /* "intra && skip MB" */);
    }
    /* Step 3. Write the block. Stored whole: copy it as decoded. Passed over: copy the earlier picture's part.
       Otherwise: the earlier picture's part plus the stored changes. */
    if (dec->spr[buffer].intra) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->spr[buffer].dst);
    } else if (dec->spr[buffer].empty) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work);
    } else {
        _copyAddRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work,
                         (short *)dec->spr[buffer].dst);
    }
}

void _copyAddRefImage(unsigned char *dst, short *src, short *pred);

void _copyRefImage(unsigned char *dst, short *src);

/* Tells the movie chip whether the movie is in the older MPEG-1 format or in MPEG-2. In: `mpeg1`, 1 for MPEG-1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuSetMpeg1
void _ipuSetMpeg1(int mpeg1)  {
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_MP1_SHIFT)) | (mpeg1 << IPU_CTRL_MP1_SHIFT);
}

/* Waits for the IPU to finish BDEC on the macroblock, feeding it when its input runs dry, and resets it when
   it reports an error. Returns 0 when the stream is aborted or the macroblock is in error. */
const char D_0021FA48[] = "Error code detected(BDEC)";

/* Waits for the movie chip to finish unpacking one block's picture data. While it waits it asks the game for more
   movie data whenever the input runs dry. In: `dec`, the decoder. Out: 1 when the block is ready; 0 when the game
   stopped the movie or the data was bad.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _waitBdec
int _waitBdec(_sceMpegDecoder *dec)  {
    int ok = 1;
    sceMpegCbData cbdata;
    sceMpegCbData cbdma;
    long long top;
    unsigned int bp;

    /* Step 1. Wait for the chip's command to finish. */
    _sceMpegWaitIpuIdle(dec);
    /* Step 2. While the block is still coming out: if the input has run dry, ask the game for more data; if the game
       stopped the movie, stop the chip and give up. */
    while (D3_QWC != 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (D4_QWC == 0 && !(D4_CHCR & D_CHCR_STR)) {
            cbdata.type = sceMpegCbNodata;
            _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
        }
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
    }
    /* Step 3. Pick up the bits the chip has looked ahead at, so the next header can be read. */
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    dec->bit_count = top < 0 ? ((bp & 0x1f) ? 32 - (bp & 0x1f) : 0) : 32;
    /* Step 4. The chip met bad data: report it, pause the game's data flow, reset the chip, restart the flow, stop the
       output copy and say the block failed. */
    if (IPU_CTRL & IPU_CTRL_ECD) {
        _sceMpegError(dec, D_0021FA48 /* "Error code detected(BDEC)" */);
        cbdma.type = sceMpegCbStopDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        IPU_CTRL = IPU_CTRL_RST;
        cbdma.type = sceMpegCbRestartDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        {
            int intr = DIntr();
            D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
            D3_CHCR = 0;
            D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
            if (intr) {
                EIntr();
            }
        }
        ok = 0;
        D3_QWC = 0;
    }
    return ok;
}

/* Reads one small correction to a motion vector, used by MPEG-2's "dual prime" way of coding interlaced movement. Out:
   the correction.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _getDmvector
int _getDmvector(_sceMpegDecoder *dec)  {
    int dmvector = _ipuVdec(dec, VDEC_DMVECTOR);

    return dmvector;
}

/* Works out the extra motion vectors of MPEG-2's "dual prime" coding: from the one vector that was sent and a small
   correction, the vectors that point into the opposite interlaced half.
   In: `dec`, the decoder; `DMV`, where to put them; `dmvector`, the correction; `mvx`, `mvy`, the vector that was
   sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _dualPrimeVector
void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy)  {
    /* A whole-frame picture needs two extra vectors, scaled by a half and by one and a half depending on which half
       comes first in time. */
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        if (dec->top_field_first) {
            DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    /* A picture that is one interlaced half needs one extra vector. */
    } else {
        DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == MPEG_TOP_FIELD)
            DMV[0][1]--;
        else
            DMV[0][1]++;
    }
}

const char D_0021FA68[] = "Invalid macroblock_address_increment code(0x%08x)";

/* Reads how many blocks to move on before the next stored block. Blocks in between are "passed over": the same as in
   the earlier picture. In: `dec`, the decoder. Out: the number of blocks; an error is marked in the decoder for a bad
   code.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _getMacroblockAddressIncrement
int _getMacroblockAddressIncrement(_sceMpegDecoder *dec)  {
    int increment = 0;
    unsigned int code;
    int more;
    unsigned int bits;

    /* Read codes until one gives the count. */
    do {
        code = _ipuVdec(dec, VDEC_MBAI);
        switch (code) {
        /* A padding code: read again. */
        case MBAI_STUFFING:
            more = 1;
            break;
        /* An "escape" code adds 33 and reads again, for long runs. */
        case MBAI_ESCAPE:
            more = 1;
            increment += 33;
            break;
        /* A code that is not in the table: padding in the older format is accepted; anything else is an error. */
        case 0:
            bits = _ipuShowBits(dec, 11);
            if (dec->mpeg2 && bits == MPEG1_STUFFING_CODE) {
                _ipuFlushBits(dec, 11);
                more = 1;
                break;
            }
            _sceMpegError1(dec, D_0021FA68 /* "Invalid macroblock_address_increment code(0x%08x)" */, code);
            dec->error = 1;
            return 1;
        /* An ordinary code is the count. */
        default:
            increment += code;
            more = 0;
            break;
        }
    } while (more);
    return increment;
}

int _slice0(_sceMpegDecoder *dec, int MBAmax);

/* Decodes the picture's slices. 1: decoded; 0 with the reason in the log otherwise; 4: aborted. */
const char D_0021FAA0[] = "= Skip to the next picture =";

/* Decodes the whole body of one movie picture. A picture is stored as strips ("slices") of 16-by-16 blocks; this
   decodes strip after strip, then finishes the last block.
   In: `dec`, the movie decoder. Out: 1 when the picture was decoded, 0 when it was given up (a damaged picture is
   skipped), 4 when the game stopped the movie.
   Games: Both games; File 2 also has its own copy in _pictureData_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _pictureData
int _pictureData(_sceMpegDecoder *dec)  {
    int MBAmax;
    int ret;

    /* Step 1. Start at the first block. A picture stored as one interlaced half has half as many blocks. */
    dec->mb_buffer = 0;
    MBAmax = dec->mb_width * dec->mb_height;
    dec->mb_count = 0;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        MBAmax >>= 1;
    }
    /* Step 2. Decode strips until the picture's last block, carrying on past strips that end early or have an error to
       recover from. */
    do {
        ret = _slice0(dec, MBAmax);
    } while (ret == 1 || ret == 3);
    /* Step 3. Wait for the movie chip to finish the last block's picture data. A failure here spoils the picture, or
       ends it when the game stopped the movie. */
    _sceMpegWaitIpuIdle(dec);
    if (!_waitBdec(dec)) {
        if (dec->abort) {
            return 4;
        }
        ret = 2;
    }
    while ((D9_CHCR >> 8) & 1)
        ;
    /* Step 4. Build the last block. */
    if (ret == 0) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    /* Step 5. A spoiled picture: note for developers that it is being skipped. */
    if (ret == 1 || ret == 2) {
        _sceMpegError(dec, D_0021FAA0 /* "= Skip to the next picture =" */);
    }
    return ret == 0;
}

/* The slice header up to the first macroblock: its address and a cleared set of motion predictors. */
const char D_0021FAC0[] = "slice_start_code(0x%08x) out of range";

const char D_0021FAE8[] = "_sliceA0(): error happens";

/* Starts one strip ("slice") of a movie picture: checks its marker, reads its header and works out which block it
   begins at.
   In: `dec`, the decoder; `MBAmax`, how many blocks the picture has; `MBA`, `MBAinc`, where to put the first block's
   number and the step; `PMV`, the motion predictions, reset here. Out: 0 to go on; 1 on an error the next strip can
   recover from; 2 when the marker is not a strip's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _sliceA0
int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2])  {
    int slice_vertical_position_extension;
    unsigned int code;
    int increment;

    /* Step 1. Find the next marker. A strip's marker carries the strip's row number, from 1 to 175. */
    dec->error = 0;
    _nextStartCode(dec);
    code = _ipuShowBits(dec, 32);
    if (code - 0x101 >= 0xaf) {
        _sceMpegError1(dec, D_0021FAC0 /* "slice_start_code(0x%08x) out of range" */, code);
        return 2;
    }
    /* Step 2. Read the strip's header and how many blocks along the row it starts. */
    _ipuFlushBits(dec, 32);
    slice_vertical_position_extension = _sliceHeader(dec);
    increment = _getMacroblockAddressIncrement(dec);
    *MBAinc = increment;
    if (dec->error) {
        _sceMpegError(dec, D_0021FAE8 /* "_sliceA0(): error happens" */);
        return 1;
    }
    /* Step 3. The first block's number: the row times the picture's width, plus the blocks along. */
    *MBA = (((slice_vertical_position_extension << 7) + (code & 0xff) - 1) * dec->mb_width + increment) - 1;
    *MBAinc = 1;
    /* Step 4. A new strip starts its predictions afresh: brightness levels and all motion vectors back to zero. */
    dec->dc_reset = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;
    return 0;
}

int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type);

int _decMB0(_sceMpegDecoder *dec, int *macroblock_type, int *motion_type, int *dct_type, int PMV[2][2][2],
            int mv_field_sel[2][2], int dmvector[2]);

/* One slice. 0: picture complete; 1: resynchronise at the next slice; 2: give up on the picture;
   3: the slice ended early; 4: aborted. */
const char D_0021FB08[] = "Too many macroblocks in picture";

/* Decodes one strip ("slice") of a movie picture, block by block.
   In: `dec`, the decoder; `MBAmax`, how many blocks the picture has. Out: 0 when the picture's last block is done. 1
   after an error the next strip can recover from. 3 when the strip ended normally. 2 when the picture is spoiled. 4
   when the game stopped the movie.
   Games: Both games; File 2 also has its own copy in _slice0_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _slice0
int _slice0(_sceMpegDecoder *dec, int MBAmax)  {
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    /* Step 1. Read the strip's header and find its first block. */
    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0)
        return ret;
    dec->error = 0;

    /* Step 2. For each block: stop at the picture's last one; wait for the movie chip to finish the block before. */
    for (;;) {
        if (MBA >= MBAmax)
            return 0;

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdec(dec))
            return dec->abort == 0 ? 2 : 4;

        /* Step 3. Read how many blocks to move on. A run of zero bits where that should be marks the strip's end. */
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

        /* A block number past the picture's end is damage. */
        if (MBA >= MBAmax) {
            _sceMpegError(dec, D_0021FB08 /* "Too many macroblocks in picture" */);
            return 2;
        }

        /* Step 4. A block that is stored: read its header and motion. Blocks that are passed over: treat them as "same
           as the earlier picture". */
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

        /* Step 5. Queue the fetches from the earlier pictures that this block is built from. */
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

/* A skipped macroblock: no coefficients, and the prediction carries over (reset in P pictures). */
const char D_0021FB28[] = "skiped macroblock in I picure is not allowed";

/* Handles a block that is passed over: nothing is stored for it, and it is copied from the earlier picture. In: `dec`,
   the decoder; the motion predictions and the block's kind, which are reset here. Out: 1, or 0 when the picture is a
   whole (I) picture, where passing over is not allowed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _skipMB0
int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type)  {
    int ok = 1;

    /* Step 1. Mark the block as having no stored changes, and start the brightness prediction afresh. */
    dec->spr[dec->mb_buffer].empty = 1;
    dec->dc_reset = 1;
    /* Step 2. In a P picture a passed-over block has not moved: zero the motion prediction. */
    if (dec->picture_coding_type == P_TYPE) {
        PMV[1][0][1] = 0;
        PMV[1][0][0] = 0;
        PMV[0][0][1] = 0;
        PMV[0][0][0] = 0;
    }
    /* Step 3. The block is copied as a whole frame, or from the same interlaced half. */
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        *motion_type = MC_FRAME;
    } else {
        *motion_type = MC_FIELD;
        mv_field_sel[0][0] = mv_field_sel[0][1] = dec->picture_structure == MPEG_BOTTOM_FIELD;
    }
    /* Step 4. A passed-over block in a whole picture is damage: report it. */
    if (dec->picture_coding_type == I_TYPE) {
        _sceMpegError(dec, D_0021FB28 /* "skiped macroblock in I picure is not allowed" */);
        ok = 0;
    }
    *macroblock_type &= ~MB_INTRA;
    return ok;
}

void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

/* The macroblock modes and motion vectors, then the IPU's BDEC of its coefficients. */
const char D_0021FB58[] = "Invalid macroblock_type code: 0";

/* Reads one stored block's header and starts the movie chip on its picture data.
   In: `dec`, the decoder; where to put the block's kind, its motion type and its detail type; `PMV`, the motion
   vectors, updated; the field choices and the dual-prime corrections. Out: 1 when read, 0 on bad data.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _decMB0
int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector)  {
    int macroblock_type;
    int motion_vector_count, mv_format, dmv, mvscale, dct_type;

    /* Step 1. Tell the chip the picture's kind and read the block's kind: stored whole, changed from the earlier
       picture, from the later one, or both. */
    IPU_CTRL = (IPU_CTRL & ~(7 << IPU_CTRL_PCT_SHIFT)) | (dec->picture_coding_type << IPU_CTRL_PCT_SHIFT);
    macroblock_type = *pmacroblock_type = _ipuVdec(dec, VDEC_MB_TYPE);
    if (macroblock_type == 0) {
        _sceMpegError(dec, D_0021FB58 /* "Invalid macroblock_type code: 0" */);
        dec->error = 1;
        return 0;
    }

    /* Step 2. How its movement is coded. Often the picture's header fixes this; otherwise two bits say. */
    if (macroblock_type & (MB_MOTION_FORWARD | MB_MOTION_BACKWARD)) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE && dec->frame_pred_frame_dct)
            *pmotion_type = MC_FRAME;
        else
            *pmotion_type = _ipuGetBits(dec, 2);
    } else if ((macroblock_type & MB_INTRA) && dec->concealment_motion_vectors) {
        *pmotion_type = (dec->picture_structure == MPEG_FRAME_PICTURE) ? MC_FRAME : MC_FIELD;
    }

    /* Step 3. From that: one vector or two, their form, and whether the "dual prime" corrections follow. */
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        motion_vector_count = (*pmotion_type == MC_FIELD) ? 2 : 1;
        mv_format = (*pmotion_type == MC_FRAME);
    } else {
        mv_format = 0;
        motion_vector_count = (*pmotion_type == MC_16X8) ? 2 : 1;
    }
    dmv = (*pmotion_type == MC_DMV);
    mvscale = (mv_format == 0 && dec->picture_structure == MPEG_FRAME_PICTURE);
    /* Step 4. Whether the block's detail was stored by frame lines or by interlaced lines. */
    dct_type = (dec->picture_structure == MPEG_FRAME_PICTURE) && (!dec->frame_pred_frame_dct)
                       && (*pmacroblock_type & (MB_INTRA | MB_PATTERN))
                   ? _ipuGetBits(dec, 1)
                   : 0;
    *pdct_type = dct_type;

    /* Step 5. A new coarseness setting, if the block brings one. */
    if (*pmacroblock_type & MB_QUANT)
        dec->quantiser_scale_code = _ipuGetBits(dec, 5);

    /* Step 6. The vectors from the earlier picture, in the MPEG-2 or the older form. */
    if ((*pmacroblock_type & MB_MOTION_FORWARD) || ((*pmacroblock_type & MB_INTRA) && dec->concealment_motion_vectors)) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 0, motion_vector_count, mv_format,
                           dec->f_code[0][0] - 1, dec->f_code[0][1] - 1, dmv, mvscale);
        else
            _motionVector(dec, PMV[0][0], dmvector, dec->forward_f_code - 1, dec->forward_f_code - 1, 0, 0,
                          dec->full_pel_forward_vector);
    }
    if (dec->error)
        return 0;

    /* Step 7. The vectors from the later picture. */
    if (*pmacroblock_type & MB_MOTION_BACKWARD) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 1, motion_vector_count, mv_format,
                           dec->f_code[1][0] - 1, dec->f_code[1][1] - 1, 0, mvscale);
        else
            _motionVector(dec, PMV[0][1], dmvector, dec->backward_f_code - 1, dec->backward_f_code - 1, 0, 0,
                          dec->full_pel_backward_vector);
    }
    if (dec->error)
        return 0;

    /* Step 8. Skip a marker bit some blocks carry. */
    if ((*pmacroblock_type & MB_INTRA) && dec->concealment_motion_vectors)
        _ipuFlushBits(dec, 1); /* marker bit */

    /* Step 9. If the block has picture data, point the chip's output at this block's work area and start it unpacking.
       Otherwise mark the block as having no stored changes. */
    if (*pmacroblock_type & (MB_INTRA | MB_PATTERN)) {
        receiveDataFromIPU(dec->spr[dec->mb_buffer].dst, 0x300);
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_BDEC | ((*pmacroblock_type & MB_INTRA) << 27) | (dec->dc_reset << 26)
                             | (*pdct_type << 25) | (dec->quantiser_scale_code << 16));
    } else {
        dec->spr[dec->mb_buffer].empty = 1;
    }
    dec->dc_reset = 0;
    if (dec->error)
        return 0;

    /* Step 10. Reset what the next block's predictions start from: the brightness level after a block not stored
       whole, and the motion vectors after a block stored whole or one in a P picture that has not moved. */
    if (!(*pmacroblock_type & MB_INTRA))
        dec->dc_reset = 1;

    if ((*pmacroblock_type & MB_INTRA) && !dec->concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }

    if (dec->picture_coding_type == P_TYPE && !(*pmacroblock_type & (MB_MOTION_FORWARD | MB_INTRA))) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (dec->picture_structure == MPEG_FRAME_PICTURE)
            *pmotion_type = MC_FRAME;
        else {
            *pmotion_type = MC_FIELD;
            motion_vertical_field_select[0][0] = (dec->picture_structure == MPEG_BOTTOM_FIELD);
        }
    }
    return 1;
}

/* Works out one part (sideways or up-and-down) of a motion vector. The movie stores each vector as a difference from
   the block before; this adds the difference to the prediction and wraps the result into the allowed range.
   In: `pred`, the prediction, replaced by the result; `r_size`, the range's size; `motion_code`, `motion_residual`,
   the stored difference in two parts; `full_pel_vector`, set when vectors count whole dots.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _decodeMotionVector
void _decodeMotionVector(int *pred, int r_size, int motion_code, int motion_residual, int full_pel_vector)  {
    int lim, vec;

    /* The range is 16 times 2 to the power `r_size`, in half dots. */
    lim = 16 << r_size;
    vec = full_pel_vector ? (*pred >> 1) : (*pred);

    /* A positive difference adds; past the top of the range it wraps to the bottom. */
    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vec >= lim)
            vec -= lim + lim;
    /* A negative difference subtracts; past the bottom it wraps to the top. */
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vec < -lim)
            vec += lim + lim;
    }
    *pred = full_pel_vector ? (vec << 1) : vec;
}

/* Reads the motion vectors for one direction (from the earlier or the later picture) of one block: one vector, or two
   when the two interlaced halves move separately.
   In: `dec`, the decoder; `PMV`, the vectors; `s`, the direction; `motion_vector_count`, one or two; the rest say how
   they are coded.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _motionVectors
void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale)  {
    /* One vector: it may be preceded by a bit choosing which interlaced half to take from. Both slots get the same
       vector. */
    if (motion_vector_count == 1) {
        if (mv_format == 0 && !dmv) {
            mv_field_sel[1][s] = mv_field_sel[0][s] = _ipuGetBits(dec, 1);
        }
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    /* Two vectors: each has its own choice bit. */
    } else {
        mv_field_sel[0][s] = _ipuGetBits(dec, 1);
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        mv_field_sel[1][s] = _ipuGetBits(dec, 1);
        _motionVector(dec, PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

/* Reads one motion vector: its sideways part, then its up-and-down part. A vector says where in the earlier or later
   picture this block's contents came from.
   In: `dec`, the decoder; `PMV`, the vector, updated; `dmvector`, where the dual-prime corrections go; `h_r_size`,
   `v_r_size`, the ranges; `dmv`, whether corrections follow; `mvscale`, whether the up-and-down part counts in half
   lines.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _motionVector
void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector)  {
    int motion_code, motion_residual;

    /* Step 1. The sideways part: a code, extra bits when the range is wide, then add to the prediction. */
    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? _ipuGetBits(dec, h_r_size) : 0;
    _decodeMotionVector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);

    /* A dual-prime correction follows it. */
    if (dmv)
        dmvector[0] = _getDmvector(dec);

    /* Step 2. The up-and-down part, the same way. For interlaced halves inside a frame the prediction is halved before
       and doubled after. */
    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? _ipuGetBits(dec, v_r_size) : 0;

    if (mvscale)
        PMV[1] >>= 1;

    _decodeMotionVector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);

    if (mvscale)
        PMV[1] <<= 1;

    /* Its dual-prime correction. */
    if (dmv)
        dmvector[1] = _getDmvector(dec);
}

/* Gives the movie chip a command, and notes whether that command uses up the bits of movie data the library had looked
   ahead at. In: `dec`, the decoder; `cmd`, the command.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuCommand
void _ipuCommand(_sceMpegDecoder *dec, unsigned int cmd)  {
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
}

/* Waits for the movie chip to finish its command. While it waits it now and then tells the game the decoder is short
   of data, so the game can supply more. If the game stops the movie, the chip is stopped. In: `dec`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _sceMpegWaitIpuIdle
void _sceMpegWaitIpuIdle(_sceMpegDecoder *dec)  {
    int polls = 0;

    while ((IPU_CTRL & (IPU_CTRL_BUSY | IPU_CTRL_ECD)) == IPU_CTRL_BUSY) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
}

/* Waits for the movie chip's answer to a command and returns it. While it waits it now and then tells the game the
   decoder is short of data. In: `dec`, the decoder. Out: the answer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuWaitResult
long long _ipuWaitResult(_sceMpegDecoder *dec)  {
    long long result;
    int polls = 0;

    while ((result = IPU_CMD64) < 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
    return result;
}

/* Has the movie chip decode one variable-length code from the movie data. (Common values are stored in few bits and
   rare ones in many; the chip holds the tables.) In: `dec`, the decoder; `table`, which table: block kind, motion code
   and so on. Out: the decoded value; an error is marked in the decoder when the code is not in the table.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuVdec
int _ipuVdec(_sceMpegDecoder *dec, int table)  {
    long long result;
    long long top;
    unsigned int bp;
    int cmd;
    int polls = 0;

    /* Step 1. Wait for the chip, then give it the "decode with this table" command. */
    IPU_WAIT(dec);
    cmd = (table << 26) | IPU_VDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    /* Step 2. Wait for the answer, telling the game now and then that data is short. The game stopping the movie ends
       the wait. */
    while ((result = IPU_CMD64) < 0) {
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
        if (polls++ > POLLS_PER_NODATA) {
            polls = 0;
            _sceMpegDispatchMpegCbNodata(dec->mp);
        }
    }
    /* Step 3. Pick up the bits the chip has looked ahead at. */
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    if (top < 0) {
        dec->bit_count = -(bp & 0x1f) & 0x1f;
    } else {
        dec->bit_count = 32;
    }
    /* Step 4. An answer of zero says the code was not in the table. */
    dec->error = (int)result == 0;
    return (short)result;
}

/* Looks at the next `n` bits of the movie data without using them up. In: `dec`, the decoder; `n`. Out: the bits.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuShowBits
unsigned int _ipuShowBits(_sceMpegDecoder *dec, int n)  {
    /* Ask the chip for a fresh look-ahead only when the stored one is stale or too short. */
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_WAIT(dec);
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> 28];
        dec->bits = _ipuWaitResult(dec);
        dec->bit_count = 32;
    }
    return dec->bits >> (32 - n);
}

/* Skips the next `n` bits of the movie data. In: `dec`, the decoder; `n`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuFlushBits
void _ipuFlushBits(_sceMpegDecoder *dec, int n)  {
    unsigned int cmd;

    IPU_WAIT(dec);
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    dec->bits = _ipuWaitResult(dec);
    dec->bit_count = 32;
}

/* Reads the next `n` bits of the movie data and moves past them. Nearly every header value is read through this. In:
   `dec`, the decoder; `n`. Out: the bits.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _ipuGetBits
unsigned int _ipuGetBits(_sceMpegDecoder *dec, int n)  {
    unsigned int cmd;
    unsigned int val;

    IPU_WAIT(dec);
    /* Step 1. Refresh the look-ahead if it is stale or too short. */
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> 28];
        dec->bits = _ipuWaitResult(dec);
    }
    /* Step 2. Take the bits from it. */
    val = dec->bits >> (32 - n);
    dec->bit_count = 32;
    /* Step 3. Tell the chip to move past them, and store the new look-ahead. */
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    dec->bits = _ipuWaitResult(dec);
    return val;
}
