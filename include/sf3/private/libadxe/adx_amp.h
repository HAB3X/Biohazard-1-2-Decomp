#ifndef ADX_AMP_H
#define ADX_AMP_H

#include "sf3/cri_xpts.h"
#include "sf3/private/libadxe/structs.h"

void ADXAMP_Start(ADXAMP);
void ADXAMP_Destroy(ADXAMP amp);
void ADXAMP_Stop(ADXAMP amp);
void ADXAMP_SetSfreq(ADXAMP amp, Sint32 sfreq);

#endif // ADX_AMP_H
