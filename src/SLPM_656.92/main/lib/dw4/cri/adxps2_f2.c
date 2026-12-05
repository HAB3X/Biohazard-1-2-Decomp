// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX PS2 callbacks. */
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

typedef struct AdxmCallback {
    void (*func)(void *arg);
    void *arg;
} AdxmCallback;

#define ADXPS2_MWIDLE_PRIO 25

void adxm_WakeupThread(int threadId);
int adxm_ResumeThread(int threadId);
int adxm_SuspendThread(int threadId);
void adxm_SleepThread(void);
int adxm_IsSetupThrdEx(void);
void adxm_call_mwidle_sleep_cb(void);
void adxm_call_vsync_frame_cb(void);

void adxm_ShutdownMwIdleThrd(void);
void adxm_ShutdownVsyncThrd(void);
void adxm_ShutdownFsThrd(void);
void adxm_ShutdownSafeThrd(void);

#define ADXM_SET_BUSY(flag) do { (flag) = 1; } while (0)

void adxm_WakeupThread(int threadId);

void adxm_SleepThread(void);

int adxm_ResumeThread(int threadId);

int adxm_SuspendThread(int threadId);

int adxm_IsSetupThrdEx(void);

void adxm_ShutdownMwIdleThrd(void);

void adxm_ShutdownVsyncThrd(void);

void adxm_ShutdownFsThrd(void);

void adxm_ShutdownSafeThrd(void);

// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(1, 0, func, object);
}

// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrIdle
void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(7, 0, func, object);
}

void adxm_call_vsync_frame_cb(void);

void adxm_call_mwidle_sleep_cb(void);
