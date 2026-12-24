// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > player > player_22_f2.c */
/* Player. */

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

#define CUR (*(u8 *)0x491291)

s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that
   D_003065B2 names is args[3], else it falls into test 4; test 6 reads status bit 0x40 where File 1 reads 0x20.
   File 2 only. */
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

/* Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as
   GMutant_SetMotion with the tables D_0071A0A4 and D_00750000.
   File 2 only. */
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

/* Resets the thing for its next choice: clears its counters at 0xD6B and 0xD6E and its knock-down build-up, leaves
   it out of hits, runs func_007020D0, then gives it its kind's shadow, hit shape and posture (D_00719FB0,
   f2_D_0071A060, D_007350E4) and copies the posture to both hit spheres.
   File 2 only. */
void func_00701FE0(ActorF2 *a) {
    a->unkD6B = 0;
    ((ActorAltF2 *)a)->unkD6E = 0;
    a->unkC4C = 0;
    a->contactFlags |= 1;
    func_007020D0(a);
    a->shadowDef = D_00719FB0[a->unkBD2];
    a->hitShape = f2_D_0071A060[a->unkBD2];
    *(ThingVec4 *)a->unkC8C = *(ThingVec4 *)D_007350E4[0][a->unkBD2];
    *(ThingVec4 *)a->sphere = *(ThingVec4 *)a->unkC8C;
    *(ThingVec4 *)a->prevSphere = *(ThingVec4 *)a->sphere;
}

/* Same as func_00701F10 with the layer table D_007501F0.
   File 2 only. */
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

/* Whether it may head for the next door of its route: only on the machine that owns its room, not while its target
   choice is 3 or 5 or it wants any player more than 250, and only when the route has a next door (its pose is kept).
   File 2 only. */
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

/* Does the enemy notice the target that stands behind it?

   What the player sees: an enemy with its back to you can still notice you when you come within 500 units.
   When the game runs it: as one of the tests the enemy's thinking runs.
   In: t, the enemy. The target to test is the one noted in D_24B2EC. (This file sits in the "player" folder by mistake;
   which enemy it is for has not been worked out yet.)
   Out: 1 when the enemy notices the target, -1 when it does not or there is no target. The enemy's route goal is also
   set to where the target stands.

   How it works: the "notice" test looks ahead of the enemy. So the enemy is turned half a turn for the test and turned
   back afterwards.

   The function has no name yet (func_ and its place in memory).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00708950(Thing *t) {
    /* No target noted: no. */
    if (D_24B2EC == NULL) {
        return -1;
    }
    /* The target is 500 units away or more: no. */
    if (!(t->targetDist < 500.0f)) {
        return -1;
    }
    t->rot[1] ^= 0x8000; /* turn half a turn: "^= 0x8000" flips the top bit of the heading, which adds half a turn */
    *(Vec3 *)t->goalPos = *(Vec3 *)((Thing *)D_24B2EC)->pos; /* the route goal becomes where the target stands */
    /* The notice test, with a view 0x1554 wide (30 degrees in all, 15 to each side) and out to 500 units. Whatever the
       answer, the enemy is turned back. */
    if (notice_if_run_by_this_machine(t, D_24B2EC, 0x1554, 0xE, 500.0f) != 0) {
        t->rot[1] ^= 0x8000;
        return 1;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
