// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > system > svm_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/svm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define svm_error_callback svm_err_func
#define svm_lock_callback svm_lock_func
#define svm_test_and_set_callback svm_tas_fptr
#define svm_unlock_callback svm_unlock_func
#include "cri/common_11.h"
#include "cri/cri_mw.h"
#include "cri/svm_2.h"
#include "cri/stdio_4.h"
#include "cri/string_5.h"
#if defined(TARGET_PS2)
#include "capcom/mw_stdarg.h"
#else
#include <stdarg.h>
#endif

typedef struct {
    void (*func)(void*);
    void* object;
} SVMLockCallback;

typedef struct {
    void (*func)(void*, Char8*);
    void* object;
} SVMErrorCallback;

extern volatile Sint32 svm_init_level;

extern Sint32 svm_exec_cnt[8];

extern Sint32 svm_svr_exec_flag[8];

#if defined(TARGET_PS2)

extern Sint32 (*svm_test_and_set_callback)();

extern SVMErrorCallback svm_error_callback;

extern SVMLockCallback svm_unlock_callback;

extern SVMLockCallback svm_lock_callback;

#else

extern Sint32 (*svm_test_and_set_callback)();

extern SVMErrorCallback svm_error_callback;

extern SVMLockCallback svm_unlock_callback;

extern SVMLockCallback svm_lock_callback;

#endif

Sint32 SVM_SetCbSvr(Sint32 index, Sint32 (*func)(void*), void* object);

void SVM_SetCbSvrId(Sint32 svtype, Sint32 id, Sint32 (*func)(void*), void* object);

void SVM_SetCbErr(void (*func)(void*, Char8*), void* object);

void SVM_SetCbLock(void (*func)(void*), void* object);

void SVM_SetCbUnlock(void (*func)(void*), void* object);

/* Clears the records of CRI's server manager (SVM: the part of CRI's sound and movie libraries that runs their
   regular jobs, in rounds, and stops two jobs changing the same data at once, with locks): the busy marks, the game's
   lock and unlock functions, the round counts and the function that claims a flag for one job.
   Only the first 6 of the 8 round counts are cleared (loop below); the counts of kinds 6 and 7 keep their values.
   The original code does this; why is not known.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name). SVM_Init calls it when CRI's libraries start,
   and SVM_Finish when the last user shuts them down.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/svm.c svm_reset_variable
void svm_reset_variable()  {
    Sint32 i;
    Sint32* exec_cnt_ptr;

    memset(svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
    memset(&svm_lock_callback, 0, sizeof(SVMLockCallback));
    memset(&svm_unlock_callback, 0, sizeof(SVMLockCallback));

    exec_cnt_ptr = svm_exec_cnt;

    /* 6 of the 8 counts (see above). */
    for (i = 0; i < 6; i++) {
        *exec_cnt_ptr++ = 0;
    }

    svm_test_and_set_callback = NULL;
}

/* Counts one user of the round-and-lock part out. When the last one leaves, its records are cleared, the error
   function included.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/svm.c SVM_Finish
void SVM_Finish()  {
    svm_init_level -= 1;

    if (svm_init_level == 0) {
        svm_reset_variable();
        memset(&svm_error_callback, 0, sizeof(SVMErrorCallback));
    }
}

/* Registers the game's own function for claiming a flag in one unbreakable step. Out: 1 when registered; 0 when one is
   already set, which is left as it is.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/svm.c SVM_SetCbTestAndSet
Sint32 SVM_SetCbTestAndSet(Sint32 (*callback)())  {
    if (svm_test_and_set_callback != NULL) {
        return 0;
    }

    svm_test_and_set_callback = callback;
    return 1;
}
