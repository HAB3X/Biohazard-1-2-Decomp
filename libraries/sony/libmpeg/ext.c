// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > ext.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/ext.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile int *)0x10002020)
#define IPU_CTRL_IDP_SHIFT 16
#define IPU_CTRL_AS_SHIFT 20
#define IPU_CTRL_IVF_SHIFT 21
#define IPU_CTRL_QST_SHIFT 22
#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000
#define PICTURE_START_CODE 0x100
#define SEQUENCE_HEADER_CODE 0x1b3
#define SEQUENCE_END_CODE 0x1b7
#define GROUP_START_CODE 0x1b8
#define B_TYPE 3

void _extraBitInformation(_sceMpegDecoder *dec);

void _pictureHeader(_sceMpegDecoder *dec);

void _groupOfPicturesHeader(_sceMpegDecoder *dec);

void _temporalOrder(_sceMpegDecoder *dec, int temporal_reference);

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);

void _pictureCodingExtension(_sceMpegDecoder *dec);

/* Skips forward in the movie data to the next "start code": the three-byte marker (0, 0, 1) that begins every header,
   picture and strip. In: `dec`, the decoder.
   The header readers (_sceMpegNextHeader, _extensionAndUserData) and the strip decoder (_sliceA0) call it while a film
   plays.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _nextStartCode
void _nextStartCode(_sceMpegDecoder *dec)  {
    int n;

    /* Step 1. Markers start at the beginning of a byte (every 8 places), so skip the rest of the byte the chip is
       reading: 0 to 7 places. */
    _sceMpegWaitIpuIdle(dec);
    n = -(IPU_BP & 7) & 7;
    if (n != 0) {
        _ipuFlushBits(dec, n);
    }
    /* Step 2. Step on a byte (8 bits) at a time until the next 24 bits are 0, 0, 1 (the number 1), or the game stops
       the movie. */
    while (_ipuShowBits(dec, 24) != 1 && !dec->abort) {
        _ipuFlushBits(dec, 8);
    }
}

/* Reads the short header at the start of a strip ("slice") of a movie picture: how coarsely its detail is stored, and
   some optional bits that are skipped. In: `dec`, the decoder. Out: 0.
   The header, counted in bits (single on-off places of the data): 5 bits of coarseness (a number 0 to 31); then 1 bit
   that says whether more follows. If it does: 1 bit (whether the strip holds only blocks stored whole, not used here),
   7 spare bits, and any extra bytes (_extraBitInformation).
   _sliceA0 calls it at the start of every strip of a film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _sliceHeader
int _sliceHeader(_sceMpegDecoder *dec)  {
    dec->quantiser_scale_code = _ipuGetBits(dec, 5);
    if (_ipuGetBits(dec, 1) != 0) {
        _ipuGetBits(dec, 1);  /* the "only blocks stored whole" bit */
        _ipuFlushBits(dec, 7); /* the 7 spare bits */
        _extraBitInformation(dec);
    }
    return 0;
}

/* Reads the movie's headers up to the next picture. Markers of any other kind are passed over without a word. In:
   `dec`, the decoder. Out: the next picture's kind (1 stored whole, 2 changed from before, 3 changed from before and
   after); 0 at the end of the movie; -1 when the game stopped it.
   _decodeOrSkipField calls it before every film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _sceMpegNextHeader
int _sceMpegNextHeader(_sceMpegDecoder *dec)  {
    unsigned int code;
    sceMpegCbData cb;

    for (;;) {
        /* The game stopped the movie. */
        if (dec->abort) {
            return -1;
        }
        /* Find the next marker and see what follows it. */
        _nextStartCode(dec);
        code = _ipuGetBits(dec, 32);
        switch (code) {
        /* The movie's main header: picture size, frame rate and so on. */
        case SEQUENCE_HEADER_CODE:
            _sequenceHeader(dec);
            break;
        /* The header of a group of pictures. */
        case GROUP_START_CODE:
            _groupOfPicturesHeader(dec);
            break;
        /* A picture's header: read it, and ask the game for the time stamps that belong to this picture. */
        case PICTURE_START_CODE:
            _pictureHeader(dec);
            cb.type = sceMpegCbTimeStamp;
            cb.ts.pts = -1;
            cb.ts.dts = -1;
            _sceMpegDispatchMpegCallback(dec->mp, &cb);
            dec->pts = cb.ts.pts;
            dec->dts = cb.ts.dts;
            return dec->picture_coding_type;
        /* The end-of-movie marker. */
        case SEQUENCE_END_CODE:
            return 0;
        }
    }
}

/* Reads the header at the start of one movie picture: its place in display order and its kind. (A movie stores some
   pictures whole, called I; some as changes from an earlier one, P; some as changes from both an earlier and a later
   one, B.) In: `dec`, the decoder.
   _sceMpegNextHeader calls it for every film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _pictureHeader
void _pictureHeader(_sceMpegDecoder *dec)  {
    int temporal_reference;

    /* Step 1. Its place in display order (10 bits), its kind (3 bits), and 16 bits that say how long a player should
       wait before showing it, which this decoder does not need. */
    temporal_reference = _ipuGetBits(dec, 10);
    dec->picture_coding_type = _ipuGetBits(dec, 3);
    _ipuGetBits(dec, 16); /* the waiting time, not used */
    /* Step 2. For P and B pictures: how far things may have moved from the earlier picture. For B pictures, the same
       for the later one. */
    /* This test picks kinds 2 and 3, P and B (kind 1 fails it too). */
    if ((unsigned int)(dec->picture_coding_type - 2) < 2) {
        dec->full_pel_forward_vector = _ipuGetBits(dec, 1);
        dec->forward_f_code = _ipuGetBits(dec, 3);
    }
    if (dec->picture_coding_type == B_TYPE) {
        dec->full_pel_backward_vector = _ipuGetBits(dec, 1);
        dec->backward_f_code = _ipuGetBits(dec, 3);
    }
    /* Step 3. Skip optional extras, read any extensions, and work out where the picture belongs in time. */
    _extraBitInformation(dec);
    _extensionAndUserData(dec);
    _temporalOrder(dec, temporal_reference);
}

void _extensionAndUserData(_sceMpegDecoder *dec);

/* Reads the extra header an MPEG-2 picture carries (MPEG-2 is the newer version of the movie format; MPEG-1 pictures
   have no such header). In: `dec`, the decoder.
   _extensionAndUserData calls it for every picture of a newer-format film.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _pictureCodingExtension
void _pictureCodingExtension(_sceMpegDecoder *dec)  {
    /* Step 1. Four ranges for how far things may move, sideways and up-and-down, from the earlier and the later
       picture. */
    dec->f_code[0][0] = _ipuGetBits(dec, 4);
    dec->f_code[0][1] = _ipuGetBits(dec, 4);
    dec->f_code[1][0] = _ipuGetBits(dec, 4);
    dec->f_code[1][1] = _ipuGetBits(dec, 4);
    /* Step 2. How exact the brightness levels of blocks stored whole are (a 2-bit number), passed straight to the
       movie chip's settings, which needs it to unpack them; then whether the picture is a whole frame or one
       interlaced half (each frame sent as two half-pictures, one of the odd lines, one of the even). */
    IPU_CTRL = (IPU_CTRL & ~(3 << IPU_CTRL_IDP_SHIFT)) | (_ipuGetBits(dec, 2) << IPU_CTRL_IDP_SHIFT);
    dec->picture_structure = _ipuGetBits(dec, 2);
    /* The first picture's form is kept: _decodeOrSkipField checks the second half against it. */
    if (dec->first_picture_structure == 0) {
        dec->first_picture_structure = dec->picture_structure;
    }
    /* Step 3. Which half comes first; whether every block of the frame moves and is stored as a whole frame; and
       whether blocks stored whole carry movement directions anyway (how far each block moved from the earlier
       picture), to hide damage. */
    dec->top_field_first = _ipuGetBits(dec, 1);
    dec->frame_pred_frame_dct = _ipuGetBits(dec, 1);
    dec->concealment_motion_vectors = _ipuGetBits(dec, 1);
    /* Step 4. Three more settings passed straight to the movie chip's settings: which coarseness scale to use, which
       table of codes the blocks stored whole use, and the order the block's numbers are stored in (zig-zag, a
       diagonal back-and-forth path from the top-left corner, or the other order). */
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_QST_SHIFT)) | (_ipuGetBits(dec, 1) << IPU_CTRL_QST_SHIFT);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_IVF_SHIFT)) | (_ipuGetBits(dec, 1) << IPU_CTRL_IVF_SHIFT);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_AS_SHIFT)) | (_ipuGetBits(dec, 1) << IPU_CTRL_AS_SHIFT);
    /* Step 5. Whether the first half is shown twice, and whether the frame was made from one moment in time. An
       optional group of broadcast details is skipped. */
    dec->repeat_first_field = _ipuGetBits(dec, 1);
    _ipuGetBits(dec, 1); /* chroma_420_type */
    dec->progressive_frame = _ipuGetBits(dec, 1);
    if (_ipuGetBits(dec, 1)) { /* composite_display_flag */
        _ipuGetBits(dec, 1);
        _ipuGetBits(dec, 3);
        _ipuGetBits(dec, 1);
        _ipuGetBits(dec, 7);
        _ipuGetBits(dec, 8);
    }
}

/* Skips optional extra bytes in a movie header. Before each byte one on-off place (a bit) says whether a byte follows:
   on, one follows; off, they end. In: `dec`, the decoder.
   _pictureHeader and _sliceHeader call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _extraBitInformation
void _extraBitInformation(_sceMpegDecoder *dec)  {
    while (_ipuGetBits(dec, 1) != 0) {
        _ipuFlushBits(dec, 8);
    }
}

/* Works out where a movie picture belongs in the order of showing. The movie numbers pictures from the start of each
   group, and stores some out of order; this turns the number into one that keeps rising through the whole movie. In:
   `dec`, the decoder; `temporal_reference`, the picture's number within its group.
   _pictureHeader calls it for every film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _temporalOrder
void _temporalOrder(_sceMpegDecoder *dec, int temporal_reference)  {
    int fresh = 0; /* never set in practice: see step 1 */
    int m = 0;     /* the number of the last P or I picture of the group */

    /* Step 1. For a picture that is not a B picture and not numbered 0: clear the "group just started" mark (set by
       the group's header
       until such a picture is seen) and keep its number in m. The below-zero test never passes, because the number
       is read as 10 bits (0 to 1023), so `fresh` stays 0. */
    if (dec->picture_coding_type != B_TYPE && temporal_reference != 0) {
        if (temporal_reference < 0) {
            fresh = dec->gop_started == 0;
        }
        dec->gop_started = 0;
        m = temporal_reference;
    }
    /* Step 2. The running number is the group's base plus the picture's number. The +1024 (the number of values 10
       bits hold) would correct a number that ran past 1023 and started again from 0; with `fresh` always 0 it never
       applies. */
    dec->temporal_order = dec->temporal_base + temporal_reference;
    if (fresh && m >= temporal_reference) {
        dec->temporal_order = dec->temporal_base + temporal_reference + 1024;
    }
    /* Step 3. Keep the highest number seen, as the base for the next group. */
    {
        int max = dec->temporal_max;

        if (max < dec->temporal_order)
            max = dec->temporal_order;
        dec->temporal_max = max;
    }
}

/* Reads the header of a "group of pictures": a run of movie pictures that begins with one stored whole, so playback
   can start there. In: `dec`, the decoder.
   _sceMpegNextHeader calls it at the start of each group of pictures.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _groupOfPicturesHeader
void _groupOfPicturesHeader(_sceMpegDecoder *dec)  {
    /* Step 1. A new group: its pictures are numbered on from the highest seen so far. Any request to treat the group
       as cut off from the one before (sceMpegSetBrokenLink's setting) is used up and cleared. */
    dec->set_broken_link = 0;
    dec->gop_started = 1;
    dec->temporal_base = dec->temporal_max + 1;
    /* Step 2. Skip the time code (hours, minutes, seconds, pictures). */
    _ipuGetBits(dec, 1); /* the time code, in order: a TV-timing bit, hours, minutes, a check bit, seconds, pictures */
    _ipuGetBits(dec, 5);
    _ipuGetBits(dec, 6);
    _ipuGetBits(dec, 1);
    _ipuGetBits(dec, 6);
    _ipuGetBits(dec, 6);
    /* Step 3. Read whether the group stands alone and whether an edit cut it off from the group before; then any
       extensions. */
    dec->closed_gop = _ipuGetBits(dec, 1);
    dec->broken_link = _ipuGetBits(dec, 1);
    _extensionAndUserData(dec);
}

/* The two error texts _quantMatrixExtension reports for separate colour tables. */
extern char D_0021FBA8[];

extern char D_0021FBD0[];

/* Reads new "quantiser" tables when the movie brings its own. The tables say how coarsely each detail of the picture
   was stored. In: `dec`, the decoder.
   _extensionAndUserData calls it when a film brings its own tables.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _quantMatrixExtension
void _quantMatrixExtension(_sceMpegDecoder *dec)  {
    /* A new table for pictures stored whole: the movie chip reads it straight from the data, with its "set table"
       command. */
    if ((dec->load_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_INTRA);
        _sceMpegWaitIpuIdle(dec);
    }
    /* A new table for pictures stored as changes: the same. */
    if ((dec->load_non_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_NON_INTRA);
        _sceMpegWaitIpuIdle(dec);
    }
    /* Separate tables for colour are not supported: report them. */
    if (_ipuGetBits(dec, 1) != 0) {
        _sceMpegError(dec, D_0021FBA8 /* "load_chroma_intra_quantizer_matrix == 1" */);
    }
    if (_ipuGetBits(dec, 1) != 0) {
        _sceMpegError(dec, D_0021FBD0 /* "load_chroma_non_intra_quantizer_matrix == 1" */);
    }
}

/* Reads how far the picture should be shifted on the screen (for wide pictures on a normal TV). A picture can carry
   one, two or three shifts, one for each TV field (a TV draws each frame as two half-pictures, called fields) it
   lasts. In: `dec`, the decoder.
   _extensionAndUserData calls it when a picture carries screen shifts.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _pictureDisplayExtension
void _pictureDisplayExtension(_sceMpegDecoder *dec)  {
    int i;
    int number_of_frame_center_offsets;

    /* Step 1. Work out how many shifts this picture carries from how long it is shown. A movie of whole frames
       (progressive): 1, or 2 or 3 when its first half is shown twice (3 when the top half comes first). An interlaced
       movie: 1 for a half-picture, 2 for a frame, 3 for a frame whose first half is shown twice. */
    if (dec->progressive_sequence) {
        if (dec->repeat_first_field) {
            if (dec->top_field_first)
                number_of_frame_center_offsets = 3;
            else
                number_of_frame_center_offsets = 2;
        } else
            number_of_frame_center_offsets = 1;
    } else {
        if (dec->picture_structure != MPEG_FRAME_PICTURE)
            number_of_frame_center_offsets = 1;
        else {
            if (dec->repeat_first_field)
                number_of_frame_center_offsets = 3;
            else
                number_of_frame_center_offsets = 2;
        }
    }

    /* Step 2. Read that many sideways and up-and-down shifts. */
    for (i = 0; i < number_of_frame_center_offsets; i++) {
        dec->frame_center_horizontal_offset[i] = _ipuGetBits(dec, 16);
        _ipuGetBits(dec, 1); /* a check bit, always 1 */
        dec->frame_center_vertical_offset[i] = _ipuGetBits(dec, 16);
        _ipuGetBits(dec, 1);
    }
}

/* Reads the movie's copyright details and throws them away; the decoder has no use for them. In: `dec`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _copyrightExtension
void _copyrightExtension(_sceMpegDecoder *dec)  {
    _ipuGetBits(dec, 1); /* copyright_flag */
    _ipuGetBits(dec, 8); /* copyright_identifier */
    _ipuGetBits(dec, 1); /* original_or_copy */
    _ipuGetBits(dec, 7); /* reserved */
    _ipuGetBits(dec, 1);
    _ipuGetBits(dec, 20); /* copyright_number_1 */
    _ipuGetBits(dec, 1);
    _ipuGetBits(dec, 22); /* copyright_number_2 */
    _ipuGetBits(dec, 1);
    _ipuGetBits(dec, 22); /* copyright_number_3 */
}
