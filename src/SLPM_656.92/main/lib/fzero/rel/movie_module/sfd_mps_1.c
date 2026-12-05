// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#define fn_12_24A88 sfd_ReportError
#define fn_12_2500C func_0016B6E8
#define fn_12_26534 sfmpv_ExecServerSub
#define fn_12_26664 func_0016BFF0
#define fn_12_26684 func_00169DD8
#define fn_12_6DE8 MPS_Finish
#include "fzero/sofdec/mps.h"
#include "fzero/sofdec/sfd_handle.h"

int fn_12_26684(SfdHandle *handle);
int fn_12_26664(SfdHandle *handle);
int fn_12_2500C(SfdHandle *handle, int parameter, int value);

/* SFMPS_Finish */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684
int fn_12_26684(SfdHandle *handle) {
    fn_12_6DE8();
    return 0;
}

int fn_12_26534(SfdHandle *handle);

/* SFMPS_ExecServer */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664
int fn_12_26664(SfdHandle *handle) {
    return fn_12_26534(handle);
}

/* SFMPS_AddWrite */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C
int fn_12_2500C(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000D0B);
}
