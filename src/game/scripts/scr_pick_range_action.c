// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scr_pick_range_action.c */
/* GAME.BIN: an enemy picking a near or far action, and the characters nobody plays standing in for NPCs.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "script_range_step.h"
#include "game_scripts_decls.h"

/* Picks enemy e's next action, three numbers from D_007093F0, by its kind, whether its target is near or far (more than
   120 game units) and a random row (0 to 15), and a random wait from D_0023B3D0 (frames, divided by the frame step).
   An empty row makes it try again later. Returns 1 when an action was picked, 0 when not.
   Name: worked out from what it does.
   How the games differ: the wait before it tries again is 180 frames in File 1 and 60 in File 2 (each divided by the
   frame step).
   Games: Both games.
   Versions: Japanese. */
s32 Scr_PickRangeAction(Enemy *e) {
    RangeActionView *v = (RangeActionView *)e;
    u8 farBand;

    if (func_006D4380(e) != 0) {
        return 0;
    }
    farBand = !(v->targetDist <= 120.0f);
    D_0023C02C = random_number(1) & 0xF;
    if (D_007093F0[v->kind][farBand][D_0023C02C][0] == 0xFF) {
        v->retryWait = VER(180, 60) / gFrameStep;
        return 0;
    }
    v->retryWait = 0;
    for (D_0023C034 = 0; D_0023C034 < 3; D_0023C034++) {
        v->act[D_0023C034] = D_007093F0[v->kind][farBand][D_0023C02C][D_0023C034];
    }
    v->act[2] = 0xFF;
    if (v->act[0] == 2 && v->act[1] == 3 && v->altGate != 0) {
        v->act[1] = 0;
    }
    v->waitFrames = D_0023B3D0[random_number(1) & 3];
    v->waitFrames = v->waitFrames / gFrameStep;
    return 1;
}

#ifdef VERSION_F2
/* File 2 keeps the list of absent characters 16 bytes further into the script state. */
#define ABSENT_CHARS (gScript.unkD8 + 0x10)
#else
#define ABSENT_CHARS gScript.unkD8
#endif

/* Lists the playable characters nobody plays (of the eight), then turns every stand-in model into one of them: NPC
   models and the model numbers in D_0048A010's 128 rows of four that are 200 and up become absent character n's
   (200 + n), and enemy sets of type 1 with variant 60 to 69 become variant 70 + n. This is how the characters you did
   not pick can appear in a scenario. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps the list 16 bytes further into the script state.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_RemapAbsentChars(void) {
    s32 j;
    s32 i;
    s32 out;
    s32 present;

    out = 0;
    for (i = 0; i < 8; i++) {
        present = 0;
        for (j = 0; j < gCharacterCount; j++) {
            if ((u8)gPlayers[j].character == i) {
                present = 1;
            }
        }
        if (present == 0) {
            ABSENT_CHARS[out] = i;
            out++;
        }
    }
    /* the stand-ins: NPCs, then D_0048A010's rows, then enemy sets */
    for (i = 0; i < 64; i++) {
        if (gNpcRecords[i].active != 0 && gNpcRecords[i].model >= 200) {
            gNpcRecords[i].model = ABSENT_CHARS[gNpcRecords[i].model - 200] + 200;
        }
    }
    for (j = 0; j < 128; j++) {
        for (i = 0; i < 4; i++) {
            if (D_0048A010[j][i].model >= 200 && D_0048A010[j][i].model != 0xFFFF) {
                D_0048A010[j][i].model = ABSENT_CHARS[D_0048A010[j][i].model - 200] + 200;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        if (gEnemySets[i].type == 1 && gEnemySets[i].variant >= 60 && gEnemySets[i].variant < 70) {
            gEnemySets[i].variant = ABSENT_CHARS[gEnemySets[i].variant - 60] + 70;
        }
    }
    return 0;
}

#undef ABSENT_CHARS
