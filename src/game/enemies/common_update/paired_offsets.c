/* BOTH GAMES | game > enemies > common update > paired_offsets.c */
/* Where a held character is put against the enemy holding it, in game units from that enemy (or from one of its
   bones), turned the way the enemy faces.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* A leech man's catch and fall: 35 game units in front of it (held_by_leechman.c). */
Vec3 gLeechmanCatchOffset = { 0.0f, 0.0f, 35.0f };
Vec3 gLeechmanFallOffset = { 0.0f, 0.0f, 35.0f };

/* A gamma hunter's jaws: the spot on its jaw bone where the character is held, while catching and holding, standing
   and leaping (held_by_gamma_hunter.c). */
Vec3 gJawsCatchOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gJawsHoldOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gLeapingJawsCatchOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gLeapingJawsHoldOffset = { -1.7f, 13.0f, 1.5f };

/* Two places, 75 and 70 game units in front and 20 and 50 to the side, picked by act[3] (paired_grabs_f1.c). */
Vec3 D_006DD910[2] = {
    { 20.0f, 0.0f, 75.0f },
    { 50.0f, 0.0f, 70.0f },
};
