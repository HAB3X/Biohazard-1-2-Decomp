/* BOTH GAMES | game > enemies > common > saved_pose_checks.c */
/* How an enemy catches up with its "saved pose": a place, a heading, and the action and step it was in there.

   A saved pose is a snapshot of where an enemy should be: its place, which way it faces, and what it is doing (its
   "saved step", a step of action 1, the enemy's ordinary moving about). When the enemy is near the saved pose, it
   slides there smoothly instead of jumping.

   Each enemy type has a check (Crow_CheckSavedPose and its like) that decides whether the saved pose is near enough
   to move to. The checks are listed, one per enemy type, in the table gEnemyPoseChecks; the "table place" in each
   comment is the enemy's type number. The check also keeps the line to the place, the turn needed and, for some
   types, whether the place is more than 200 units away. A second table (gEnemySlideStarts) holds, by type, the
   function that starts the step used to move there.

   The saved pose is the one another player's machine sent (online): the game's enemy message handlers
   (enemy_handlers_f1.c, enemy_handlers_f2.c) ask these checks when such a pose arrives. What the player sees online:
   the enemy glides smoothly to where the other machine has it, instead of jumping there.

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


/* Puts an enemy in action 1 (its ordinary moving about) at a given step, from the step's beginning. */
#define ENTER_ACTION_ONE(o, step) \
    (o)->act[0] = 1;              \
    (o)->act[1] = (step);         \
    (o)->act[2] = 0;              \
    (o)->act[3] = 0

/* The crow's saved-pose check (type 5): whether the crow can slide to its saved pose. The enemy code runs it through
   gEnemyPoseChecks.

   In: o, the crow. Out: 1 when it has a saved pose less than 500 units away and the saved step is 8, 9, 12 or 13 of
   action 1 (what each crow step does: src/game/enemies/crow); 0 when not. It also keeps the line to the place and how
   far it must turn, for the slide.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Crow_CheckSavedPose(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    s32 result = 0;
    f32 dist;

    if (v->hasSaved == 1) {
        u8 kind = v->savedKind;

        if (kind != 13 && kind != 12 && kind != 9 && kind != 8) {
            return 0; /* only these steps can be caught up with */
        }
        Vec3_Sub(v->toTarget, v->savedPos, v->pos);   /* the line from the crow to the place */
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - v->yaw;          /* how far it must turn */
        if (dist >= 500.0f) {
            return 0; /* too far to slide */
        }
        result = 1;
    }
    return result;
}

#ifdef VERSION_F2
/* The gamma hunter's saved-pose check (type 23): whether the hunter can slide to its saved pose. The enemy code runs
   it through gEnemyPoseChecks.

   In: t, the hunter. Out: 1 when it has a saved pose in steps 0 to 6 of action 1, between 10 and 500 units away; 0
   when not (closer than 10 needs no slide). It also keeps the line to the place, how far it must turn, and whether
   the place is over 200 game units away (a "far" mark the slide reads).

   How the games differ: File 1's copy is further down: steps 0 to 7, and no lower limit of 10.

   Name: worked out from what it does.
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
            Vec3_Sub(t->toTarget, t->savedPos, t->pos); /* the line from the hunter to the place */
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;        /* how far it must turn */
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0; /* already there, or too far */
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0; /* near */
                } else {
                    t->farBand = 1; /* far */
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The saved-pose check of enemy type 16 (a fan's notes call type 16 the Gnew; not checked): whether it can slide to its
   saved pose. It works the same as GammaHunter_CheckSavedPose (steps 0 to 6 of action 1, 10 to 500 units away).

   Name: worked out from what it does.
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

/* The saved-pose check of enemy type 32 (a fan's notes call type 32 the elephant; not checked): whether it can slide to
   its saved pose. It works as GammaHunter_CheckSavedPose (10 to 500 units away), but for steps 0 to 7, 9, 11 to 14 and
   17 of action 1, and the place always counts as near (its "far" mark is always 0).

   Name: worked out from what it does.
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

/* The dog's saved-pose check (type 2; type 65, an enemy type not identified yet, uses it too): whether the dog can
   slide to its saved pose. It works as GammaHunter_CheckSavedPose (10 to 500 units away), for steps 0 to 7 of action 1.

   Name: worked out from what it does.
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

/* The saved-pose check of enemy type 30 (which enemy that is is not known yet; its code is in
   src/game/enemies/type_30): whether it can slide to its saved pose. It works as Dog_CheckSavedPose does, except that
   it never takes a pose of step 0 (steps 1 to 7 of action 1, 10 to 500 units away).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy30_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
            break;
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
/* The gamma hunter's saved-pose check (type 23): whether the hunter can slide to its saved pose. The enemy code runs
   it through gEnemyPoseChecks.

   In: t, the hunter. Out: 1 when it has a saved pose in steps 0 to 7 of action 1, less than 500 units away; 0 when not.
   It also keeps the line to the place, how far it must turn, and whether the place is over 200 game units away (a "far"
   mark the slide reads).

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
            Vec3_Sub(t->toTarget, t->savedPos, t->pos); /* the line from the hunter to the place */
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;        /* how far it must turn */
            if (d >= 500.0f) {
                return 0; /* too far to slide */
            }
            if (d <= 200.0f) {
                t->farBand = 0; /* near */
            } else {
                t->farBand = 1; /* far */
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* The gamma hunter starts sliding to its saved pose: it goes to step 8 of action 1, its slide step. The enemy code
   runs it through gEnemySlideStarts (type 23) once GammaHunter_CheckSavedPose says yes. The player sees it glide into
   the place the other player's machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_StartSlideToSavedPose(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* The crow starts sliding to its saved pose: it goes to step 13 of action 1, its slide step. The enemy code runs it
   through gEnemySlideStarts (type 5) once Crow_CheckSavedPose says yes. The player sees it glide into the place the
   other player's machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_StartSlideToSavedPose(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD);
}

/* The saved-pose check of the severed tentacle tip (type 55: the tip of a cut-off tentacle, which moves as an enemy of
   its own): whether it can slide to its saved pose. It works as File 1's GammaHunter_CheckSavedPose (under 500 units
   away), for steps 0 to 8 of action 1.

   Name: worked out from what it does.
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

/* The tentacle tip starts sliding to its saved pose: it goes to step 9 of action 1, its slide step. The enemy code
   runs it through gEnemySlideStarts (type 55) once TentacleTip_CheckSavedPose says yes. The player sees it glide into
   the place the other player's machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_StartSlideToSavedPose(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 9);
}
#endif
