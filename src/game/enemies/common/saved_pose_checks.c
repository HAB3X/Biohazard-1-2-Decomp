/* BOTH GAMES | game > enemies > common > saved_pose_checks.c */
/* How an enemy catches up with its "saved pose": a place, a heading, and the action and step it was in there.

   Each enemy type has a check (Crow_CheckSavedPose and its like, run through the table gEnemyPoseChecks) that decides
   whether the saved pose is near enough to move to. The check also keeps the line to the place, the turn needed and,
   for some types, whether the place is more than 200 units away. A second table (gEnemySlideStarts) holds, by type, the
   function that starts the step used to move there.

   The saved pose is probably one that another player's machine sent (the dog's code moves an enemy to it over 20 frames
   and then takes its action up again: src/game/enemies/dog/dog_4.c). Nothing here reads the network, so that is a
   guess.

   Only the types with a function here are listed; each comment gives the type's place in the table.

   How the games differ: Which types are here differs between the games.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enums/enemy_type.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "crow_actions.h"


/* Puts an enemy in action 1 at a given step, from the step's beginning. */
#define ENTER_ACTION_ONE(o, step) \
    (o)->act[0] = 1;              \
    (o)->act[1] = (step);         \
    (o)->act[2] = 0;              \
    (o)->act[3] = 0

/* The crow's check (table place 5).

   In: o, the crow. Out: 1 when it has a saved pose less than 500 units away and the saved step is 8, 9, 12 or 13; 0
   when not. The line to the place and the turn needed are kept.

   Games: Both games.
   Versions: Japanese. */
s32 Crow_CheckSavedPose(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    s32 result = 0;
    f32 dist;

    if (v->hasSaved == 1) {
        u8 kind = v->savedKind;

        if (kind != 13 && kind != 12 && kind != 9 && kind != 8) {
            return 0;
        }
        Vec3_Sub(v->toTarget, v->savedPos, o->pos);
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - o->rot[1];
        if (dist >= 500.0f) {
            return 0;
        }
        result = 1;
    }
    return result;
}

#ifdef VERSION_F2
/* The gamma hunter's check (table place 23).

   In: t, the hunter. Out: 1 when it has a saved pose in action 1, steps 0 to 6, between 10 and 500 units away; 0 when
   not. The line to the place, the turn needed, and whether the place is over 200 away are kept.

   How the games differ: File 1's copy is further down: steps 0 to 7, and no lower limit of 10.

   Games: File 2 only.
   Versions: Japanese. */
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The check of enemy type 16 (not identified yet; table place 16): the same as GammaHunter_CheckSavedPose.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy16_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The check of enemy type 32 (not identified yet; table place 32): as GammaHunter_CheckSavedPose, but for steps 0 to 7,
   9, 11 to 14 and 17, and the place always counts as near.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy32_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                t->farBand = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The dog's check (table place 2; place 65 uses it too): as GammaHunter_CheckSavedPose, for steps 0 to 7.

   Games: File 2 only.
   Versions: Japanese. */
s32 Dog_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The check of enemy type 30 (src/game/enemies/type_30; table place 30): the same as Dog_CheckSavedPose.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy30_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}
#else
/* The gamma hunter's check (table place 23).

   In: t, the hunter. Out: 1 when it has a saved pose in action 1, steps 0 to 7, less than 500 units away; 0 when not.
   The line to the place, the turn needed, and whether the place is over 200 away are kept.

   How the games differ: File 2's copy is further up.

   Games: File 1 only.
   Versions: Japanese. */
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* The gamma hunter starts moving to its saved pose: action 1, step 8 (place 23 of gEnemySlideStarts).

   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_EnterStep8(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* The crow starts moving to its saved pose: action 1, step 13 (place 5 of gEnemySlideStarts).

   Games: File 1 only.
   Versions: Japanese. */
void Crow_EnterStepD(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD);
}

/* The tentacle tip's check (table place 55): as GammaHunter_CheckSavedPose, for steps 0 to 8.

   Games: File 1 only.
   Versions: Japanese. */
s32 TentacleTip_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* The tentacle tip starts moving to its saved pose: action 1, step 9 (place 55 of gEnemySlideStarts).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_EnterStep9(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 9);
}
#endif
