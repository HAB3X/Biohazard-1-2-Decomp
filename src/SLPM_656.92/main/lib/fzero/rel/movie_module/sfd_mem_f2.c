// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c. */
#define fn_12_24A88 sfd_ReportError
#define fn_12_24D78 func_00169CA8
#define fn_12_24D80 func_00169C88
#define fn_12_24E28 func_00169C18
#define fn_12_24E30 func_00169C10
#define fn_12_24E38 func_00169C08
#define fn_12_24E40 func_00169C00
#define fn_12_24E48 func_00169BF8
#include "fzero/sofdec/sfd_handle.h"

int fn_12_24E48(SfdHandle *handle);
int fn_12_24E40(SfdHandle *handle);
int fn_12_24E38(SfdHandle *handle);
int fn_12_24E30(SfdHandle *handle);
int fn_12_24E28(SfdHandle *handle, int state);
int fn_12_24D80(SfdHandle *handle, int parameter, int value);
int fn_12_24D78(SfdHandle *handle, int parameter, int value);

/* SFMEM_Destroy */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E48
int fn_12_24E48(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Standby */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E40
int fn_12_24E40(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Start */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E38
int fn_12_24E38(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Stop */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E30
int fn_12_24E30(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Pause */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E28
int fn_12_24E28(SfdHandle *handle, int state) {
    return 0;
}

/* SFMEM_AddRead */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D80
int fn_12_24D80(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000501);
}

/* SFMEM_Seek */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D78
int fn_12_24D78(SfdHandle *handle, int parameter, int value) {
    return 0;
}
