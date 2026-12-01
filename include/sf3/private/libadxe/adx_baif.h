#ifndef ADX_BAIF_H
#define ADX_BAIF_H

#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpt.h"

Sint32 ADXB_CheckAiff(void*);
Sint32 ADXB_DecodeHeaderAiff(ADXB, void*, Sint32);
void ADXB_ExecOneAiff(ADXB adxb);

#endif
