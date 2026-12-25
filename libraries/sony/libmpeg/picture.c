// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > picture.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/picture.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"

#define P_TYPE 2
#define B_TYPE 3


/* The two error texts _decPicture reports: "odd number of field pictures" and "unknown picture sutructure" (Sony's
   spelling). */
extern char D_0021FC00[];
extern char D_0021FC20[];

/* Decodes one movie picture into the right picture slot: the whole-frame slot, or the slot for the top or the bottom
   half of an interlaced frame (each frame sent as two half-pictures). In: `dec`, the decoder. Out: 1 when decoded, 0
   when the picture was given up.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture while the game plays a movie (_decodeOrSkipFrame and _decodeOrSkipField call it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/picture.c _decPicture
int _decPicture(_sceMpegDecoder *dec) {
    _sceMpegPicture *picture;
    int decoded;

    /* A whole-frame picture arriving where a second half was expected is damage: report it. */
    if (dec->picture_structure == MPEG_FRAME_PICTURE && dec->second_field) {
        _sceMpegError(dec, D_0021FC00 /* "odd number of field pictures" */);
        dec->second_field = 0;
    }
    /* Pick the slot: whole frame, top half or bottom half. */
    switch (dec->picture_structure) {
    case MPEG_FRAME_PICTURE:
        picture = dec->slots[0].decode;
        break;
    case MPEG_TOP_FIELD:
        picture = dec->slots[1].decode;
        break;
    case MPEG_BOTTOM_FIELD:
        picture = dec->slots[2].decode;
        break;
    default:
        picture = dec->slots[0].decode;
        _sceMpegError(dec, D_0021FC20 /* "unknown picture sutructure" */);
        break;
    }
    /* Decode, and mark the slot's picture as holding a real picture. */
    decoded = _pictureData(dec);
    if (decoded) {
        picture->decoded = 1;
    }
    return decoded;
}


/* Hands out whichever picture is now due to be shown. Picture kinds: an I picture is stored whole, a P picture is
   built from the one before it, a B picture from the ones before and after it. A B picture is shown at once. I and P
   pictures are held one step, so that B pictures that belong before them can go first; when a new one arrives, the
   one before it is shown.
   In: `dec`, the decoder; `count`, the number of the frame now being decoded (the one shown is the frame before it,
   so count - 1 is passed on); `output`, 0 when there is nothing to show yet.
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture while the game plays a movie (_decodeOrSkipFrame and _decodeOrSkipField call it). You see
   the picture it hands out.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/picture.c _sceMpegOutputFrame
void _sceMpegOutputFrame(_sceMpegDecoder *dec, int count, int output) {
    _sceMpegPicture *top, *bottom;

    if (output) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            _outputFrame(dec, dec->picture_coding_type == B_TYPE ? dec->slots[0].image : dec->slots[0].ref_image,
                         count - 1);
        } else {
            if (dec->picture_coding_type == B_TYPE) {
                top = dec->slots[1].image;
                bottom = dec->slots[2].image;
            } else {
                top = dec->slots[1].ref_image;
                bottom = dec->slots[2].ref_image;
            }
            _outputFieldPair(dec, top, bottom, count - 1);
        }
    }
    /* A time stamp the game handed in (marked "given") has now been used for a shown picture: mark it "used". */
    if (dec->ptm_state == 1) {
        dec->ptm_state = 2;
    }
}


/* Gets the picture slots ready for the picture about to be decoded, and says whether it can be decoded at all. A P
   picture is built on the picture before it and a B picture on the ones before and after, so those must really be
   there.
   In: `dec`, the decoder; `second`, 1 for the second half of an interlaced frame. Out: 1 when the pictures it builds
   on are there, 0 when not (the picture is then passed over).
   Name: from Sony's library names (Digimon World 4's decomp).
   Runs for each picture while the game plays a movie (_decodeOrSkipFrame and _decodeOrSkipField call it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/picture.c _updateRefImage
int _updateRefImage(_sceMpegDecoder *dec, int second) {
    _sceMpegPicture *selected;
    _sceMpegPicture *picture = 0;
    int ready = 0;
    /* How many I and P pictures must have come since a jump before the jump stops mattering: 2 frames, or 4 halves
       of interlaced frames. */
    int refs_needed = dec->picture_structure == MPEG_FRAME_PICTURE ? 2 : 4;

    /* Step 1. A B picture goes into the spare slot. After a jump in the movie (a "broken link") the picture before is
       not to be trusted: mark it empty. It can be decoded when both the picture before and the picture after are
       there. */
    if (dec->picture_coding_type == B_TYPE) {
        dec->slots[0].decode = dec->slots[0].image;
        dec->slots[1].decode = dec->slots[1].image;
        dec->slots[2].decode = dec->slots[2].image;
        /* Enough I and P pictures have come since the jump: forget it. */
        if (dec->count_i + dec->count_p >= refs_needed) {
            dec->set_broken_link = 0;
            dec->broken_link = 0;
            dec->closed_gop = 0;
        }
        if ((dec->set_broken_link || dec->broken_link) && !dec->closed_gop) {
            dec->slots[0].ref_image->decoded = 0;
            dec->slots[1].ref_image->decoded = 0;
            dec->slots[2].ref_image->decoded = 0;
        }
        dec->set_broken_link = 0;
        dec->broken_link = 0;
        /* Ready when the picture after is there and so is the picture before. A "closed" group of pictures (its B
           pictures use nothing from the group before) needs no picture before. */
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (dec->slots[0].ref_image->decoded == 1 || dec->closed_gop) {
                if (dec->slots[0].prev_image->decoded == 1) {
                    ready = 1;
                }
            }
        } else if ((dec->slots[1].ref_image->decoded == 1 && dec->slots[2].ref_image->decoded == 1) || dec->closed_gop) {
            if (dec->slots[1].prev_image->decoded == 1) {
                if (dec->slots[2].prev_image->decoded == 1) {
                    ready = 1;
                }
            }
        }
    /* Step 1, for an I or P picture: the newest kept picture becomes "the one before", and the new picture takes the
       freed slot. An I picture needs nothing; a P picture needs the one before. */
    } else {
        if (!second) {
            _sceMpegPicture *tmp;

            tmp = dec->slots[0].ref_image;
            dec->slots[0].ref_image = dec->slots[0].prev_image;
            dec->slots[0].prev_image = tmp;
            tmp = dec->slots[1].ref_image;
            dec->slots[1].ref_image = dec->slots[1].prev_image;
            dec->slots[1].prev_image = tmp;
            tmp = dec->slots[2].ref_image;
            dec->slots[2].ref_image = dec->slots[2].prev_image;
            dec->slots[2].prev_image = tmp;
        }
        dec->slots[0].decode = dec->slots[0].prev_image;
        dec->slots[1].decode = dec->slots[1].prev_image;
        dec->slots[2].decode = dec->slots[2].prev_image;
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (dec->picture_coding_type != P_TYPE || dec->slots[0].ref_image->decoded == 1) {
                ready = 1;
            }
        } else {
            selected = dec->picture_structure == MPEG_TOP_FIELD ? dec->slots[2].prev_image : dec->slots[1].prev_image;
            if (dec->picture_coding_type != P_TYPE || (second && selected->decoded == 1) ||
                (dec->slots[1].ref_image->decoded == 1 && dec->slots[2].ref_image->decoded == 1)) {
                ready = 1;
            }
        }
    }
    /* Step 2. Stamp the chosen picture record with this picture's details: time stamps, kind, field order, screen
       shifts and display size. */
    switch (dec->picture_structure) {
    case MPEG_FRAME_PICTURE:
        picture = dec->slots[0].decode;
        break;
    case MPEG_TOP_FIELD:
        picture = dec->slots[1].decode;
        break;
    case MPEG_BOTTOM_FIELD:
        picture = dec->slots[2].decode;
        break;
    }
    picture->decoded = 0;
    picture->pts = dec->pts;
    picture->dts = dec->dts;
    picture->picture_coding_type = dec->picture_coding_type;
    picture->picture_structure = dec->picture_structure;
    picture->progressive_sequence = dec->progressive_sequence;
    picture->progressive_frame = dec->progressive_frame;
    picture->top_field_first = dec->top_field_first;
    picture->repeat_first_field = dec->repeat_first_field;
    picture->center_offsets[0] = dec->frame_center_horizontal_offset[0];
    picture->center_offsets[1] = dec->frame_center_horizontal_offset[1];
    picture->center_offsets[2] = dec->frame_center_horizontal_offset[2];
    picture->center_offsets[3] = dec->frame_center_vertical_offset[0];
    picture->center_offsets[4] = dec->frame_center_vertical_offset[1];
    picture->center_offsets[5] = dec->frame_center_vertical_offset[2];
    picture->disp_width = dec->display_h_size;
    picture->disp_height = dec->display_v_size;
    return ready;
}
