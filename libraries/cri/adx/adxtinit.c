// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxtinit.c */
/* CRI ADX player: error functions, the vertical sync and the header of movie sound.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtinit.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA); the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "cri/adxerrs.h"
#include "cri/adxenc.h"

extern int adxt_vsync_cnt;
char adxt_enc_ibuf[1024] = {0};
char adxt_enc_obuf[64] = {0};

/* Passes an error message from the sound output on to the sound library's error function (ADXERR_CallErrFunc1), which
   hands it to the function the program registered for errors, a developer's tool; players see nothing. ADXT_Init
   registers it with the sound output when the sound library starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtinit.c adxini_rnaerr_cbfn
void adxini_rnaerr_cbfn(void *unused, char *message) {
    ADXERR_CallErrFunc1(message);
}

/* Passes an error message from the file queue (the list of files a sound player plays one after another) on to the
   sound library's error function (ADXERR_CallErrFunc1), which hands it to the function the program registered for
   errors, a developer's tool; players see nothing. ADXT_Init registers it with the file queues when the sound library
   starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtinit.c adxini_lscerr_cbfn
void adxini_lscerr_cbfn(void *unused, const char *message) {
    ADXERR_CallErrFunc1(message);
}

/* Counts a screen refresh and does one pass of the sound library's work (ADXT_ExecServer). It is for programs that do
   not run the library's own background jobs; such a program calls it once a screen refresh. No code in either game
   calls it: both run the library's own jobs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtinit.c ADXT_VsyncProc
void ADXT_VsyncProc(void) {
    adxt_vsync_cnt += 1;
    ADXT_ExecServer();
}

/* Puts an ADX header (the short part at the start of an ADX sound file that describes it) into a sound player's input
   for a movie's sound track, which arrives without one. A temporary packer (the part that turns sound into ADX) writes
   the header from the track's details into a small pipe (CRI's holder for data on its way between parts), and it is
   copied in. In: `adxt`, the sound player; `nch`, `sfreq`, `nsmpl`, the track's channels, sampling rate (sound values a
   second) and length in sound values. The movie player's sound part calls it when a movie jumps to a new place
   (SFADXT_Seek). When no header comes out, or the input has no room for it, the game freezes (an endless wait).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtinit.c ADXT_InsertHdrSfa
void ADXT_InsertHdrSfa(AdxtObj *adxt, int nch, int sfreq, int nsmpl) {
    SfdSj *in[2];
    SfdSjChunk ckIn;
    SfdSjChunk ckOut;
    SfdSj *out;
    SfdSj *dst;
    AdxEnc *enc;
    /* Step 1. Make a temporary packer with empty inputs and one output pipe. */
    ADXSJE_Init();
    out = SJRBF_Create(adxt_enc_ibuf, 1024, 0);
    in[0] = SJMEM_Create(adxt_enc_obuf, 32);
    in[1] = SJMEM_Create(adxt_enc_obuf + 32, 32);
    dst = adxt->sji;
    enc = ADXSJE_Create(2, in, out);
    /* Step 2. Give it the track's details and run it once, which writes the header. */
    ADXSJE_SetConfigSfa(enc, nch, sfreq, nsmpl);
    ADXSJE_Start(enc);
    ADXSJE_ExecServer();
    /* Step 3. Copy the header into the sound player's input. No header, or no room for it, freezes the game (an
       endless wait). */
    out->vtbl->getChunk(out, SJ_LIN_DATA, 1024, &ckIn);
    if (ckIn.len == 0) {
        for (;;) {
        }
    }
    dst->vtbl->getChunk(dst, SJ_LIN_FREE, ckIn.len, &ckOut);
    if (ckOut.len < ckIn.len) {
        for (;;) {
        }
    }
    memcpy(ckOut.data, ckIn.data, ckIn.len);
    out->vtbl->putChunk(out, SJ_LIN_FREE, &ckIn);
    dst->vtbl->putChunk(dst, SJ_LIN_DATA, &ckOut);
    /* Step 4. Free the temporary packer and its pipes. */
    ADXSJE_Stop(enc);
    ADXSJE_Destroy(enc);
    out->vtbl->destroy(out);
    in[1]->vtbl->destroy(in[1]);
    in[0]->vtbl->destroy(in[0]);
    ADXSJE_Finish();
}
