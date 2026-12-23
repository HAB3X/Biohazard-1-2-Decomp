/* BOTH GAMES | include > geom_decls.h */
#ifndef GEOM_DECLS_H
#define GEOM_DECLS_H

#include "common.h"

/* The effect movie asked for (id in D_00320A44), to start on the next frame (D_00320A42: 1 asked, 2 started). */
extern u8 D_00320A42[];
extern u16 D_00320A44[];
extern u8 gMovieWork[0x98];
extern f32 kAngleToRadians; /* 2 pi / 65536 */
void clear_frame_callbacks(void);

#endif
