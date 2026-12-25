// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr.c */
/* CRI MPV movie decoder: the start codes and headers of an MPEG-1 video stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a header is the short
   description in front of each part of a movie (the whole movie, a group of pictures, one picture).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

/* Says what kind of marker is at the front of a pipe of movie data, without taking any data out. Out: the kind, 0 when
   fewer than 4 bytes are waiting. Runs while a movie plays, as the decoder reads each picture's headers
   (MPV_DecodePicAtrSj, MPV_GetPicUsr).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_GetCurDelim
int mpvhdec_GetCurDelim(SfdSj *sj) {
    SfdSjChunk ck;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    sj->vtbl->ungetChunk(sj, 1, &ck);
    if (ck.len < 4) {
        return 0;
    }
    return MPV_CheckDelim((unsigned char *)ck.data);
}

/* Reads a movie's headers up to the next picture from a block of memory, by wrapping the block in a pipe (a queue of
   data) made just for this call and thrown away after. Runs while a movie plays, when the movie decoder reads the
   headers again after a change (sfmpv_ReprocessShc). In: `buf`, the block; `used`, where to put the bytes taken.
   Out: MPV_DecodePicAtrSj's answer, or -1 when no pipe could be made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_DecodePicAtr
int MPV_DecodePicAtr(MpvHn *mpv, SfdSjChunk *buf, int *used) {
    SfdSj *sj;
    int result;

    sj = SJMEM_Create(buf->data, buf->len);
    if (sj == 0) {
        return -1;
    }
    result = MPV_DecodePicAtrSj(mpv, sj);
    *used = buf->len - sj->vtbl->getNumData(sj, 1);
    sj->vtbl->destroy(sj);
    return result;
}

/* Moves a place in a block of movie data on to the next marker. Nothing in the game calls it. In: `data`,
   `remaining`, `offset`: the place, the bytes left, and a count of the bytes passed so far; all three are moved on by
   the bytes skipped. Out: the marker's kind; 0 when there is none, with the place moved to the block's end.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPVHDEC_GoNextDelim
int MPVHDEC_GoNextDelim(char **data, int *remaining, int *offset) {
    char *found;
    int skip;
    int kind;

    found = MPV_SearchDelim(*data, *remaining, -1);
    kind = 0;
    if (found == 0) {
        skip = *remaining;
    } else {
        kind = MPV_CheckDelim((unsigned char *)found);
        skip = found - *data;
    }
    *remaining -= skip;
    *data += skip;
    *offset += skip;
    return kind;
}

/* Uses up the data in a pipe of movie data as far as the next marker. Runs while a movie plays, as the decoder steps
   from one header to the next. Out: the marker's kind, or 0 when the data ran out.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_GoNextDelimSj
int MPV_GoNextDelimSj(SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk rest;
    char *p;
    int kind;

    for (;;) {
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        /* Fewer than 4 bytes waiting: put them back and stop. */
        if (ck.len < 4) {
            sj->vtbl->ungetChunk(sj, 1, &ck);
            kind = 0;
            break;
        }
        p = MPV_SearchDelim(ck.data, ck.len, -1);
        /* No marker in this stretch: use it all up but the last 3 bytes, which might be the start of a marker. */
        if (p == 0) {
            SJ_SplitChunk(&ck, ck.len - 3, &ck, &rest);
            sj->vtbl->putChunk(sj, 0, &ck);
            sj->vtbl->ungetChunk(sj, 1, &rest);
        /* A marker: use up the data before it, leave the marker at the front, and report its kind. */
        } else {
            kind = MPV_CheckDelim((unsigned char *)p);
            SJ_SplitChunk(&ck, p - ck.data, &ck, &rest);
            sj->vtbl->putChunk(sj, 0, &ck);
            sj->vtbl->ungetChunk(sj, 1, &rest);
            break;
        }
    }
    return kind;
}

/* Moves up to `n` bytes from one side of a pipe to the other. A pipe keeps two lists: line 1, the data waiting to be
   read, and line 0, the free room waiting to be filled. Taking bytes off line 1 and putting them on line 0 throws
   that data away (it has been used); the other way round hands room back as data. Runs while a movie plays, when the
   decoder skips data it does not need. In: `sj`, the pipe; `id`, the line taken from. Out: how many bytes moved.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_MoveChunk
int MPV_MoveChunk(SfdSj *sj, int id, int n) {
    SfdSjChunk ck;
    int other = id == 0;

    sj->vtbl->getChunk(sj, id, n, &ck);
    sj->vtbl->putChunk(sj, other, &ck);
    return ck.len;
}
