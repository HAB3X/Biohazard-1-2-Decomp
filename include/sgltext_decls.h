/* BOTH GAMES | include > sgltext_decls.h */
#ifndef SGLTEXT_DECLS_H
#define SGLTEXT_DECLS_H

#include "common.h"
#include "world_state.h"
#include "options.h"
#include "sgltext.h"
#include "shared_types.h"

extern Entry358F00 gNpcIdRecords[]; /* ends with id 999 */
extern u8 *gOptionsWorkMemory[]; /* (Options) work buffer */
extern SglText *gScreenWorkMem[]; /* (Options) work memory */
extern u8 *D_003065FC[]; /* (Options) work memory */
extern u8 D_0048BF88[];
#ifdef VERSION_F2
extern SglSprite D_0083A840[];
#endif

#endif
