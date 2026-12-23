/* BOTH GAMES | include > chunk_decls.h */
#ifndef CHUNK_DECLS_H
#define CHUNK_DECLS_H

#include "common.h"
#include "system.h"

extern s32 tree_model_num;
extern LinearHeap fms; /* motion load heap */
extern u32 gMotionLoadBase; /* the motion being loaded */
extern f32 D_00239E08; /* a big number */
void plFCVSetBaseAddress(u32 base);
extern s32 D_0023BAC8; /* the biggest converted mesh part so far (bytes) */

#endif
