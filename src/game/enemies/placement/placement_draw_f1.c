// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > enemies > placement > placement_draw_f1.c */
/* Drawing the room's enemies, File 1.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "enemy.h"
#include "game_enemies_placement_decls.h"

extern DrawObjFull *gEnemyList;     /* the enemies in use */

s8 Zone_IsNearCamera(f32 *pos, s8 range);

/* Draws the room's enemies.

   When the game runs it: once a frame, in the drawing part of the frame (Ingame_RenderFrame).
   Out: nothing; each enemy that is in use, visible and not right up against the camera has its draw function run and
   is marked "drawn"; the others are marked "not drawn". Nothing is drawn while the camera's switch 2 is on (a
   yes/no setting of the room's camera, gWorldState.cameraSwitch).
   Zone_IsNearCamera answers 1 when the enemy is nearer the camera than its type's draw distance (unkC of its variant
   picks 20, 80, 180 or 300 game units); only an answer of 0 (not that near) lets it be drawn, so an enemy the camera
   is inside is not drawn.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_DrawAll(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = gEnemyList; o != NULL; o = o->next) {
        defs = gThingKinds[o->kind].defs;
        if (o->active != 0 && o->visible != 0 && Zone_IsNearCamera(o->pos, defs[o->form].unkC) == 0 &&
            gWorldState.cameraSwitch[2] == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}
