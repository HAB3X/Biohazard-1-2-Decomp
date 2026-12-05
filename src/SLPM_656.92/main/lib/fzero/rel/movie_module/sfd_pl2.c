// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_pl2.c. */
#define fn_12_24990 SFLIB_CheckHn
#define fn_12_24A88 sfd_ReportError
#define fn_12_2D7DC SFSET_SetCond
#include "fzero/sofdec/sfd_handle.h"

/* SFD_SetAudioCh */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2AD10
int SFD_SetAudioCh(SfdHandle *handle, int channel) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000145);
    }
    fn_12_2D7DC(handle, 0x1E, channel);
    return 0;
}

/* SFD_SetVideoCh */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2ACA8
int SFD_SetVideoCh(SfdHandle *handle, int channel) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000146);
    }
    fn_12_2D7DC(handle, 0x1D, channel);
    return 0;
}
