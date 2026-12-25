// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_1.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The function below compiles to the same bytes as Outbreak's and has the game's own name.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/sj_err.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

extern char D_0021F6E8[]; /* "SJRBF Error" */


/* The error function every ring pipe starts with (SJRBF_Create, sj_rbf.c). A pipe is CRI's way of passing data from
   one part to the next, such as from the disc reader to the sound decoder; a ring pipe keeps its data in memory used
   in a circle. When a ring pipe goes wrong, this reports "SJRBF Error" through the pipe library's error path
   (SJERR_CallErr), whatever the error number `ecode` is. In: `obj`, the pipe; `ecode`, the error number.
   Name: CRI's, from Monster Hunter's symbol list. A ring pipe calls it on an error; no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Error (the same bytes as this function, under the donor's name)
void SJRBF_Error(void* obj, Sint32 ecode)  {
    SJERR_CallErr(D_0021F6E8);
}
