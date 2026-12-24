// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec_scan3.c */
/* CRI M2V movie decoder: clearing a handle's header values, and where its user data goes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a header is the short description in front of each part of a movie (the whole movie, a group of pictures, one
   picture); user data is the movie maker's own data, stored between the headers; the MPEG-2 decoder (M2V) is the
   picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

/* Clears every header value an MPEG-2 decoder holds, ready for a new movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c M2VHDEC_InitHn
void M2VHDEC_InitHn(M2vObj *hn) {
    Mpeg2Ext *h = &hn->ext;

    memset(h, 0, 1376);
    h->rsv0 = 0;
    h->rsv1[0] = 0;
    h->rsv1[1] = 0;
    h->rsv1[2] = 0;
    h->rsv1[3] = 0;
    h->header_level = 0;
    h->rsv2 = 0;
    h->field_parity = 0;
}

/* Sets, for one level of header, the pipe that user data found there is sent to and a function to call after. In:
   `hn`, the reader; `idx`, the level; `sj`; `fn`, `obj`.
   Games: Both games.
   Versions: Japanese. */
void set_M2V_user_data_callback_unchecked(M2vObj *hn, int idx,
                                                                                            SfdSj *sj, M2vUsrDatFn fn,
                                                                                            void *obj) {
    M2vUsrSj *ent = &hn->usrsj[idx];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

/* Sets the memory that gets a copy of each picture's user data. In: `hn`, the reader; `buf`, `size`.
   Games: Both games.
   Versions: Japanese. */
void set_M2V_user_data_buffer(M2vObj *hn, char *buf, int size) {
    M2vPicUsr *usr = &hn->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}

/* Gives the memory for picture user data and how many bytes it holds now. Either place to put an answer may be left
   out.
   Games: Both games.
   Versions: Japanese. */
void get_M2V_user_data_buffer(M2vObj *hn, char **buf, int *len) {
    M2vPicUsr *usr = &hn->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (len != 0) {
        *len = usr->len;
    }
}
