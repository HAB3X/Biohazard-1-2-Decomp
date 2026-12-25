// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > player > player_22_f2.c */
/* File 2: the room script op that tests a player, two monster motion starters, a monster's reset, and two monster
   tests (head for the next door; notice a target behind). Distances are in game units, angles 0x10000 to a full turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "caterpillar_init_f1.h"
#include "shared_decls.h"
#include "game_player_f2_decls.h"
#include "player_22_f2_decls.h"

#define CUR (*(u8 *)0x491291) /* the script running now (gScript.cur in scripts.c) */

s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* File 2's room script op 0x156: an if that asks one question about one player, as File 1's Scr_IfPlayerTest
   (scripts.c). Runs when a room's script reaches the op; the script then reads on from the if or skips to its else or
   endif. args[0] picks the player (0 by number args[1], 4 is ours; 1 by character args[1]); args[2] is the question,
   args[3] the value it uses; the if passes when the answer is args[4] (1 yes, 0 no). Out: 0 when it passes; 2 when it
   fails (it has skipped to the else or endif).
   How the games differ: File 2 adds question 8 (in the game and D_003065B2 is args[3]; when that fails it asks question
   4 instead: in the game and in room args[3]); question 6 reads status bit 0x40 offline where File 1 reads 0x20.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfPlayerTestF2(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    gScriptIfDepth[CUR]++;
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = gGame.playerNo;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
            if (key == gPlayers[i].character) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&gCharacterCount) {
        p = &gPlayers[idx];
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->character)) {
                    hit = 1;
                }
            } else if (p->character == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->motionGroup == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_session_offline() == 1) {
                if (p->status & 0x40) {
                    hit = 1;
                }
            } else if (p->status & 0x100) {
                hit = 1;
            }
            break;
        case 8:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && D_003065B2[0] == val) {
                hit = 1;
                break;
            }
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->room == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == gWorldState.flagOwner[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->status & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_session_offline() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Starts a monster's motion with a blend, unless that motion already plays; then it only moves the animation on one
   frame. Before starting it sets each animation layer's playback from D_00750000 row set. In: motion (by D_0071A0A4),
   set, start (the first frame), blend (animation frames to blend over). Used by one monster family's steps
   (player_9_f2.c). The same as GMutant_SetMotion with other tables.

   Games: File 2 only.
   Versions: Japanese. */
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->motionTracks[0].motion != D_0071A0A4[motion][0]) {
        for (D_24B2D0 = 0; D_24B2D0 < t->anims->per; D_24B2D0++) {
            t->layers[D_24B2D0].unk10[0xB] = D_00750000[set][D_24B2D0];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f);
    }
}

/* Resets a monster for its next choice: clears its counters (unkD6B, unkD6E) and its knock-down build-up, keeps it out
   of hits, runs Enemy_ChaseOrPickStepA, and gives it its kind's shadow, hit shape and body size (D_00719FB0,
   f2_D_0071A060, D_007350E4), copied to both hit spheres. Runs when the monster's wait (func_006FE7E0) ends.

   Games: File 2 only.
   Versions: Japanese. */
void func_00701FE0(ActorF2 *a) {
    a->unkD6B = 0;
    ((ActorAltF2 *)a)->unkD6E = 0;
    a->unkC4C = 0;
    a->contactFlags |= 1;
    Enemy_ChaseOrPickStepA(a);
    a->shadowDef = D_00719FB0[a->def];
    a->hitShape = f2_D_0071A060[a->def];
    *(ThingVec4 *)a->unkC8C = *(ThingVec4 *)D_007350E4[0][a->def];
    *(ThingVec4 *)a->sphere = *(ThingVec4 *)a->unkC8C;
    *(ThingVec4 *)a->prevSphere = *(ThingVec4 *)a->sphere;
}

/* The same as func_00701F10 with the layer table D_007501F0, for another monster's steps (player_28_f2.c,
   player_42_f2.c).

   Games: File 2 only.
   Versions: Japanese. */
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->motionTracks[0].motion != D_0071A0A4[motion][0]) {
        for (D_24B2F8 = 0; D_24B2F8 < t->anims->per; D_24B2F8++) {
            t->layers[D_24B2F8].unk10[0xB] = D_007501F0[set][D_24B2F8];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f);
    }
}

/* Whether a monster may head for the next door of its route: only on the machine that owns its room
   (Player_OwnsActorRoom), not while its target choice is 3 or 5, not while its interest in any player is over 250, and
   only when the route has a next door (Enemy_FindNextRouteDoorPose, which also sets the door, heading and spot it goes
   to). Out: 1 yes, 0 no. Its callers are not in C yet.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00708890(Thing *t) {
    s16 i;

    if ((u8)Player_OwnsActorRoom(t) == 0) {
        return 0;
    }
    if (t->targetChoice == 5 || t->targetChoice == 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 250) {
            return 0;
        }
    }
    return (s8)Enemy_FindNextRouteDoorPose((DrawObjFull *)t, &t->doorId, (s16 *)&t->standHeading,
                                           (Vec3 *)t->standPos) != 0;
}

/* Does a monster notice the target behind it? With its back to you it can still notice you within 500 game units. Its
   callers are not in C yet; which monster uses it is not worked out (the file sits in player/ by mistake).
   In: t, the monster; the target is the one kept in D_24B2EC. Out: 1 when it notices the target; -1 when not or there
   is no target. Its route goal is set to where the target stands either way. The notice test looks ahead, so the
   monster is turned half round (0x8000 of a full 0x10000) for the test and turned back after.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00708950(Thing *t) {
    /* No target noted: no. */
    if (D_24B2EC == NULL) {
        return -1;
    }
    /* The target is 500 game units away or more: no. */
    if (!(t->targetDist < 500.0f)) {
        return -1;
    }
    t->rot[1] ^= 0x8000; /* turn half a turn: "^= 0x8000" flips the top bit of the heading, which adds half a turn */
    *(Vec3 *)t->goalPos = *(Vec3 *)((Thing *)D_24B2EC)->pos; /* the route goal becomes where the target stands */
    /* The notice test, with a view 0x1554 wide (30 degrees in all, 15 to each side) and out to 500 game units.
       Whatever the answer, the monster is turned back. */
    if (Enemy_NoticesIfRunHere(t, D_24B2EC, 0x1554, 0xE, 500.0f) != 0) {
        t->rot[1] ^= 0x8000;
        return 1;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
