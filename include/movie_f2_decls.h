/* FILE 2 ONLY | include > movie_f2_decls.h */
#ifndef MOVIE_F2_DECLS_H
#define MOVIE_F2_DECLS_H

#include "common.h"
#include "cri.h"

extern char D_0035F720[], D_0035F890[], D_0035F8A0[], D_0035F8B0[], D_0035F8E0[];
extern char D_0035F900[], D_0035BC38[], D_0035F730[];
extern char D_0035F860[], D_0035F878[], D_0035F880[];
typedef struct {
    MwPly *ply;
    u8 unk4[0x91 - 4];
    u8 unk91;
    u8 unk92[0x98 - 0x92];
} Movie;
extern Movie gMovieWork;
extern Movie *gMovie; /* the player in use */

#endif
