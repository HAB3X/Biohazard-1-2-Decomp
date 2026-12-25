// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > ext_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/ext.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#define USER_DATA_START_CODE 0x1b2
#define EXTENSION_START_CODE 0x1b5

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);

void _pictureCodingExtension(_sceMpegDecoder *dec);

void _nextStartCode(_sceMpegDecoder *dec);

/* Reads the optional parts that can follow any movie header. Each "extension" names its kind with a number, and the
   matching reader is called; "user data" is skipped. In: `dec`, the decoder.
   The header readers (_sequenceHeader, _groupOfPicturesHeader, _pictureHeader) call it after each header while a film
   plays.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/ext.c _extensionAndUserData
void _extensionAndUserData(_sceMpegDecoder *dec)  {
    /* The reader for each kind of extension, by its number. Unknown and unsupported kinds report an error. */
    void (*extension[11])(_sceMpegDecoder *dec) = {
        _unknownExtension,
        _sequenceExtension,
        _sequenceDisplayExtension,
        _quantMatrixExtension,
        _copyrightExtension,
        _sequenceScalableExtension,
        _unknownExtension,
        _pictureDisplayExtension,
        _pictureCodingExtension,
        _pictureSpatialScalableExtension,
        _pictureTemporalScalableExtension,
    };
    unsigned int code;
    unsigned int id;

    /* Step 1. Find the next marker. */
    _nextStartCode(dec);
    /* Step 2. While the marker is an extension's (the four bytes 0, 0, 1, 0xB5) or user data's (0, 0, 1, 0xB2): for
       an extension, read its kind (a number 0 to 15) and call its reader from the list
       above, where any kind above 10 goes to entry 0, the reader for unknown kinds; user data is passed over. Then
       move to the next marker. */
    while ((code = _ipuShowBits(dec, 32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
        if (code == EXTENSION_START_CODE) {
            _ipuFlushBits(dec, 32);
            id = _ipuGetBits(dec, 4);
            id = id > 10 ? 0 : id;
            extension[id](dec);
            _nextStartCode(dec);
        } else {
            _ipuFlushBits(dec, 32);
            _nextStartCode(dec);
        }
    }
}

void _pictureCodingExtension(_sceMpegDecoder *dec);

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);
