// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010B488.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010B488.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libmpeg.h"

/* Switches the data base register ($gp: the value code uses to find its own data, see libraries/README.md) to a given
   value and returns the old one. Needed around a call from the library into the game's code. It is written in
   assembly (the processor's own instructions), because the C language has no way to change that register.
   Name: worked out from what it does, as libkernl's _sceSifCmdIntrHdlr.c names the same switch.
   Games: Both games.
   Versions: Japanese. */
static __inline__ void *SetGP(void *gp) {
    void *old;
    /* Copy $gp out, then put the new value in. */
    __asm__ volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* Puts the data base register ($gp) back to a saved value. Written in assembly for the same reason as SetGP.
   Name: worked out from what it does.
   _sceMpegDispatchMpegCallback calls it after the game's function has run.
   Games: Both games.
   Versions: Japanese. */
static __inline__ void RestoreGP(void *gp) {
    /* Put the saved value back in $gp. */
    __asm__ volatile("move $gp, %0" : : "r"(gp) : "memory");
}
/* Calls the function the game gave the library (with sceMpegAddCallback) for one kind of movie event: out of data, a
   picture is ready, an error and so on. The movie decoder calls it as each event happens while the game plays a
   movie. In: `mp`, the movie; `cbdata`, the event's record (it starts with the event's kind). Out: what the game's
   function returned; 0 when none is registered. Name: from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_0010B488.c _dispatchMpegCallback
int _sceMpegDispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata) {
    int r = 0;
    if (mp != 0) {
        _sceMpegDecoder *dec = mp->sys;
        if (dec != 0) {
            /* Look the function up by the event's kind. If there is one, call it with the game's own $gp value in
               place (saved by sceMpegAddCallback), so the game's function finds its data. */
            sceMpegCallback f = dec->callbacks[cbdata->type].func;
            if (f != 0) {
                void *save = SetGP(dec->callbacks[cbdata->type].gp);
                r = f(mp, cbdata, dec->callbacks[cbdata->type].data);
                RestoreGP(save);
            }
        }
    }
    return r;
}
