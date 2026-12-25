/* FILE 2 ONLY | game > enemies > placement > placement_draw_f2.c */
/* Drawing the room's enemies, File 2.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
extern DrawObjFull *gEnemyList;
s8 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, s32 alive);

/* Draws the room's enemies.

   When the game runs it: once a frame, in the drawing part of the frame (Ingame_RenderFrameF2).
   Out: nothing; each enemy that is in use, visible and not right up against the camera has its draw function run and
   is marked "drawn"; the others are marked "not drawn". Nothing is drawn while the camera's switch 2 is on (a
   yes/no setting of the room's camera, gWorldState.cameraSwitch).
   Camera_IsPointInRangeLongReach answers 1 when the enemy is nearer the camera than its type's draw distance (unkC of
   its variant picks the distance row); only an answer of 0 (not that near) lets it be drawn.
   Name: worked out from what it does.

   How the games differ: File 2's distance test also takes into account whether the enemy is alive.

   Games: File 2 only.
   Versions: Japanese. */
void Enemies_DrawAll(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = gEnemyList; o != NULL; o = o->next) {
        defs = gThingKinds[o->kind].defs;
        if (o->active != 0 && o->visible != 0
            && Camera_IsPointInRangeLongReach(o->pos, defs[o->form].unkC, o->hp > 0) == 0
            && gWorldState.cameraSwitch[2] == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}
