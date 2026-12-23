/* BOTH GAMES | include > ave_rpc_bind_decls.h */
#ifndef AVE_RPC_BIND_DECLS_H
#define AVE_RPC_BIND_DECLS_H

#include "common.h"
#include "capcom/ave.h"
#include "capcom/sif_2.h"

int sceSifCallRpc();
extern AveWrapBuf SifRpcWork;
extern SifClientData Ave_wrap_sif;

#endif
