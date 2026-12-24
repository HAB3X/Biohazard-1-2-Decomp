/* FILE 2 ONLY | online > game session > keeping players in step > online_f2.c */
/* Online, File 2 only: the licker's saved-pose check (Licker_CheckSavedPose, slot 0 of the per-type table), the
   reaction 0x2B step 0xB9 (Reaction2B_EnterStepB9) and the script command 0xE5, end if (Scr_EndIfF2).
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "thing.h"
#include "object.h"
#include "zonerec.h"
#include "vu0.h"
#include "enemy_update.h"
#include "shared_decls.h"
#include "player_movement.h"
#include "online_f2_decls.h"

s32 random_number(s32 n);


/* Licker_CheckSavedPose: online, decides whether a Licker (the wall-crawling enemy) on this console should glide to
   where another console says it is.

   Each enemy is run by one console; the others get its position sent and must move their copy there without a
   visible jump. In: o, the Licker. Out: 1 when it should glide: it has a position waiting (in action 1, step 0 to
   10), is not held back by two marks (bytes 0xBBB and 0xCE3), and is more than 10 and less than 500 units from that
   position. It also keeps the way to go, how far to turn, and whether the distance is over 200 (a faster glide).
   Otherwise 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 Licker_CheckSavedPose(ActorF2 *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBBB) == 0) {
        if (FIELD(o, u8, 0xCE3) == 0) {
            if (o->unkCDA[0] == 1) {
                switch (o->unkCDA[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    Vec3_Sub(o->unkCC8, o->unkCBC, o->pos);
                    d = flvecCalcLength(o->unkCC8);
                    o->unkCD8 = o->unkCD6 - o->rot[1];
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        o->unkCE2 = 0;
                    } else {
                        o->unkCE2 = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Reaction2B_EnterStepB9: puts a character into step 0xB9 of its "action 1" (which movement that is has not been
   worked out), remembers where it started, picks one of the step's variants at random, and tells the other consoles.
   In: t, the character.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction2B_EnterStepB9(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)random_number(1);
    Char_SendUpdate((DrawObjFull *)t, 1);
}

/* Scr_EndIfF2: a level script's "end if" command (number 0xE5). Scripts can test a condition and skip the lines up
   to the matching "end if"; tests can sit inside tests, and a counter keeps track of how deep. This lowers the
   counter by one. Out: always 0.
   Games: File 2 only.
   Versions: Japanese. File 1's command raises the counter instead, which its skipping code puts up with. */
s32 Scr_EndIfF2(void) {
    gScriptIfDepth[D_00491291[0]] -= 1;
    return 0;
}
