#ifndef ADX_BAU_H
#define ADX_BAU_H

#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpt.h"

Sint32 ADXB_CheckAu(void*);
Sint32 ADXB_DecodeHeaderAu(ADXB, void*, Sint32);
void ADXB_ExecOneAu(ADXB adxb);

#endif
