/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DTX_H
#define DTX_H

#include "capcom/types_6.h"

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"

extern Sint32 dtx_send_sw;

void DTX_Init();
DTX DTX_Create(Sint32 id, void* eewk, void* iopwk, Sint32 wklen);
void DTX_Destroy(DTX dtx);
void DTX_SetRcvCbf(DTX dtx, RcvCbf func, void* object);
void DTX_SetSndCbf(DTX dtx, SndCbf func, void* object);
intptr_t DTX_CallUrpc(Uint32 call_id, intptr_t* snd_buf, Sint32 snd_buf_len, intptr_t* rcv_buf, Sint32 rcv_buf_len);
void DTX_Finish();
void DTX_ExecServer();

#endif
