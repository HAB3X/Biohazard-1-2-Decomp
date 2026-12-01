#ifndef SJX_H
#define SJX_H

#include "sf3/types.h"

#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpts.h"
#include "sf3/sj.h"

void SJX_Init();
SJX SJX_Create(SJ, void*, Sint32);
void SJX_Destroy(SJX);
void SJX_Finish();
void SJX_ExecServer();

#endif
