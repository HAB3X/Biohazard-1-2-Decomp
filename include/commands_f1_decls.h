/* FILE 1 ONLY | include > commands_f1_decls.h */
#ifndef COMMANDS_F1_DECLS_H
#define COMMANDS_F1_DECLS_H

#include "common.h"

/* match: no list of what it takes, because the caller hands over a fifth number that the function does not use. */
s32 Char_FindPosePlace();
s32 read_zone_link_endpoint(u8 a, u8 *b, u8 *c, u8 *d);

#endif
