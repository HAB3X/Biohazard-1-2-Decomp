// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/ext.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "dw4/sony/libmpeg.h"

#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile int *)0x10002020)

#define IPU_CTRL_IDP_SHIFT 16
#define IPU_CTRL_AS_SHIFT 20
#define IPU_CTRL_IVF_SHIFT 21
#define IPU_CTRL_QST_SHIFT 22

#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000

#define PICTURE_START_CODE 0x100
#define USER_DATA_START_CODE 0x1b2
#define SEQUENCE_HEADER_CODE 0x1b3
#define EXTENSION_START_CODE 0x1b5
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

void _nextStartCode(_sceMpegDecoder *dec);

int _sliceHeader(_sceMpegDecoder *dec);

int _sceMpegNextHeader(_sceMpegDecoder *dec);

void _pictureHeader(_sceMpegDecoder *dec);

// src: DW4 src/sony/libmpeg/ext.c _extensionAndUserData
void _extensionAndUserData(_sceMpegDecoder *dec) {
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

    _nextStartCode(dec);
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

void _extraBitInformation(_sceMpegDecoder *dec);

void _temporalOrder(_sceMpegDecoder *dec, int temporal_reference);

void _groupOfPicturesHeader(_sceMpegDecoder *dec);

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);
