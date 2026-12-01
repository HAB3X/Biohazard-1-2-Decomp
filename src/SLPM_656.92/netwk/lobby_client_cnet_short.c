/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lobby_client_cnet_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, lobby client (cnet)). */
#include "mh1/lbnet.h"
int _cnet_Return_CallBack();
int __cnet_SetEntryFloorInfo();
int __cnet_ClearEntryFloorInfo();

void func_00559970(void);
void func_005599B0(void);
void func_0055A1B0(void);
void func_0055AAD0(void);
void func_0055AC90(void);
void func_0055C250(void);

void func_00559970(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_005599B0(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_0055A1B0(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

void func_0055AAD0(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

void func_0055AC90(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

void func_0055C250(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}
