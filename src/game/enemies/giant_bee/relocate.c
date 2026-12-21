/* BOTH GAMES | game > enemies > giant bee > relocate.c */
/* Giant bee. Disappear and return at the position chosen by the room. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "options.h"
#include "reloc_record.h"


typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;


struct Character;


