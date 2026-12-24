// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > mpeg.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/mpeg.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define D_ENABLE_SUSPEND 0x10000
#define CHCR_STR 0x100
#define IPU_CTRL_RST 0x40000000
#define SPR 0x70000000

int sceMpegReset(sceMpeg *mp);

int sceMpegClearRefBuff(sceMpeg *mp);

void _sceMpegAlalcInit(_sceMpegAlalc *alalc, char *start, int size);

void _sceMpegAlalcSetDynamic(_sceMpegAlalc *alalc);

int _getpic(sceMpeg *mp);

int _decodeOrSkip(sceMpeg *mp, int count, int limit);

int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);

int _decodeOrSkipField(sceMpeg *mp, int count, int limit);

int _sceMpegFlush(sceMpeg *mp);

void _setMpeg1(_sceMpegDecoder *dec);

void _initSpr(_sceMpegDecoder *dec);

void _clearEach(_sceMpegDecoder *dec);

/* Gets the movie decoding library ready. The game calls it once before any movie plays. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegInit
int sceMpegInit(void)  {
    /* Step 1. With interruptions off and all fast copying held, stop the two data channels to and from the movie chip. */
    int intr = DIntr();

    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | D_ENABLE_SUSPEND;
    *(volatile unsigned int *)0x1000B000 &= ~CHCR_STR;    /* D3_CHCR: IPU_FROM */
    *(volatile unsigned int *)0x1000B400 &= ~CHCR_STR;    /* D4_CHCR: IPU_TO */
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & ~D_ENABLE_SUSPEND;
    if (intr) {
        EIntr();
    }
    /* Step 2. Clear what was left to copy on both, and start the movie chip. */
    *(volatile unsigned int *)0x1000B020 = 0;             /* D3_QWC */
    *(volatile unsigned int *)0x1000B420 = 0;             /* D4_QWC */
    sceIpuInit();
    return 1;
}

/* Lays the decoder out at the start of the work area and gives the rest to its allocator. */
extern char D_0021FC90[];

/* Sets up a movie decoder in memory the game provides. The game calls it once before playing a movie.
   In: `mp`, the game's record of the movie; `work_area`, `work_area_size`, the memory. Out: 1 when ready, 0 when the
   memory is too small.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegCreate
int sceMpegCreate(sceMpeg *mp, unsigned char *work_area, int work_area_size)  {
    _sceMpegDecoder *dec;
    int size;

    /* Step 1. Clear the memory, round its start up to a 4-byte boundary, and check the decoder's own record fits. */
    memset(work_area, 0, work_area_size);
    dec = (_sceMpegDecoder *)(((unsigned int)work_area + 3) / 4 * 4);
    size = work_area_size - ((unsigned char *)dec - work_area);
    if ((unsigned int)size < sizeof(_sceMpegDecoder)) {
        _sceMpegError(dec, D_0021FC90 /* "The size of work area is too small" */);
        return 0;
    }
    /* Step 2. The rest of the memory is handed out piece by piece as the decoder needs it. */
    mp->sys = dec;
    _sceMpegAlalcInit(&dec->alalc, (char *)dec + sizeof(_sceMpegDecoder), size - sizeof(_sceMpegDecoder));

    /* Step 3. Empty the game's record: no size yet, no pictures counted, no time stamps. */
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;

    /* Step 4. Empty the decoder's settings. */
    dec->center_offsets[0] = 0;
    dec->center_offsets[1] = 0;
    dec->center_offsets[2] = 0;
    dec->center_offsets[3] = 0;
    dec->center_offsets[4] = 0;
    dec->center_offsets[5] = 0;
    dec->disp_width = 0;
    dec->disp_height = 0;
    dec->first_picture_structure = 0;
    dec->image_buff = 0;
    dec->image_width = 0;
    dec->image_height = 0;
    dec->image_size = 0;
    dec->set_broken_link = 0;
    dec->ptm_state = 0;
    dec->ptm = -1;

    /* Step 5. No event functions registered, apart from the library's own for pausing and restarting the data flow. */
    dec->callbacks[sceMpegCbError].func = 0;
    dec->callbacks[sceMpegCbNodata].func = 0;
    dec->callbacks[sceMpegCbStopDMA].func = _sceMpegDefaultStopDMA;
    dec->callbacks[sceMpegCbRestartDMA].func = _sceMpegDefaultRestartDMA;
    dec->callbacks[sceMpegCbBackground].func = 0;
    dec->callbacks[sceMpegCbTimeStamp].func = 0;
    dec->callbacks[sceMpegCbStr].func = 0;

    /* Step 6. Get a small spare area, and set the picture counts and skip settings to their defaults. Pictures come
       out in screen colours unless the game asks otherwise. */
    dec->spare_buffer = _sceMpegAlalcAlloc(dec, &dec->alalc, 2048, 8);
    dec->spare = 0;
    dec->frame_buffers[0] = 0;
    dec->frame_buffers[1] = 0;
    dec->frame_buffers[2] = 0;
    dec->has_pts_gap = 0;
    dec->pts_gap = 0;
    dec->last_pts = -1;
    dec->field_count = 0;
    dec->half_field = 0;
    dec->first_frame_no = 0;
    dec->ni = -1;
    dec->np = -1;
    dec->nb = -1;
    dec->mp = mp;
    dec->rgb32 = 1;
    /* Step 7. Set up the fast scratch memory, reset the decoder, and mark every kept picture as empty. */
    _initSpr(dec);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);

    /* Step 8. Give each of the three picture slots (whole frame, top half, bottom half) its three picture records. */
    dec->slots[0].ref_image = &dec->pictures[0];
    dec->slots[0].prev_image = &dec->pictures[1];
    dec->slots[0].image = &dec->pictures[2];
    dec->slots[1].ref_image = &dec->pictures[3];
    dec->slots[1].prev_image = &dec->pictures[4];
    dec->slots[1].image = &dec->pictures[5];
    dec->slots[2].ref_image = &dec->pictures[6];
    dec->slots[2].prev_image = &dec->pictures[7];
    dec->slots[2].image = &dec->pictures[8];
    /* Step 9. Everything handed out from here on belongs to one movie and is taken back when it ends. */
    _sceMpegAlalcSetDynamic(&dec->alalc);

    dec->temporal_max = -1;
    dec->gop_started = 0;
    dec->temporal_base = 0;
    dec->mc_work = SPR + 0x3600;
    return 1;
}

/* Ends a movie decoder. There is nothing to free, because the game owns the memory. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegDelete
int sceMpegDelete(sceMpeg *mp)  {
    return 1;
}

/* Feeds a stretch of packed movie data to the decoder. The game calls it each time the decoder says it is short of
   data. In: `mp`, the movie; `bs`, `size`, the data. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegAddBs
int sceMpegAddBs(sceMpeg *mp, unsigned char *bs, int size)  {
    /* The movie chip takes whole 16-byte units, so the size is rounded up. */
    _sendDataToIPU(mp->sys, bs, (size + 19) / 16 * 16);
    return 1;
}

/* Decodes the next movie picture into the game's memory in screen colours (32 bits for each dot). The game calls it
   once for each picture it shows. In: `mp`, the movie; `image`, where the picture goes; `image_size`, how many blocks
   fit there. Out: 1 when a picture is ready or the movie has ended, -1 on an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegGetPicture
int sceMpegGetPicture(sceMpeg *mp, unsigned int image, int image_size)  {
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->rgb32 = 1;
    dec->image_buff = image;
    dec->image_size = image_size;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

/* Decodes the next movie picture into the game's memory as it is stored: brightness and colour, 8 bits each, not yet
   turned into screen colours. In: `mp`, the movie; `image`, where it goes; `image_size`, how many blocks fit. Out: as
   sceMpegGetPicture.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegGetPictureRAW8
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int image, int image_size)  {
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->image_size = image_size;
    dec->image_buff = image;
    dec->rgb32 = 0;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

/* As sceMpegGetPictureRAW8, with the room given as a width and height in blocks. In: `mp`; `image`; `mb_width`,
   `mb_height`. Out: as sceMpegGetPicture.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegGetPictureRAW8xy
int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int image, int mb_width, int mb_height)  {
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->image_buff = image;
    dec->image_height = mb_height << 4;
    dec->image_size = mb_width * mb_height;
    dec->image_width = mb_width << 4;
    dec->rgb32 = 0;
    return _getpic(mp);
}

/* Stops the decoding in progress. The game calls it when the player skips a movie. The decoder's waits all notice the
   mark and give up. In: `mp`, the movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegGetPictureAbort
void sceMpegGetPictureAbort(sceMpeg *mp)  {
    mp->sys->abort = 1;
}

/* Sets how many pictures of each kind (I, P and B) to decode before passing the rest over; -1 is "all". A game that is
   falling behind can lower these to catch up. In: `mp`; `ni`, `np`, `nb`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegSetDecodeMode
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)  {
    _sceMpegDecoder *dec = mp->sys;

    dec->ni = ni;
    dec->np = np;
    dec->nb = nb;
}

/* Gives back the three values sceMpegSetDecodeMode set.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegGetDecodeMode
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)  {
    _sceMpegDecoder *dec = mp->sys;

    *ni = dec->ni;
    *np = dec->np;
    *nb = dec->nb;
}

/* Says whether the movie has reached its end. The game checks it after each picture. Out: 1 at the end, 0 otherwise.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegIsEnd
int sceMpegIsEnd(sceMpeg *mp)  {
    return mp->sys->is_end;
}

/* Says whether the decoder holds no earlier pictures to build on, as at the very start or after a reset. Out: 1 when
   it holds none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegIsRefBuffEmpty
int sceMpegIsRefBuffEmpty(sceMpeg *mp)  {
    return mp->sys->ref_count == 0;
}

/* Puts the decoder back to the start, ready for a new movie or a jump to another place in this one. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegReset
int sceMpegReset(sceMpeg *mp)  {
    _sceMpegDecoder *dec = mp->sys;

    /* Clear the stop mark, the end mark and the counts; forget the last time stamp; and go back to assuming the older
       MPEG-1 format until a header says otherwise. */
    dec->abort = 0;
    dec->is_end = 0;
    dec->ref_count = 0;
    dec->seq_state = 0;
    mp->frameCount = 0;
    dec->first_frame_no = 0;
    dec->last_pts = -1;
    _clearEach(dec);
    dec->frame_no = 0;
    _setMpeg1(dec);
    return 1;
}

/* Marks every picture the decoder keeps for building on as empty, so nothing is built from pictures of an earlier
   movie. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegClearRefBuff
int sceMpegClearRefBuff(sceMpeg *mp)  {
    _sceMpegDecoder *dec = mp->sys;

    if (dec->slots[0].ref_image) {
        dec->slots[0].ref_image->decoded = 0;
    }
    if (dec->slots[1].ref_image) {
        dec->slots[1].ref_image->decoded = 0;
    }
    if (dec->slots[2].ref_image) {
        dec->slots[2].ref_image->decoded = 0;
    }
    if (dec->slots[0].prev_image) {
        dec->slots[0].prev_image->decoded = 0;
    }
    if (dec->slots[1].prev_image) {
        dec->slots[1].prev_image->decoded = 0;
    }
    if (dec->slots[2].prev_image) {
        dec->slots[2].prev_image->decoded = 0;
    }
    return 1;
}

/* Registers the game's function for one kind of movie event: out of data, a picture is ready, an error and so on. In:
   `mp`; `type`, the event; `callback`, the function; `anyData`, a value handed to it. Out: the function that was
   registered before.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegAddCallback
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData)  {
    _sceMpegDecoder *dec = mp->sys;
    sceMpegCallback old = dec->callbacks[type].func;

    /* The caller's data base register is saved with it, so the function can find its data when it is called. */
    dec->callbacks[type].func = callback;
    dec->callbacks[type].data = anyData;
    dec->callbacks[type].gp = GetGp();
    return old;
}

int _sceMpegDispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata);

/* Tells the game the decoder has run out of movie data, so the game can supply more. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegDispatchMpegCbNodata
int _sceMpegDispatchMpegCbNodata(sceMpeg *mp)  {
    sceMpegCbData cbdata;

    cbdata.type = sceMpegCbNodata;
    _sceMpegDispatchMpegCallback(mp, &cbdata);
    return 1;
}

/* Sets the time one picture lasts, for movies that do not stamp their pictures with times. In: `mp`; `pts_gap`, the
   time. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegSetDefaultPtsGap
int sceMpegSetDefaultPtsGap(sceMpeg *mp, long pts_gap)  {
    _sceMpegDecoder *dec = mp->sys;

    dec->has_pts_gap = 1;
    dec->pts_gap = pts_gap;
    return 1;
}

/* Forgets the picture time set by sceMpegSetDefaultPtsGap. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegResetDefaultPtsGap
int sceMpegResetDefaultPtsGap(sceMpeg *mp)  {
    _sceMpegDecoder *dec = mp->sys;

    dec->has_pts_gap = 0;
    dec->pts_gap = 0;
    return 1;
}

/* Tells the decoder where to put finished pictures. In: `mp`; `image_buff`. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegSetImageBuff
int sceMpegSetImageBuff(sceMpeg *mp, void *image_buff)  {
    mp->sys->image_buff = (unsigned int)image_buff;
    return 1;
}

/* Gives the width at which the current picture should be shown.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegDispWidth
int sceMpegDispWidth(sceMpeg *mp)  {
    return mp->sys->disp_width;
}

/* Gives the height at which the current picture should be shown.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegDispHeight
int sceMpegDispHeight(sceMpeg *mp)  {
    return mp->sys->disp_height;
}

/* Gives the list of screen shifts read for the current picture (see _pictureDisplayExtension).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegDispCenterOffX
int *sceMpegDispCenterOffX(sceMpeg *mp)  {
    return mp->sys->center_offsets;
}

/* Gives the list of screen shifts read for the current picture. It returns the same list as sceMpegDispCenterOffX.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c sceMpegDispCenterOffY
int *sceMpegDispCenterOffY(sceMpeg *mp)  {
    return mp->sys->center_offsets;
}

/* Sets whether the next group of pictures should be treated as cut off from the one before, as after a jump in the
   movie. Out: the old setting.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegSetBrokenLink
int _sceMpegSetBrokenLink(sceMpeg *mp, int set_broken_link)  {
    _sceMpegDecoder *dec = mp->sys;
    int old = dec->set_broken_link;

    dec->set_broken_link = set_broken_link;
    return old;
}

/* Gives the decoder a time stamp to use for the next picture. In: `mp`; `ptm`, the time. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegSetPtm
int _sceMpegSetPtm(sceMpeg *mp, long ptm)  {
    _sceMpegDecoder *dec = mp->sys;

    dec->ptm = ptm;
    dec->ptm_state = 1;
    return 1;
}

/* Sets up the decoder's simple memory hand-out over a block of memory: nothing handed out yet. In: `alalc`, its
   record; `start`, `size`, the block.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegAlalcInit
void _sceMpegAlalcInit(_sceMpegAlalc *alalc, char *start, int size)  {
    alalc->size = size;
    alalc->start = start;
    alalc->cur = start;
    alalc->dynamic = start;
}

/* Marks the present point in the decoder's memory hand-out. Everything handed out after it belongs to one movie and is
   taken back by _sceMpegAlalcFree.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegAlalcSetDynamic
void _sceMpegAlalcSetDynamic(_sceMpegAlalc *alalc)  {
    alalc->dynamic = alalc->cur;
}

/* Takes back everything handed out since the mark, so the memory can be used for the next movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegAlalcFree
void _sceMpegAlalcFree(_sceMpegAlalc *alalc)  {
    alalc->cur = alalc->dynamic;
}

extern char D_0021FCB8[];

/* Hands out the next `size` bytes of the decoder's memory, starting on a multiple of `align`. Out: the memory, or 0
   with an error report when not enough is left.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegAlalcAlloc
char *_sceMpegAlalcAlloc(_sceMpegDecoder *dec, _sceMpegAlalc *alalc, int size, unsigned int align)  {
    char *p = (char *)(((unsigned int)alalc->cur + align - 1) / align * align);
    char *end = p + size;

    if (alalc->start + alalc->size >= end) {
        alalc->cur = end;
        return p;
    }
    _sceMpegError(dec, D_0021FCB8 /* "work area size is too small" */);
    return 0;
}

/* Says how many bytes of the decoder's memory are still not handed out.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegAlalcReset
int _sceMpegAlalcReset(_sceMpegAlalc *alalc)  {
    return alalc->start + alalc->size - alalc->cur;
}

int _getpic(sceMpeg *mp);

/* Deals with the next picture of a movie stored as whole frames: decodes it, or passes it over when the game asked for
   fewer pictures of its kind.
   In: `mp`, the movie; `count`, how many of this kind have been decoded in this run; `limit`, how many to decode (-1
   for all). Out: non-zero when a picture was decoded.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _decodeOrSkipFrame
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)  {
    _sceMpegDecoder *dec = mp->sys;
    int skipped = 0;
    int result;

    /* Decode: on the movie's first picture start the frame count; rotate the kept pictures; decode. */
    if (limit == -1 || count < limit) {
        if (dec->seq_state == 0) {
            mp->frameCount = 0;
            dec->seq_state = 1;
        }
        result = _updateRefImage(dec, 0);
        result = result && _decPicture(dec);
    /* Pass over: rotate the kept pictures only, and tell the game data is wanted. */
    } else {
        result = _updateRefImage(dec, 0);
        skipped = 1;
        _sceMpegDispatchMpegCbNodata(mp);
    }
    /* The game stopped the movie. */
    if (dec->abort) {
        return 0;
    }
    /* Hand out whichever picture is now due to be shown. */
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    /* For a picture that is one interlaced half, note that the other half comes next. */
    if (dec->picture_structure != MPEG_FRAME_PICTURE && !skipped) {
        dec->second_field = !dec->second_field;
    }
    /* Count the frame, once both halves are in. */
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    if (dec->second_field == 0) {
        dec->frame_no++;
        dec->ref_count++;
    }
    return result;
}

/* Deals with the next movie picture: decodes it, or passes it over when the game asked for fewer pictures of its kind.
   It picks the routine for a movie stored as whole frames or one stored as interlaced halves. In: `mp`, the movie;
   `count`, `limit`, how many of this kind have been and may be decoded.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _decodeOrSkip
int _decodeOrSkip(sceMpeg *mp, int count, int limit)  {
    if (mp->sys->picture_structure != MPEG_FRAME_PICTURE) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

/* Deals with the next picture of a movie stored as interlaced halves. The two halves of a frame always come as a pair,
   so this handles the first half, reads the second half's header, and handles that too.
   In: `mp`, the movie; `count`, how many of this kind have been decoded in this run; `limit`, how many to decode (-1
   for all). Out: 1 when the frame was decoded, 0 when not, -1 when the second half is the wrong one.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _decodeOrSkipField
int _decodeOrSkipField(sceMpeg *mp, int count, int limit)  {
    _sceMpegDecoder *dec = mp->sys;
    int decode = 0;
    int result;
    int updated;
    int second;

    /* Step 1. Decide whether to decode or pass over. On the movie's first picture start the frame count. */
    dec->second_field = 0;
    if (limit == -1 || count < limit) {
        decode = 1;
    }
    if (dec->seq_state == 0) {
        mp->frameCount = 0;
        dec->seq_state = 1;
    }
    /* Step 2. The first half: rotate the kept pictures and, if decoding, decode it. */
    if (_updateRefImage(dec, 0) && decode) {
        _decPicture(dec);
    }
    if (dec->abort) {
        return 0;
    }
    /* Step 3. Read on to the second half's header. If the movie ends here, hand out the last picture. */
    dec->second_field = 1;
    if (!_sceMpegNextHeader(dec)) {
        _sceMpegFlush(mp);
        dec->is_end = 1;
        return 0;
    }
    /* Step 4. The second half must be the other one (bottom after top, or top after bottom). */
    second = MPEG_TOP_FIELD;
    if (dec->first_picture_structure == MPEG_TOP_FIELD) {
        second = MPEG_BOTTOM_FIELD;
    }
    if (dec->picture_structure != second) {
        return -1;
    }
    /* Step 5. The second half: rotate and decode in the same way. */
    updated = 0;
    if (_updateRefImage(dec, 1)) {
        updated = 1;
    }
    result = 0;
    if (updated && decode && _decPicture(dec)) {
        result = 1;
    }
    if (dec->abort) {
        return 0;
    }
    /* Step 6. Hand out whichever frame is now due to be shown, and count the frame. */
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    dec->second_field = 0;
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    dec->frame_no++;
    dec->ref_count++;
    /* When the frame was passed over, tell the game data is wanted. */
    if (!decode) {
        _sceMpegDispatchMpegCbNodata(mp);
    }
    return result;
}

/* At the end of the movie, hands out the last picture, which was being held back. In: `mp`, the movie. Out: 1 when a
   picture was handed out, 0 when there was none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _sceMpegFlush
int _sceMpegFlush(sceMpeg *mp)  {
    _sceMpegDecoder *dec = mp->sys;
    int flushed = 0;

    if (dec->ref_count != 0 && dec->seq_state != 0) {
        _flushLastPicture(dec);
        flushed = 1;
        mp->frameCount = dec->frame_no - dec->first_frame_no;
        dec->ref_count = 0;
    }
    return flushed;
}

/* Sets the decoder and the movie chip to the older MPEG-1 format: the starting assumption until an MPEG-2 header is
   seen.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _setMpeg1
void _setMpeg1(_sceMpegDecoder *dec)  {
    dec->mpeg2 = 0;
    _ipuSetMpeg1(1);
}

extern char D_0021FD98[];

/* At the end of the movie, hands out the last picture. The decoder always holds one picture back, because a later
   picture might still be shown before it; at the end nothing more will come. In: `dec`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _flushLastPicture
void _flushLastPicture(_sceMpegDecoder *dec)  {
    int frame_no = dec->frame_no;

    /* A frame with only one of its two halves cannot be shown: report it. */
    if (dec->second_field) {
        _sceMpegError(dec, D_0021FD98 /* "the second field is missing" */);
    /* A whole frame, or a pair of halves: hand it out. */
    } else if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        _outputFrame(dec, dec->slots[0].prev_image, frame_no - 1);
    } else {
        _outputFieldPair(dec, dec->slots[1].prev_image, dec->slots[2].prev_image, frame_no - 1);
    }
    dec->second_field = 0;
}

/* Lays out the two work slots in the processor's fast scratch memory. Blocks are decoded two at a time, each in its
   own slot: one arriving while the other is built. In: `dec`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _initSpr
void _initSpr(_sceMpegDecoder *dec)  {
    unsigned int spr = SPR;

    _ipuSetMpeg1(1);
    dec->spr[0].src = spr;
    dec->spr[0].dst = spr + 0x1800;
    dec->spr[1].src = spr + 0x1B00;
    dec->spr[1].dst = spr + 0x3300;
    dec->mb_buffer = 0;
}

/* Stops everything flowing to and from the movie chip and resets the chip. Part of resetting the decoder. In: `dec`,
   the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpeg.c _clearEach
void _clearEach(_sceMpegDecoder *dec)  {
    int intr;

    /* Step 1. Any stored look-ahead is now stale. */
    dec->ipu_cmd_pending = 1;
    dec->dc_reset = 0;
    /* Step 2. With interruptions off and all fast copying held, stop the three data channels: out of the chip, into
       the chip, and into the scratch memory. */
    intr = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | D_ENABLE_SUSPEND;
    *(volatile unsigned int *)0x1000B000 = 0;             /* D3_CHCR: IPU_FROM */
    *(volatile unsigned int *)0x1000B400 = 0;             /* D4_CHCR: IPU_TO */
    *(volatile unsigned int *)0x1000D400 = 0;             /* D9_CHCR: toSPR */
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & ~D_ENABLE_SUSPEND;
    if (intr) {
        EIntr();
    }
    /* Step 3. Clear what was left to copy on each. */
    *(volatile unsigned int *)0x1000B020 = 0;             /* D3_QWC */
    *(volatile unsigned int *)0x1000B420 = 0;             /* D4_QWC */
    *(volatile unsigned int *)0x1000D420 = 0;             /* D9_QWC */
    /* Step 4. Reset the chip and wait for it. */
    *(volatile unsigned int *)0x10002010 = IPU_CTRL_RST;  /* IPU_CTRL */
    sceIpuSync(0, 0);
}
