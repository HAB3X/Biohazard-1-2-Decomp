// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2verr.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2verr.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format;
   error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v.h"

/* The MPEG-2 decoder (M2V) is the part of CRI's movie library that unpacks MPEG-2 movies. Each decoder has a record
   (M2vObj) and in it an error record (M2vErrInf): the last error number, and the game's error function to call
   with it along with a value of the game's own. An error that belongs to no decoder goes in a shared error record.
   The error numbers are CRI's (libraries/README.md): 0xFF0302.. are the decoder's "this record is not a decoder in
   use" errors, one number for each function that checks (01 m2v_Destroy, 02 m2v_SetCond, 03 M2V_SetErrFunc, 04
   M2V_GetErrInf, 0C the header reading). */

void M2VERR_InitErrInf(M2vErrInf *inf);
int m2verr_SetCodeSub(M2vErrInf *inf, int code);

extern M2vErrInf m2verrinf;


/* Clears the shared error record, the one used for an error that belongs to no decoder. m2v_Init runs it when the
   MPEG-2 decoder starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2VERR_Init
void M2VERR_Init(void) {
    M2VERR_InitErrInf(&m2verrinf);
}


/* Empties an error record: no error function, no error number. M2VERR_Init calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2VERR_InitErrInf
void M2VERR_InitErrInf(M2vErrInf *inf) {
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}



/* Sets the game's function an MPEG-2 decoder calls when it meets an error, and `obj`, a value of the game's own that is
   handed to that function. A record that is not a decoder in use is itself reported, as error 0xFF030203. The picture
   decoder reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2V_SetErrFunc (the same bytes as this function, under the donor's name)
void m2v_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj) {
    M2vErrInf *inf;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    inf = &hn->err;
    inf->func = func;
    inf->obj = obj;
}



/* Copies out an MPEG-2 decoder's error record (its last error number and error function). A record that is not a
   decoder in use is itself reported, as error 0xFF030204. The picture decoder reaches it through its hook table (filled
   by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2V_GetErrInf (the same bytes as this function, under the donor's name)
void m2v_GetErrInf(M2vObj *hn, M2vErrInf *inf) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *inf = hn->err;
}


/* Records an error number in an MPEG-2 decoder's error record, or in the shared record when no decoder is given, and
   calls that record's error function. Out: the number. Every MPEG-2 decoder function calls it on an error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2VERR_SetCode
int M2VERR_SetCode(M2vObj *hn, int code) {
    if (hn == 0) {
        m2verr_SetCodeSub(&m2verrinf, code);
    } else {
        m2verr_SetCodeSub(&hn->err, code);
    }
    return code;
}


/* Stores an error number in an error record and, when it is not 0, calls the record's error function if one is set.
   Out: what the error function gives back; 0 when there is no error or no function. M2VERR_SetCode calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c m2verr_SetCodeSub
int m2verr_SetCodeSub(M2vErrInf *inf, int code) {
    inf->code = code;
    if (code != 0) {
        /* `code` is reused to hold the function's address for the test, as the game's code does. */
        code = (int)inf->func;
        if (code != 0) {
            code = inf->func(inf->obj);
        }
    }
    return code;
}
