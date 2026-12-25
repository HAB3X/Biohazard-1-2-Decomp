// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _pictureData_f2.c */
/* Sony's MPEG library (libmpeg): decoding the slices of one picture.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission):
   src/sony/libmpeg/mpc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libmpeg.h"
#define D9_CHCR (*(volatile unsigned int *)0x1000d400)

extern char D_0021FAA0[];

void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _slice0(_sceMpegDecoder *dec, int MBAmax);

/* Decodes the whole body of one movie picture. A picture is stored as strips ("slices") of 16-by-16 blocks; this
   decodes strip after strip, then finishes the last block.
   In: `dec`, the movie decoder. Out: 1 when the picture was decoded, 0 when it was given up (a damaged picture is
   skipped), 4 when the game stopped the movie.
   _decPicture calls it for every picture while a film plays.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _pictureData
int _pictureData(_sceMpegDecoder *dec) {
    int MBAmax;
    int ret;

    /* Step 1. Start at the first block. A picture stored as one interlaced half (only the odd lines or only the even
       lines; the TV shows the two halves in turn) has half as many blocks. */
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
    /* Step 4. Wait for the last fetch from the earlier pictures, then build the last block. */
    while ((D9_CHCR >> 8) & 1) {
    }
    if (ret == 0) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    /* Step 5. A spoiled picture: note for developers that it is being skipped. */
    if (ret == 1 || ret == 2) {
        _sceMpegError(dec, D_0021FAA0 /* "= Skip to the next picture =" */);
    }
    return ret == 0;
}
