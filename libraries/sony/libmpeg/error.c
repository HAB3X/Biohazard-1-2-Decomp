// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > error.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/error.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
#include "cri/stdio_2.h"


/* The print pattern "[MPEG ERROR]%s\n": the tag, then the message, then a new line. */
extern char D_0021FDB8[];

/* Prints a movie decoding error for developers, with "[MPEG ERROR]" in front. A player never sees it.
   _sceMpegError calls it when the game set no error function.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/error.c _ErrMessage
void _ErrMessage(char *message) {
    scePrintf(D_0021FDB8 /* "[MPEG ERROR]%s\n" */, message);
}


/* Reports a movie decoding error whose message has one number in it: writes the number into the message (up to 256
   letters), then reports it as _sceMpegError does. In: `dec`, the decoder (the library's record of one playing
   movie); `format`, the message with a place for the number; `value`, the number. Out: nothing.
   The decoder calls it when a film's data is damaged (_getpic, _sliceA0, _getMacroblockAddressIncrement); a player sees
   at most a skipped picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in _sceMpegError1_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/error.c _sceMpegError1
void _sceMpegError1(_sceMpegDecoder *dec, char *format, int value) {
    char message[256];

    sprintf(message, format, value);
    _sceMpegError(dec, message);
}


/* Reports a movie decoding error. If the game gave the library a function to call on errors (sceMpegAddCallback),
   the message goes there; otherwise it is printed for developers. That needs all three: the decoder has its movie
   record, the decoder itself is there, and an error function is set. In: `dec`, the decoder; `message`.
   The decoder calls it whenever a film's data is damaged (_pictureData, _slice0, _doCSC2 and _sceMpegError1).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/error.c _sceMpegError
void _sceMpegError(_sceMpegDecoder *dec, char *message) {
    sceMpegCbDataError cbdata;

    if (dec->mp != 0 && dec != 0 && dec->callbacks[sceMpegCbError].func != 0) {
        cbdata.type = sceMpegCbError;
        cbdata.errMessage = message;
        _sceMpegDispatchMpegCallback(dec->mp, (sceMpegCbData *)&cbdata);
    } else {
        _ErrMessage(message);
    }
}
