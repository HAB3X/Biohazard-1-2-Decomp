// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/svm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define svm_error_callback svm_err_func
#define svm_lock_callback svm_lock_func
#define svm_test_and_set_callback svm_tas_fptr
#define svm_unlock_callback svm_unlock_func
#include "sf3/common.h"

#include "sf3/cri_mw.h"
#include "sf3/private/libadxe/svm.h"

#include "sf3/stdio.h"
#include "sf3/string.h"

#if defined(TARGET_PS2)
#include "sf3/mw_stdarg.h"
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

typedef struct {
    Sint32 (*func)(void*);
    void* object;
} SVMSVRCallback;

typedef struct {
    void (*unk0)();
    Sint32 unk4;
} SVM_UNK;

extern Char8* svm_build;
extern volatile Sint32 svm_init_level;
extern volatile Sint32 svm_lock_level;
extern volatile Sint32 svm_locking_type;
extern Sint32 svm_exec_cnt[8];
extern Sint32 svm_svr_exec_flag[8];
extern Char8 svmerr_msg[128];

#if defined(TARGET_PS2)
extern Sint32 (*svm_test_and_set_callback)();
extern SVMErrorCallback svm_error_callback;
extern SVMLockCallback svm_unlock_callback;
extern SVMLockCallback svm_lock_callback;
extern SVM_UNK D_006C04E0[8];
extern SVMSVRCallback D_006C0360[8][6];

#else
extern Sint32 (*svm_test_and_set_callback)();
extern SVMErrorCallback svm_error_callback;
extern SVMLockCallback svm_unlock_callback;
extern SVMLockCallback svm_lock_callback;
extern SVM_UNK D_006C04E0[8];
extern SVMSVRCallback D_006C0360[8][6];

#endif

void svm_lock(Sint32 type);

void svm_unlock(Sint32 type);

void SVM_Lock();

void SVM_Unlock();

void SVM_LockVar();


void SVM_LockRsc();



void SVM_UnlockVar();


void SVM_UnlockRsc();




void SVM_CallErr(const Char8* format, ...);

void SVM_CallErr1(const Char8* msg);




Sint32 SVM_SetCbSvr(Sint32 index, Sint32 (*func)(void*), void* object);

void SVM_DelCbSvr(Sint32 group, Sint32 id);

void SVM_SetCbSvrId(Sint32 svtype, Sint32 id, Sint32 (*func)(void*), void* object);

void SVM_SetCbBdr(Sint32 arg0, void (*arg1)(), Sint32 arg2);


void SVM_SetCbErr(void (*func)(void*, Char8*), void* object);

void SVM_SetCbLock(void (*func)(void*), void* object);

void SVM_SetCbUnlock(void (*func)(void*), void* object);

Sint32 SVM_ExecSvrFunc(Sint32 svtype);


Sint32 SVM_ExecSvrVint();


Sint32 SVM_ExecSvrVsync();


Sint32 SVM_ExecSvrFs();

Sint32 SVM_ExecSvrMain();





// src: SF3 src/anniversary/cri/libadxe/svm.c svm_reset_variable
void svm_reset_variable() {
    Sint32 i;
    Sint32* exec_cnt_ptr;

    memset(svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
    memset(&svm_lock_callback, 0, sizeof(SVMLockCallback));
    memset(&svm_unlock_callback, 0, sizeof(SVMLockCallback));

    exec_cnt_ptr = svm_exec_cnt;

    for (i = 0; i < 6; i++) {
        *exec_cnt_ptr++ = 0;
    }

    svm_test_and_set_callback = NULL;
}

void SVM_Init();


// src: SF3 src/anniversary/cri/libadxe/svm.c SVM_Finish
void SVM_Finish() {
    svm_init_level -= 1;

    if (svm_init_level == 0) {
        svm_reset_variable();
        memset(&svm_error_callback, 0, sizeof(SVMErrorCallback));
    }
}

Sint32 SVM_TestAndSet(Sint32* mem);


// src: SF3 src/anniversary/cri/libadxe/svm.c SVM_SetCbTestAndSet
Sint32 SVM_SetCbTestAndSet(Sint32 (*callback)()) {
    if (svm_test_and_set_callback != NULL) {
        return 0;
    }

    svm_test_and_set_callback = callback;
    return 1;
}

Sint32 SVM_DelCbTestAndSet();
