/* BOTH GAMES | include > sony_dnas_decls.h */
#ifndef SONY_DNAS_DECLS_H
#define SONY_DNAS_DECLS_H

#include "common.h"
#include "dnas2.h"

s32 sceDNAS2AuthInstall(void);
s32 sceDNAS2AuthNetStart(void);
s32 sceDNAS2Shutdown(void);
s32 sceDNAS2Abort(void);
s32 sceDNAS2GetStatus(DnasStatus *status);
s32 sceDNAS2SetProxy(s32 mode, const char *host, u16 port);

#endif
