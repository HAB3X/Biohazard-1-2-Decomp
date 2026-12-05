// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c. */
#define fn_12_24A88 sfd_ReportError
#define fn_12_2FB54 func_00178CB0
#define fn_12_2FC18 func_00178BF8
#define fn_12_2FC40 func_00178BD8
#define fn_12_2FC68 func_00178BD0
#define fn_12_2FC70 func_00178BC8
#define fn_12_2FC78 func_00178BC0
#include "fzero/sofdec/sfd_handle.h"

typedef struct SfdFrameTime SfdFrameTime;

int fn_12_2FC78(SfdHandle *handle);
int fn_12_2FC70(SfdHandle *handle);
int fn_12_2FC68(SfdHandle *handle, int state);
int fn_12_2FC40(SfdHandle *handle, void *transfer);
int fn_12_2FC18(SfdHandle *handle, int parameter, int value);
int fn_12_2FB54(SfdHandle *handle, int parameter, int value);

/* SFVOM_Start */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC78
int fn_12_2FC78(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Stop */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC70
int fn_12_2FC70(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Pause */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC68
int fn_12_2FC68(SfdHandle *handle, int state) {
    return 0;
}

/* SFVOM_GetWrite */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC40
int fn_12_2FC40(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000701);
}

/* SFVOM_AddWrite */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC18
int fn_12_2FC18(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000701);
}

/* SFVOM_Seek */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB54
int fn_12_2FB54(SfdHandle *handle, int parameter, int value) {
    return 0;
}
