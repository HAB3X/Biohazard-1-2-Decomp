/* FILE 1 ONLY | game > player > motion events > mot_event_effect_f1.c */
/* MotEvent_Effect: Mot stands for motion. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"
#include "shot.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "vu0.h"
#include "mot_event_effect_f1_decls.h"
#include "enums/actor_type.h"
#include "enums/scenario.h"

/* MotEvent_Effect: Mot stands for motion.
   An effect event. a picks the kind:
   - 0: a contact effect (a burst where a blow meets the body) at the model's bone b, turned and moved by row c of a
     table of small offsets, and a mark on the surface (create_random_surface_mark); when one game-wide setting is on
     (gGame.unk60, not known yet), a zombie (enemy kind 1) uses bone 0x12 instead;
   - 1: status bit 0x80000000 on and the item in hand put away;
   - 2: an effect in the character's zone, at its position (Effect_SpawnInZone);
   - 3: a water splash, kind b;
   - 4: the item in hand's flight effect (Effect_StartLocalFlight);
   - 5: an effect of kind b that follows the item in hand and plays its sound;
   - 6: in scenario 35 (Below Freezing Point) only, the character's own effect b.
   What the player sees: the effect (a burst, a splash, a trail) at that moment of the animation.
   When it runs: from the motion-event lists of both games, once a frame while the animation plays.
   In: frame; o, the character; a; b; c; speed. Out: nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, u16 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    f32 pos[4];
    Mat44 m;

    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)gGame.unk60 != 0 && o->type == ACTOR_TYPE_ENEMY && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            flmatSetXYZ33(&m, D_006D5C40[(u16)c].rx, D_006D5C40[(u16)c].ry, 0.0f);
            ((f32 (*)[4])&m)[3][0] = D_006D5C40[(u16)c].ofs[0];
            ((f32 (*)[4])&m)[3][1] = D_006D5C40[(u16)c].ofs[1];
            ((f32 (*)[4])&m)[3][2] = D_006D5C40[(u16)c].ofs[2] + D_006D5C40[(u16)c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            Effect_SpawnContactByKind(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1:
            o->status |= 0x80000000;
            Player_PutAwayHandItem(o);
            break;
        case 6:
            if (gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT) {
                Effect_StartOwnerEffect(o, b);
            }
            break;
        case 3:
            Eff_SpawnWaterSplash(o, (u16)b);
            break;
        case 2:
            Effect_SpawnInZone(o->pos);
            break;
        case 4:
            if (gRoomItems[o->handItem].obj != NULL) {
                Effect_StartLocalFlight(o, gRoomItems[o->handItem].obj + 0x1C0, *(u16 *)&o->weaponKind - 1);
            }
            break;
        case 5:
            obj = gRoomItems[o->handItem].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, (u8 *)o + 0x50);
                e = (u32 *)Effect_Spawn(&m, pos, 0xFF, (u16)b, 0, 0x1A193, Effect_FollowParentAndPlaySound);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
        }
    }
}
