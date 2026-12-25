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

   Each enemy is run by one console; the others get its position sent and must move their copy there without a visible
   jump. The enemy code runs it as test 0 of its enemy tests (enemy_handlers_f2.c). In: o, the Licker. Out: 1 when it
   should glide: a position has arrived for it while it does one of the movements 0 to 10 of action 1, two marks are
   clear (the Licker's bytes at 0xBBB and 0xCE3, not named yet; the same marks as File 1's), and it is more than 10 and
   less than 500 game units from that position. Otherwise 0. In File 2 the fields still have only their places as names
   (unkCDA, unkCC8 and so on); the comments give File 1's names for the same fields (online.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. File 1's test also allows movements 11 to 13 and 18 to 20. */
s32 Licker_CheckSavedPose(ActorF2 *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBBB) == 0) {
        if (FIELD(o, u8, 0xCE3) == 0) {
            /* A position has arrived for it (File 1: hasSaved), for one of the allowed movements (savedKind). */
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
                    /* Keep the way from here to the sent position (toTarget), its length, and how far the Licker
                       must turn to face the sent way (turnError: the sent facing minus its own). */
                    Vec3_Sub(o->unkCC8, o->unkCBC, o->pos);
                    d = flvecCalcLength(o->unkCC8);
                    o->unkCD8 = o->unkCD6 - o->rot[1];
                    /* Close enough already, or too far to glide (the copy jumps instead): no glide. */
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    /* Over 200 units away: mark the glide as a far one (farBand); the glide's own code reads it. */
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

/* Reaction2B_EnterStepB9: starts one of a character's movements, number 0xB9 (185) of action 1, and tells the other
   consoles. Which movement that is is not known yet, and so neither is the 2B (another number) in its name; the
   in-game tables of File 2 list it among the movement starters (game_extra_tables_f2.c).
   In: t, the character.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction2B_EnterStepB9(Thing *t) {
    /* Action 1, movement 0xB9, from its first step. */
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    /* Remember where it started, and give the movement a random number as its fourth action number
       (random_number(1): the second generator's next number, 1 to 65,362); how the movement uses it is not known
       yet. */
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)random_number(1);
    Char_SendUpdate((DrawObjFull *)t, 1);
}

/* Scr_EndIfF2: a level script's "end if" command (command number 229, 0xE5). Scripts can test a condition and skip the
   lines up to the matching "end if"; tests can sit inside tests, and each running script has a counter of how deep it
   is (gScriptIfDepth, one per script: D_00491291 holds the number of the script running now). This lowers that script's
   counter by one. Out: always 0. File 1's command raises the counter instead; File 1's skipping code still works with
   that.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_EndIfF2(void) {
    gScriptIfDepth[D_00491291[0]] -= 1;
    return 0;
}
