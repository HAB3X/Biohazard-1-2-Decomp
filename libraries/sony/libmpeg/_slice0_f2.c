// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _slice0_f2.c */
/* Sony's MPEG library (libmpeg): decoding one slice.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission):
   src/sony/libmpeg/mpc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libmpeg.h"

extern char D_0021FB08[];

void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _motionCompensation(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int mv_field_sel[2][2], int dmvector[2]);
int _getMacroblockAddressIncrement(_sceMpegDecoder *dec);
int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2]);
int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type);
int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector);

/* Decodes one strip ("slice") of a movie picture, block by block.
   In: `dec`, the decoder; `MBAmax`, how many blocks the picture has. Out: 0 when the picture's last block is done. 1
   after an error the next strip can recover from. 3 when the strip ended normally. 2 when the picture is spoiled. 4
   when the game stopped the movie.
   _pictureData calls it for every strip of every film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/mpc.c _slice0
int _slice0(_sceMpegDecoder *dec, int MBAmax) {
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    /* Step 1. Read the strip's header and find its first block. */
    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0) {
        return ret;
    }
    dec->error = 0;

    /* Step 2. For each block: stop at the picture's last one; wait for the movie chip to finish the block before. */
    for (;;) {
        if (MBA >= MBAmax) {
            return 0;
        }

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdec(dec)) {
            return dec->abort == 0 ? 2 : 4;
        }

        /* Step 3. Read how many blocks to move on. If the next 23 places of the data are all off (zero) where that
           should be, the strip has ended. */
        if (MBAinc == 0) {
            if (!_ipuShowBits(dec, 23) || dec->error) {
                dec->error = 0;
                return 3;
            } else {
                MBAinc = _getMacroblockAddressIncrement(dec);
                if (dec->error) {
                    dec->error = 0;
                    return 1;
                }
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
                dec->error = 0;
                return 1;
            }
        } else {
            if (!_skipMB0(dec, PMV, &motion_type, motion_vertical_field_select, &macroblock_type)) {
                dec->error = 0;
                return 2;
            }
        }

        /* Step 5. Queue the fetches from the earlier pictures that this block is built from. */
        if (!_motionCompensation(dec, MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select,
                                 dmvector)) {
            dec->error = 0;
            return 2;
        }

        /* Step 6. Build the block before this one, which has had time to arrive, and swap the two work slots. */
        if (MBA) {
            _doMC(dec, dec->mb_buffer ^ 1);
        }
        MBA++;
        dec->mb_buffer ^= 1;
        MBAinc--;
    }
}
