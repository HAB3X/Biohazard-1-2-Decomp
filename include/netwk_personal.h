/* BOTH GAMES | include > netwk_personal.h */
#ifndef NETWK_PERSONAL_H
#define NETWK_PERSONAL_H
/* NETWK.BIN: the player's personal data as the server keeps it (D_008B59E0), and the copy the personal data
 * screen takes before it runs (D_0064A810). */
#include "common.h"

typedef struct {
    u128 q[0x1D];
} NetPersonalData;
extern NetPersonalData D_008B59E0, D_0064A810;

#endif
