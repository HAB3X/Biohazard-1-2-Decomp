// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_35_idle_f2.c */
/* File 2's enemy type 35: waiting. */

#include "common.h"
#include "enemy_type_35_idle_f2.h"

/* Waits with a second motion that comes and goes over the first, with a sound now and then, and grabs a target that
   comes near on its left.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy35_StepIdle(ActorF2 *o) {
    FiveFrames start = D_00717EE0;
    EightMotions ids = D_00717F00;
    FourMotions first = D_00249768;
    ActorF2 *who = o->target;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Char_StartMotionOnTrack((DrawObjFull *)o, first.v[o->unk4], 0, 0, start.v[o->unk4]);
        Char_StartMotionOnTrack((DrawObjFull *)o, ids.v[random_number(1) & 7], 0, 1, 0.0f);
        o->unkC55 = 0;
        o->unkC5C = D_002492DC;
        o->timer1 = 60 / gFrameStep;
        o->timer0 = random_number(1) % 120 + 60;
        Actor_BlendTracks((DrawObjFull *)o, 0, 1.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        if (--o->timer1 < 0) {
            if (Enemy_PickTarget(o, 250) != 0 && o->targetAngle > 0x2000 && o->targetAngle < 0x6000 &&
                Npc_MayInteractWith((Thing *)o, (DrawObjFull *)who, 0x10000, 8, 180.0f) != 0) {
                Enemy_SetAction(o, 2, 0);
            }
        }
        Actor_AdvanceTrackAndEvaluate((DrawObjFull *)o, 0, 1.0f, 0);
        if (Actor_AdvanceTrackAndEvaluate((DrawObjFull *)o, 0, 1.0f, 1)) {
            Char_StartMotionOnTrack((DrawObjFull *)o, ids.v[random_number(1) & 7], 0, 1, 0.0f);
            Actor_BlendTracks((DrawObjFull *)o, 0, o->unkC5C, 1.0f - o->unkC5C);
        } else {
            if (o->unkC55 == 0) {
                o->unkC5C -= D_00249294;
            } else {
                o->unkC5C += D_00249294;
            }
            if (!(o->unkC5C <= 1.0f)) {
                o->unkC55 = 0;
            } else if (o->unkC5C < 0.0f) {
                o->unkC55 = 1;
            }
            if (--o->timer0 <= 0) {
                request_spatial_actor_sound_bank12(o, random_number(1) & 1, 0);
                o->timer0 = random_number(1) % 120 + 60;
            }
            Actor_BlendTracks((DrawObjFull *)o, 0, o->unkC5C, 1.0f - o->unkC5C);
        }
        break;
    }
}
