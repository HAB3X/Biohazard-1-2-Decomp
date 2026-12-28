// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > effect_update_fog_flash_f1.c */
/* Effects, File 1: a flash that lights the whole room and clears its fog for a moment.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "effect.h"
#include "effect_update_fog_flash_f1_decls.h"
#include "gamedecl.h"
#include "scene.h"

/* Runs the room flash for one frame.

   What the player sees: the room brightens with a yellowish light and the fog falls away over 10 frames (a third of a
   second at 30 frames a second); over the next 90 frames (3 seconds) the light and the fog ease back to how the room
   was.
   When the game runs it: once a frame while the flash effect exists. Effect_SpawnWeaponHit makes the
   flash, with this as its every-frame update, together with effect 0x49; if one is
   running already, it is sent to step 10 instead.
   In: e, the effect. Out: nothing; it changes the room's light settings (gSceneLights), and frees itself at the end.

   The steps, by the number in e->act[0]:
        0   set up: no extra light yet; wait 6 frames (a fifth of a second)
        1   the wait
        10  start again from the brightening (no "break": step 2 follows at once)
        2   brighten for 10 frames: the extra light climbs to 60, 60, 40 (red, green, blue, out of 255) and the two fog
            distances (where the fog starts, and where it is full) move out to -10000 and 10000 game units, so no fog
            shows
        3   ease back for 90 frames; then put the room's own light setting back and free the effect

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateFogFlash(Obj250L *e) {
    FogFlashEff *fe = (FogFlashEff *)e;
    Scene *s = &gSceneLights;

    /* Remember the room's own fog distances: at the start, and again whenever something else changed them. */
    if (fe->fogNearSaved != s->fogNear || fe->fogFarSaved != s->fogFar || e->act[0] == 0) {
        fe->roomFogNear = s->fogNear;
        fe->roomFogFar = s->fogFar;
    }
    switch (e->act[0]) {
    case 0:
        e->visible = 0; /* not drawn */
        e->act[0] = 1;
        e->timer0 = 0;
        e->timer1 = 10;
        e->timer2 = 5;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        fe->cur[2] = 0.0f;
        fe->cur[1] = 0.0f;
        fe->cur[0] = 0.0f;
        s->offset0[3] = 0;
        s->offset0[2] = 0;
        s->offset0[1] = 0;
        s->offset0[0] = 0;
        break;
    case 1:
        if (--e->timer2 < 0) {
            e->act[0] = 2;
        }
        break;
    case 10:
        e->act[0] = 2;
        e->timer0 = 0;
        e->timer1 = 10;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        /* no break: the next piece runs at once, in the same frame */
    case 2:
        if (e->timer0++ < 10) {
            fe->cur[0] += fe->step[0];
            fe->cur[1] += fe->step[1];
            fe->cur[2] += fe->step[2];
            if (fe->cur[0] > 60.0f) {
                fe->cur[0] = 60.0f;
            }
            if (fe->cur[1] > 60.0f) {
                fe->cur[1] = 60.0f;
            }
            if (fe->cur[2] > 40.0f) {
                fe->cur[2] = 40.0f;
            }
            s->offset0[0] = (s32)fe->cur[0];
            s->offset0[1] = (s32)fe->cur[1];
            s->offset0[2] = (s32)fe->cur[2];
            {
                f32 t = e->timer1;
                e->timer1--;
                fe->fogStep[0] = (-10000.0f - s->fogNear) / t;
                fe->fogStep[1] = (10000.0f - s->fogFar) / t;
            }
            s->fogNear += fe->fogStep[0];
            s->fogFar += fe->fogStep[1];
            if (s->fogNear < -10000.0f) {
                s->fogNear = -10000.0f;
            }
            if (s->fogFar > 10000.0f) {
                s->fogFar = 10000.0f;
            }
        } else {
            e->act[0] = 3;
            e->timer0 = 90;
            e->timer1 = 0;
            fe->step[0] = 60.0f / 90.0f;
            fe->step[1] = 60.0f / 90.0f;
            fe->step[2] = 40.0f / 90.0f;
        }
        break;
    case 3:
        if (--e->timer0 < 0) {
            /* Put the room's own light set back. The number of the light set in use is cleared first, because
               RoomLight_SetCurrent does nothing when asked for the set already in use.
               match: this part names gSceneLights itself; through s the function is one or two instructions short. */
            u8 old = gSceneLights.lightSet;
            gSceneLights.lightSet = -1;
            RoomLight_SetCurrent(old);
            gSceneLights.offset0[0] = 0;
            gSceneLights.offset0[1] = 0;
            gSceneLights.offset0[2] = 0;
            Effect_Free(e);
            return;
        }
        /* The extra light fades in step with the frames left; the fog moves back toward the room's own distances. */
        fe->cur[0] = (f32)e->timer0 * fe->step[0];
        fe->cur[1] = (f32)e->timer0 * fe->step[1];
        fe->cur[2] = (f32)e->timer0 * fe->step[2];
        s->offset0[0] = (s32)fe->cur[0];
        s->offset0[1] = (s32)fe->cur[1];
        s->offset0[2] = (s32)fe->cur[2];
        if (s->offset0[0] < 0) {
            s->offset0[0] = 0;
        }
        if (s->offset0[1] < 0) {
            s->offset0[1] = 0;
        }
        if (s->offset0[2] < 0) {
            s->offset0[2] = 0;
        }
        {
            f32 d = 1.0f + (f32)e->timer0;
            fe->fogStep[0] = (fe->roomFogNear - s->fogNear) / d;
            fe->fogStep[1] = (fe->roomFogFar - s->fogFar) / d;
        }
        s->fogNear += fe->fogStep[0];
        s->fogFar += fe->fogStep[1];
        if (s->fogNear > fe->roomFogNear) {
            s->fogNear = fe->roomFogNear;
        }
        if (s->fogFar < fe->roomFogFar) {
            s->fogFar = fe->roomFogFar;
        }
        break;
    }
    fe->fogNearSaved = s->fogNear; /* what the fog is now, to spot a change from outside next frame */
    fe->fogFarSaved = s->fogFar;
}
