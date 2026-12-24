/* BOTH GAMES | game > enemies > crowd > crowd_light.c */
/* The crowd's lighting: one grey (0.6 of full red, green and blue) used for both light colours, and the direction the
   light comes from. CrowdProp_DrawSwayGroup uses them.

   Games: Both games.
   Versions: Japanese. */
#include "low_detail_zombie.h"

LowZombieQuad D_006E49C0 = { .color = { 0.6f, 0.6f, 0.6f, 0.0f } };
Vec3 D_006E49D0 = { 0.0f, 0.0f, -1.0f };
