/* FILE 1 ONLY | include > speech_5_f1_decls.h */
#ifndef SPEECH_5_F1_DECLS_H
#define SPEECH_5_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* A key: the value it reaches (an angle in radians, a distance, a sound) and the frame it is reached at (a negative
   frame ends the list). */
typedef struct {
    f32 value;
    s32 frame;
} MoveKey;

extern u8 D_0023AFA0[4];           /* per list of D_006EF070: the turn stays when it ends */
extern MoveKey *D_006EF070[];      /* the lists of keyed angles */
void request_bank2_sound_remapped(f32 *pos, s32 id);
#endif
