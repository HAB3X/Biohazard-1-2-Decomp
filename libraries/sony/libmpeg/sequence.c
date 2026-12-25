// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > sequence.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/sequence.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _setFieldPointers _initRefImages
#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"

void _initSeq(sceMpeg *mp);

void _setFieldPointers(_sceMpegPicture *p0, _sceMpegPicture *p1, _sceMpegPicture *p2, _sceMpegPicture *p3,
                       _sceMpegPicture *p4, _sceMpegPicture *p5, _sceMpegPicture *p6, _sceMpegPicture *p7,
                       _sceMpegPicture *p8, char *buffer0, char *buffer1, char *buffer2, int width, int height);

void _loadQuantMatrix(_sceMpegDecoder *dec, unsigned int command, unsigned char *matrix);

#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000

unsigned char _defaultIntraMatrix[64] = {
    8, 16, 16, 19, 16, 19, 22, 22,
    22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27,
    27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32,
    34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48,
    46, 46, 56, 56, 58, 69, 69, 83,
};

unsigned char _defaultNonIntraMatrix[64] = {
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16,
};

/* Records a picture's width and height, in dots and in 16-by-16 blocks. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _setPictureSize
int _setPictureSize(_sceMpegPicture *picture, int width, int height)  {
    picture->width = width;
    picture->mb_width = width >> 4;
    picture->height = height;
    picture->mb_height = height >> 4;
    return 1;
}

/* Reads the movie's main header: the picture size, the data rate, and the two "quantiser" tables (64 numbers each
   that say how coarsely each part of a block's detail was stored; coarser takes less room). In: `dec`, the
   decoder.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs when a movie the game plays reaches its main header (_sceMpegNextHeader calls it), at the start of the movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _sequenceHeader
void _sequenceHeader(_sceMpegDecoder *dec)  {
    unsigned int bits;

    /* Step 1. Width and height in dots, read together with two settings that are not kept (picture shape and picture
       rate); a height over 2,800 dots is reported as an error. */
    dec->first_picture_structure = 0;
    bits = _ipuGetBits(dec, 32);
    dec->h_size = bits >> 20;
    dec->v_size = (bits >> 8) & 0xfff;
    if (dec->v_size > 2800) _sceMpegError(dec, "vertical size > 2800");
    /* Step 2. The data rate and the size of player memory the movie expects, read together with a check bit that is
       not kept. */
    bits = _ipuGetBits(dec, 30);
    dec->bit_rate = bits >> 12;
    dec->vbv_buffer_size = (bits >> 1) & 0x3ff;
    /* Step 3. The table for pictures stored whole: the movie's own, loaded by the chip straight from the data, or the
       standard one. */
    if ((dec->load_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_INTRA);
        _sceMpegWaitIpuIdle(dec);
    } else {
        _loadQuantMatrix(dec, IPU_SETIQ_INTRA, _defaultIntraMatrix);
    }
    /* Step 4. The same for pictures stored as changes. */
    if ((dec->load_non_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_NON_INTRA);
        _sceMpegWaitIpuIdle(dec);
    } else {
        _loadQuantMatrix(dec, IPU_SETIQ_NON_INTRA, _defaultNonIntraMatrix);
    }
    /* Step 5. Any extensions; then size the decoder's picture memory for this movie. */
    _extensionAndUserData(dec);
    _initSeq(dec->mp);
}

/* Sizes the decoder's pictures for the movie whose header was just read, and lays out its picture memory when the size
   has changed. In: `mp`, the movie.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs after each main header of a movie the game plays (_sequenceHeader calls it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _initSeq
void _initSeq(sceMpeg *mp)  {
    _sceMpegDecoder *dec = mp->sys;
    int width, height;
    unsigned int bytes;

    /* Step 1. The older MPEG-1 format has none of MPEG-2's choices: fill in the fixed values (whole frames only;
       colour layout 1, colour at half the detail each way; colour system 5, the standard TV colour sums). */
    if (!dec->mpeg2) {
        dec->progressive_sequence = 1;
        dec->chroma_format = 1;
        dec->progressive_frame = 1;
        dec->picture_structure = MPEG_FRAME_PICTURE;
        dec->frame_pred_frame_dct = 1;
        dec->matrix_coefficients = 5;
    }
    /* Step 2. The size in 16-by-16 blocks, rounded up. An interlaced movie's height is rounded up to a multiple of
       32 dots instead, so it has an even number of blocks: one half for each interlaced half (the odd and the even
       lines). */
    dec->mb_width = (dec->h_size + 15) >> 4;
    dec->mb_height = dec->mpeg2 && !dec->progressive_sequence ? (dec->v_size + 31) >> 5 << 1 : (dec->v_size + 15) >> 4;
    height = dec->mb_height << 4;
    width = dec->mb_width << 4;
    /* Step 3. Same size as before: nothing more to do. */
    if (width == mp->width && height == mp->height) {
        return;
    }
    /* Step 4. Take back the old picture memory and get three pictures' worth, each starting at an address that is a
       multiple of 64 bytes (the size of one piece of the processor's cache, its small fast copy of memory). One
       picture takes 384 bytes for each 16-by-16 block of 256 dots. */
    mp->width = width;
    mp->height = height;
    bytes = (unsigned int)(width * 384 * height) >> 8;
    _sceMpegAlalcFree(&dec->alalc);
    dec->frame_buffers[0] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, 64);
    dec->frame_buffers[1] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, 64);
    dec->frame_buffers[2] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, 64);
    /* Step 5. Point the nine picture records at that memory: three whole frames, and three each of top and bottom
       halves at half height. */
    _setFieldPointers(&dec->pictures[0], &dec->pictures[1], &dec->pictures[2], &dec->pictures[3], &dec->pictures[4],
                      &dec->pictures[5], &dec->pictures[6], &dec->pictures[7], &dec->pictures[8],
                      dec->frame_buffers[0], dec->frame_buffers[1], dec->frame_buffers[2], width, height);
    _setPictureSize(&dec->pictures[0], width, height);
    _setPictureSize(&dec->pictures[1], width, height);
    _setPictureSize(&dec->pictures[2], width, height);
    _setPictureSize(&dec->pictures[3], width, height / 2);
    _setPictureSize(&dec->pictures[4], width, height / 2);
    _setPictureSize(&dec->pictures[5], width, height / 2);
    _setPictureSize(&dec->pictures[6], width, height / 2);
    _setPictureSize(&dec->pictures[7], width, height / 2);
    _setPictureSize(&dec->pictures[8], width, height / 2);
}

void _setFieldPointers(_sceMpegPicture *p0, _sceMpegPicture *p1, _sceMpegPicture *p2, _sceMpegPicture *p3,
                       _sceMpegPicture *p4, _sceMpegPicture *p5, _sceMpegPicture *p6, _sceMpegPicture *p7,
                       _sceMpegPicture *p8, char *buffer0, char *buffer1, char *buffer2, int width, int height);

/* Loads one 64-value "quantiser" table (how coarsely each part of a block's detail was stored; see _sequenceHeader)
   into the movie chip from memory. In: `dec`, the decoder; `command`, which of the chip's two tables; `matrix`, the
   values.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs after each main header of a movie the game plays, when the movie uses the standard tables (_sequenceHeader
   calls it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _loadQuantMatrix
void _loadQuantMatrix(_sceMpegDecoder *dec, unsigned int command, unsigned char *matrix)  {
    sceMpegCbData cbdata;
    int intr;

    /* Step 1. Ask the game to pause the flow of movie data, since the chip's input is needed. */
    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    /* Step 2. Wait for the chip and give it command 0, which empties what it holds of the movie data, so the next
       bytes it takes are the table's. */
    _sceMpegWaitIpuIdle(dec);
    *(volatile unsigned int *)0x10002000 = 0;
    _sceMpegWaitIpuIdle(dec);
    /* Step 3. Feed the 64 bytes to the chip through copy channel 4 (the hardware lane into the chip): set where the
       table is, a count of 4 pieces of 16 bytes, and start it, with interruptions (hardware signals that break into
       the program's work) off meanwhile. Then give the "load table" command. */
    intr = DIntr();
    *(volatile unsigned int *)0x1000B410 = (unsigned int)matrix & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B420 = 4;
    *(volatile unsigned int *)0x1000B400 = 0x101;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, command);
    _sceMpegWaitIpuIdle(dec);
    /* Step 4. Ask the game to restart the flow. */
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}

/* Reads the header extension that marks a movie as MPEG-2, and the extra bits it adds to the size and rate. In: `dec`,
   the decoder.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs when an MPEG-2 movie's header is read (_extensionAndUserData picks it from its table of readers).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _sequenceExtension
void _sequenceExtension(_sceMpegDecoder *dec)  {
    unsigned int bits;
    unsigned int profileLevel, bitRateExt, hSizeExt, vSizeExt, vbvExt;

    /* Step 1. The movie is MPEG-2: tell the chip. */
    dec->mpeg2 = 1;
    _ipuSetMpeg1(0);
    /* Step 2. Read, in this order: the movie's "profile and level" (which MPEG-2 features it uses, and how large a
       movie); whether it is whole frames only; its colour layout (only colour at half the detail each way, called
       4:2:0, is supported); extra size to add to the width, height, data rate and player memory size. */
    bits = _ipuGetBits(dec, 28);
    bitRateExt = (bits >> 1) & 0xfff;
    dec->chroma_format = (bits >> 17) & 3;
    vSizeExt = (bits >> 13) & 3;
    hSizeExt = (bits >> 15) & 3;
    if (dec->chroma_format != 1) _sceMpegError(dec, "_chroma_format needs to be 1: 420");
    dec->progressive_sequence = (bits >> 19) & 1;
    profileLevel = bits >> 20;
    vbvExt = _ipuGetBits(dec, 16) >> 8;
    /* Step 3. Report a profile and level this library does not support. It takes three: 0x48 ("main" features at TV
       size), 0x58 (the "simple" features at TV size) and 0x44 ("main" features at high-definition size). */
    if (profileLevel != 0x48 && profileLevel != 0x58 && profileLevel != 0x44) {
        _sceMpegError(dec, "Unsupported profile/level");
    }
    /* Step 4. Add the extra size on top of the width and height, the data rate and the player memory size read from
       the main header, so each can hold larger values. */
    dec->h_size = (hSizeExt << 12) | (dec->h_size & 0xfff);
    dec->v_size = (vSizeExt << 12) | (dec->v_size & 0xfff);
    dec->bit_rate += bitRateExt << 18;
    dec->vbv_buffer_size += vbvExt << 10;
}

/* Reads the part of the movie's header that says how it is meant to be shown: its colour system and the size of the
   display area. In: `dec`, the decoder.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs when a movie's header has this part (_extensionAndUserData picks it from its table of readers).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _sequenceDisplayExtension
void _sequenceDisplayExtension(_sceMpegDecoder *dec)  {
    /* Step 1. The TV system (not kept); then, if the movie says it has them, three colour descriptions, of which only
       the colour system is kept. */
    _ipuGetBits(dec, 3); /* the TV system */
    if (_ipuGetBits(dec, 1)) {
        _ipuGetBits(dec, 8); /* colour_primaries */
        _ipuGetBits(dec, 8); /* transfer_characteristics */
        dec->matrix_coefficients = _ipuGetBits(dec, 8);
    }
    /* Step 2. The display width and height in dots, with a check bit between. */
    dec->display_h_size = _ipuGetBits(dec, 14);
    _ipuGetBits(dec, 1); /* the check bit */
    dec->display_v_size = _ipuGetBits(dec, 14);
}

/* Reports an error: the movie uses MPEG-2's layered ("scalable") coding, which this library does not support.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _sequenceScalableExtension
void _sequenceScalableExtension(_sceMpegDecoder *dec)  {
    _sceMpegError(dec, "_sequenceScalableExtension() is not implemented");
}

/* Reports an error: the movie has a header extension of a kind this library does not know.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _unknownExtension
void _unknownExtension(_sceMpegDecoder *dec)  {
    _sceMpegError(dec, "Unknown Extension");
}

/* Reports an error: the picture uses layered ("spatial scalable") coding, which this library does not support.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _pictureSpatialScalableExtension
void _pictureSpatialScalableExtension(_sceMpegDecoder *dec)  {
    _sceMpegError(dec, "_pictureSpatialScalableExtension is not supported");
}

/* Reports an error: the picture uses layered ("temporal scalable") coding, which this library does not support.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _pictureTemporalScalableExtension
void _pictureTemporalScalableExtension(_sceMpegDecoder *dec)  {
    _sceMpegError(dec, "_pictureTemporalScalableExtension is not supported");
}

/* The library's own way of pausing the flow of movie data into the chip, used when the game has not supplied one. It
   has Sony's pause code store where the flow stopped, so it can carry on later. That note is kept inside the
   decoder's own record, which the game's movie record points to (the code reaches both by their byte places, 64 and
   104). Out: 1.
   Name: from Sony's library names (Digimon World 4's decomp).
   sceMpegCreate registers it; the decoder runs it whenever it must pause the data flow while the game plays a
   movie (a bad block, or loading a quantiser table).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sequence.c _sceMpegDefaultStopDMA
int _sceMpegDefaultStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData) {
    sceIpuStopDMA((sceIpuDmaEnv *)(*(char **)((char *)mp + 0x40) + 0x68));
    return 1;
}

/* The library's own way of carrying on the flow of movie data that was paused, used when the game has not supplied
   one. It reads back what _sceMpegDefaultStopDMA stored, from the same place in the decoder's record. Out: 1.
   Name: from Sony's library names (Digimon World 4's decomp).
   sceMpegCreate registers it; the decoder runs it after each pause of the data flow while the game plays a movie.
   Games: Both games.
   Versions: Japanese. */
int _sceMpegDefaultRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData) {
    sceIpuRestartDMA((sceIpuDmaEnv *)(*(char **)((char *)mp + 0x40) + 0x68));
    return 1;
}
