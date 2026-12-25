// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > output.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/output.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
#include "cri/stdio_2.h"
#include "libgcc/softfloat.h"

extern unsigned int _fieldCounts[16];


/* The error text "Too small buffer size for %dx%d picture" that _checkImageBuffer fills in. */
extern char D_0021FC40[];

/* Checks that the game's picture memory is big enough for the picture about to be handed out, and reports an error
   when it is not. In: `dec`, the decoder; `picture`. Out: 1 when it fits.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture the game shows while a movie plays (_outputFrame and _outputFieldPair call it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/output.c _checkImageBuffer
int _checkImageBuffer(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    char message[256];
    int fits;

    /* Room given as a width and height: both must be big enough. Room given as a count of blocks: the count must be. */
    if (dec->image_height) {
        fits = dec->image_width >= picture->width && dec->image_height >= picture->height;
    } else {
        fits = dec->image_size >= picture->mb_width * picture->mb_height;
    }
    if (!fits) {
        sprintf(message, D_0021FC40 /* "Too small buffer size for %dx%d picture\n" */, picture->width, picture->height);
        _sceMpegError(dec, message);
    }
    return fits;
}


/* Copies a decoded picture to the game's memory as it is stored (brightness and colour, not yet screen colours). Each
   column of blocks goes through the processor's fast scratch memory: one fast copy in, one out.
   In: `dec`, the decoder; `picture`.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture the game shows while a movie plays (_outputFrame and _outputFieldPair call it), when the
   movie is asked for unconverted pictures.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/output.c _cpr8
void _cpr8(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    int fields;
    /* The copy hardware takes plain memory addresses, so the "skip the processor's cache" marker on an address
       (its first hex digit) is dropped. */
    unsigned int src = (unsigned int)picture->base & 0x0FFFFFFF;
    unsigned int dst = dec->image_buff & 0x0FFFFFFF;
    unsigned int out;
    int srcstep, dststep, qwc;
    int f, i, intr;

    /* Step 1. Work out the size of one column of blocks and how far apart the columns go in the game's memory. A block
       takes 384 bytes; half a block (one interlaced half's share of its lines) 192. The game's picture height counts
       dots, so it is divided by 16 to give blocks; byte counts are divided by 16 to give 16-byte units, which the
       copy hardware counts in. A pair of interlaced halves is copied in two passes. */
    if (dec->picture_structure == MPEG_FRAME_PICTURE || dec->image_height == 0) {
        srcstep = picture->mb_height * 384;
        qwc = srcstep >> 4;
        if (dec->image_height) {
            dststep = (dec->image_height >> 4) * 384;
        } else {
            dststep = srcstep;
        }
        fields = 1;
    } else {
        dststep = (dec->image_height >> 4) * 192;
        srcstep = (picture->mb_height >> 1) * 384;
        fields = 2;
        qwc = srcstep >> 4;
    }
    /* Step 2. For each pass and each column: copy the column into the scratch memory with copy channel 9 and wait;
       copy it out to the game's memory with channel 8 and wait. Each channel has four hardware words at fixed
       addresses: the scratch place, the memory place, the count, and a control word that starts it and says while it
       is still running. Each pass's output starts further on by the game's room size in half-blocks (192 bytes
       each). */
    for (f = 0; f < fields; f++) {
        out = dst;
        for (i = 0; i < picture->mb_width; i++) {
            intr = DIntr();
            *(volatile unsigned int *)0x1000D480 = 0;
            *(volatile unsigned int *)0x1000D410 = src;
            *(volatile unsigned int *)0x1000D420 = qwc;
            *(volatile unsigned int *)0x1000D400 = 0x101;
            if (intr) {
                EIntr();
            }
            while (*(volatile unsigned int *)0x1000D400 & 0x100);
            intr = DIntr();
            *(volatile unsigned int *)0x1000D080 = 0;
            *(volatile unsigned int *)0x1000D010 = out;
            *(volatile unsigned int *)0x1000D020 = qwc;
            *(volatile unsigned int *)0x1000D000 = 0x100;
            if (intr) {
                EIntr();
            }
            while (*(volatile unsigned int *)0x1000D000 & 0x100);
            while (*(volatile unsigned int *)0x1000D020);
            out += dststep;
            src += srcstep;
        }
        dst += dec->image_size * 192;
    }
}


/* Marks the picture as handed out (the mark _getpic waits for). On the movie's first picture handed out (the
   decoder's progress number not yet 2, "a picture has been shown") it also remembers the frame number, so later
   frames can be counted from it. In: `dec`, the decoder.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture the game shows while a movie plays (_outputFrame and _outputFieldPair call it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/output.c _endPicture
void _endPicture(_sceMpegDecoder *dec) {
    if (dec->seq_state != 2) {
        dec->seq_state = 2;
        dec->first_frame_no = dec->frame_no;
    }
    dec->pictureHandedOut = 1;
}

void _pictureTimeStamp(_sceMpegDecoder *dec, _sceMpegPicture *picture, long *pts, long *dts, long *flags);


/* Hands a finished whole-frame picture to the game. In: `dec`, the decoder; `picture`; `frameNo`, its number (not
   used).
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each whole-frame picture while the game plays a movie (_sceMpegOutputFrame, and _flushLastPicture at the
   end); you see that picture.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/output.c _outputFrame
void _outputFrame(_sceMpegDecoder *dec, _sceMpegPicture *picture, int frameNo) {
    sceMpeg *mp;

    /* Step 1. Work out the picture's time stamps and details, and how many TV fields it lasts (a TV draws each frame as
       two half-pictures, fields; 60 fields a second). A small number the time-stamp code takes from the picture's
       header picks the count from a 16-entry table. */
    mp = dec->mp;
    _pictureTimeStamp(dec, picture, &mp->pts, &mp->dts, (long *)&mp->flags);
    mp = dec->mp;
    dec->last_pts = mp->pts;
    dec->field_count = _fieldCounts[(int)((long)mp->flags >> 5) & 0xF];
    /* Step 2. Report the size at which it should be shown, and the centre shifts (how far the part to show is moved
       from the picture's centre, from the movie's display header). */
    dec->disp_width = picture->disp_width;
    dec->disp_height = picture->disp_height;
    dec->center_offsets[0] = picture->center_offsets[0];
    dec->center_offsets[1] = picture->center_offsets[1];
    dec->center_offsets[2] = picture->center_offsets[2];
    dec->center_offsets[3] = picture->center_offsets[3];
    dec->center_offsets[4] = picture->center_offsets[4];
    dec->center_offsets[5] = picture->center_offsets[5];
    /* Step 3. If it fits the game's memory and was really decoded, put it there: in screen colours, or as stored. Then
       mark it handed out. */
    if (_checkImageBuffer(dec, picture) && picture->decoded == 1) {
        if (dec->rgb32) {
            _cscStoreImage(dec, picture);
        } else {
            _cpr8(dec, picture);
        }
        _endPicture(dec);
    }
}


/* Hands a finished frame made of two interlaced halves to the game, as one picture. In: `dec`, the decoder; `top`,
   `bottom`, the two halves; `frameNo`, its number (not used).
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each frame of two halves while the game plays a movie (_sceMpegOutputFrame, and _flushLastPicture at the
   end); you see that frame.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/output.c _outputFieldPair
void _outputFieldPair(_sceMpegDecoder *dec, _sceMpegPicture *top, _sceMpegPicture *bottom, int frameNo) {
    _sceMpegPicture *first;
    _sceMpegPicture *second;
    int topFirst = 0;

    /* Step 1. Which half comes first in time. When the half just decoded is the bottom one, the top came first: the
       "top half first" mark (the value 64 in the movie's flags) goes into both halves' flags in step 3. */
    if (dec->picture_structure == MPEG_BOTTOM_FIELD) {
        first = top;
        second = bottom;
        topFirst = 64;
    } else {
        first = bottom;
        second = top;
    }
    /* Step 2. Time stamps for each half; each half lasts one TV field. */
    _pictureTimeStamp(dec, first, &dec->mp->pts, &dec->mp->dts, (long *)&dec->mp->flags);
    dec->last_pts = dec->mp->pts;
    dec->field_count = 1;
    _pictureTimeStamp(dec, second, &dec->mp->pts2nd, &dec->mp->dts2nd, (long *)&dec->mp->flags2nd);
    dec->last_pts = dec->mp->pts2nd;
    dec->field_count = 1;
    /* Step 3. Report the size and centre shifts (see _outputFrame) at which it should be shown, and add the "top half
       first" mark. Only four of the six shifts are copied: 0 and 3 from the first half, 1 and 4 from the second. */
    dec->disp_width = first->disp_width;
    dec->mp->flags |= topFirst;
    dec->mp->flags2nd |= topFirst;
    dec->disp_height = first->disp_height;
    dec->center_offsets[0] = first->center_offsets[0];
    dec->center_offsets[1] = second->center_offsets[1];
    dec->center_offsets[3] = first->center_offsets[3];
    dec->center_offsets[4] = second->center_offsets[4];
    /* Step 4. If it fits and both halves were decoded, put the frame in the game's memory (the two halves lie
       interleaved, so it is copied as one picture of double height) and mark it handed out. */
    if (_checkImageBuffer(dec, top) && top->decoded == 1 && bottom->decoded == 1) {
        top->mb_height *= 2;
        if (dec->rgb32) {
            _cscStoreImage(dec, top);
        } else {
            _cpr8(dec, top);
        }
        top->mb_height >>= 1;
        _endPicture(dec);
    }
}
