// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/mpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"
#define D9_CHCR (*(volatile unsigned int *)0x1000d400)

void _doMC(_sceMpegDecoder *dec, int buffer);

int _waitBdec(_sceMpegDecoder *dec);

void _doMC(_sceMpegDecoder *dec, int buffer);

int _waitBdec(_sceMpegDecoder *dec);

int _slice0(_sceMpegDecoder *dec, int MBAmax);

extern char D_0021FAA0[];

// src: DW4 src/sony/libmpeg/mpc.c _pictureData
int _pictureData(_sceMpegDecoder *dec)  {
    int MBAmax;
    int ret;

    dec->mb_buffer = 0;
    MBAmax = dec->mb_width * dec->mb_height;
    dec->mb_count = 0;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        MBAmax >>= 1;
    }
    do {
        ret = _slice0(dec, MBAmax);
    } while (ret == 1 || ret == 3);
    _sceMpegWaitIpuIdle(dec);
    if (!_waitBdec(dec)) {
        if (dec->abort) {
            return 4;
        }
        ret = 2;
    }
    while ((D9_CHCR >> 8) & 1)
        ;
    if (ret == 0) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    if (ret == 1 || ret == 2) {
        _sceMpegError(dec, D_0021FAA0 /* "= Skip to the next picture =" */);
    }
    return ret == 0;
}

int _slice0(_sceMpegDecoder *dec, int MBAmax);

void _sceMpegWaitIpuIdle(_sceMpegDecoder *dec);
