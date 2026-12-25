// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > start_motion_on_unmarked_tracks_f2.c */
/* Enemy animations, File 2: starting an animation on an enemy's layers.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_motion.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

/* The start of an enemy's set of animations: byte 1 is how many layers it plays at once. */
typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

void Actor_StartMotionTrack(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);

/* Starts an animation on every layer of an enemy that is not marked to keep what it is playing.

   In: t, the enemy; motion, the animation's row in the table for this enemy type; blend, over how many frames to blend
   into it; start, the frame to start at. Out: nothing. An enemy's animation can run on several layers at once (for
   example legs and upper body); a layer's mark (byte 0xB of the layer's data, unk10[0xB]) tells this function to leave
   that layer alone. File 2's enemy motion starters call it whenever one of their steps changes animation; the
   animation's number is looked up in the enemy type's row of gEnemyMotionTables (each type's list of animations).
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).

   Games: File 2 only.
   Versions: Japanese. */
void start_motion_on_unmarked_tracks(Thing *t, s16 motion, s32 blend, f32 start) {
    s16 i;
    s16 *frame;

    /* the animation's number in the game's list */
    frame = &((ThingMotion6 *)gEnemyMotionTables[t->kind])[motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            Actor_StartMotionTrack(t, (MotionSet *)t->anims, *frame, i, start, blend);
            t->layers[i].motion = *frame;
        }
    }
}
