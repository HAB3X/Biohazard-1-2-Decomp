/* BOTH GAMES | include > sony_libkernl_decls.h */
#ifndef SONY_LIBKERNL_DECLS_H
#define SONY_LIBKERNL_DECLS_H

#include "common.h"

int sceSifCallRpc();
s32 sceSifStopModule(s32 id, s32 len, char *args, s32 *result);
s32 sceSifUnloadModule(s32 id);

#endif
