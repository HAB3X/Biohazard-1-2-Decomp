// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _sceMpegError_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010BD90.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _dispatchMpegCallback _sceMpegDispatchMpegCallback
extern int _dispatchMpegCallback(void *o, int *id);
extern int _ErrMessage(const char *msg);

/* Reports a movie decoding error. If the game registered a function for errors, the message goes there; otherwise it
   is printed for developers. In: `o`, the decoder; `msg`, the message. Out: the result of whichever was used.
   The decoder calls it whenever a film's data is damaged (_pictureData, _slice0, _doCSC2 and _sceMpegError1).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/_sceMpegError.c _sceMpegError
int _sceMpegError(char *o, const char *msg) {
    /* The decoder's movie record sits 0x870 (2,160) bytes into the decoder, and the word 12 bytes in must be set too.
       With both, and the decoder itself, the message goes to the game's error function. */
    void *t = *(void **)(o + 0x870);
    if (t != 0 && o != 0 && *(int *)(o + 0xC) != 0) {
        int cb[2];
        cb[1] = (int)msg;
        cb[0] = 0;
        return _dispatchMpegCallback(t, cb);
    }
    return _ErrMessage(msg);
}
