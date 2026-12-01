#ifndef ADX_BSPS_H
#define ADX_BSPS_H

#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpt.h"

Sint32 ADXB_CheckSpsd(void*);
Sint32 ADXB_DecodeHeaderSpsd(ADXB, void*, Sint32);
void ADXB_ExecOneSpsd(ADXB adxb);

#endif
