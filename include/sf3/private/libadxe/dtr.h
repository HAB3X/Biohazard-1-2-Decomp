#ifndef DTR_H
#define DTR_H

#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpts.h"
#include "sf3/sj.h"

DTR DTR_Create(SJ sj, SJ arg1);
void DTR_Destroy(DTR dtr);
void DTR_Start(DTR dtr);
void DTR_Stop(DTR dtr);
Sint32 DTR_GetStat(DTR dtr);
void DTR_ExecServer();

#endif
