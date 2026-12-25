// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010B690.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010B690.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _nextHeader _sceMpegNextHeader
#include "sdk/libmpeg.h"

extern void scePrintf(const char *);
extern int _sceMpegFlush(void *);
extern int _decodeOrSkip(void *, int, int);
extern char D_0021FCD8[]; /* "image buffer needs to be aligned to 64byte boundary(0x%08x)" */
extern char D_0021FD18[]; /* "Need to re-setup libipu since sceMpegGetPicture was aborted\n" */
extern char D_0021FD58[]; /* "sceMpegGetPicture is aborted\n" */

/* Decodes the movie until one picture is ready to show. This is the heart of playing a movie: the game calls it once
   for every picture it shows (through sceMpegGetPicture).
   In: `mp`, the movie. Out: 1 when a picture is ready or the movie has ended, -1 on an error.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_0010B690.c _getpic
int _getpic(sceMpeg *mp) {
    _sceMpegDecoder *p;
    int ret;
    int code;

    /* Step 1. Clear the "movie ended" mark. Refuse when the picture memory (image_buff) does not start at a whole
       multiple of 64 bytes (its low six bits, 0x3F, not all 0), or when the game stopped the last decode (abort):
       the picture decoder chip has to be set up again first. */
    ret = 0;
    code = 1;
    p = mp->sys;
    p->is_end = 0;
    if (p->image_buff & 0x3F) {
        _sceMpegError1(p, D_0021FCD8, p->image_buff);
        return -1;
    }
    if (p->abort) {
        scePrintf(D_0021FD18);
        return -1;
    }
    /* Step 2. No picture handed out yet. `stopped` is that mark: _endPicture (output.c) sets it when a picture is
       ready. */
    p->stopped = 0;
    /* Step 3. Read headers up to the next picture. For a newer (MPEG-2) movie, whose pictures can come as two
       half-pictures ("fields"), carry on to the picture whose structure is the one the movie started with, so each
       frame starts on its first half. */
    do {
        if (ret != -1) {
            do {
                code = _nextHeader(p);
                if (code < 0)
                    return -1;
                if (code == 0)
                    break;
                if (p->picture_structure == p->first_picture_structure)
                    break;
            } while (p->mpeg2 != 0);
        }
        /* Step 4. What came next? 0, the movie's end: hand out the last picture held back. 1, a whole (I) picture:
           start the three counts again and decode it (_decodeOrSkip passes over it when the game asked for none, ni).
           2, a P picture (built from the one before): decode it, or pass over it when the game asked for fewer P
           pictures per I picture (np) than have come. 3 or 4, a B picture (built from both sides) or an old-style D
           picture: the same with nb. */
        switch (code) {
        case 0:
            _sceMpegFlush(mp);
            p->is_end = 1;
            break;
        case 1:
            p->count_b = 0;
            p->count_p = 0;
            p->count_i = 0;
            ret = _decodeOrSkip(mp, 0, p->ni);
            p->count_i++;
            break;
        case 2:
            ret = _decodeOrSkip(mp, p->count_p, p->np);
            p->count_p++;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, p->count_b, p->nb);
            p->count_b++;
            break;
        }
        /* Step 5. The game stopped the movie meanwhile: give up. A picture is ready: return it. Otherwise go round
           again until the movie ends. */
        if (p->abort) {
            scePrintf(D_0021FD58);
            return -1;
        }
        if (p->stopped)
            return 1;
    } while (p->is_end == 0);
    return 1;
}
