/* BOTH GAMES | game > scripts > scripts_6.c */
/* GAME.BIN: a room script if that tests a flag bank, and steps of the room script's Thanatos: walking its route,
   reacting to hits and starting its motions.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "caterpillar.h"
#include "gamedecl.h"
#include "game_scripts_decls.h"

/* The waypoints the actor walks to (0x40 bytes each; the used flag and the position sit in two arrays). */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad1[0x3F];
} WaypointUsed;

typedef struct {
    f32 pos[3]; /* 0x00 */
    u8 pad0C[0x34];
} WaypointPos;

/* The route step and the destination of an actor that walks between waypoints. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    f32 dest[3]; /* 0xC44 */
    u8 padC50[VER(0xD6F, 0xD8B) - VER(0xC50, 0xC6C)];
    u8 step; /* 0xD6F */
} RouteView;
extern Thing *gScriptedThanatosTarget;
extern WaypointUsed gRoomNavNodes[];
extern WaypointPos D_00394F24[];

typedef struct {
    s16 a;
    s16 b;
    s16 motion;
} MotionIdRow;

extern MotionIdRow D_00709500[];
s32 Actor_StartMotionTrack(Thing *t, EnemyMotions *ms, s32 motion, u16 layer, f32 start, f32 blend);


extern void (*jtbl_00709270[])(Thing *);
extern s32 D_0023C024;
extern s16 D_00709540[];

void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RecoverFromHit(Thing *t);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

/* A room script if (op 0x1AC, 428, found only in the per-player table used in single play): tests flag args[1] of
   flag group args[0] (0 to 2: the world state's first three groups of story flags; what each group is for is not
   known yet). With args[2] set the block runs when the flag is set; with it 0, when the flag is clear. Otherwise it
   skips to the block's end and answers 2 (an if failed and jumped); a group of 3 or more answers 0 (go on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_condition_flag_bank(u32 *args) {
    u32 n = args[1];
    u32 bank = args[0];
    s32 flag = args[2];
    u32 *word;

    if (bank >= 3) {
        return 0;
    }
    gScript.ifDepth[(u8)gScript.cur]++;
    if (flag != 0) {
        word = &gWorldState.flagBanks[bank][n >> 5];
        if (!((1 << (n & 0x1F)) & *word)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        word = &gWorldState.flagBanks[bank][n >> 5];
        if ((1 << (n & 0x1F)) & *word) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Puts the room script's Thanatos on the next place of its route: step 0 is its target's place; steps 1 to 16 take
   the route nodes of a fixed list of 16 in turn, then it starts over at 1. A list entry of -1 (no node) uses the
   target's place. The scripted leap steps call it as Thanatos lands (Thanatos_ScriptedLeapAlongRoute,
   Scr_MotionStepSpawningFloorEffects): you see him land at the next spot.
   @bug: the test takes a node when its number is not -1 OR the node is in use; it should need both. So a node the
   room does not have is still taken, and for -1 the game reads the "in use" mark from just before the first node.
   Name: worked out from what it does. The name says "Enemy", but only Thanatos uses it.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StepToWaypoint(Thing *t) {
    RouteView *v = (RouteView *)t;
    s8 wp;

    if (v->step == 0) {
        *(Vec3 *)v->dest = *(Vec3 *)gScriptedThanatosTarget->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
        return;
    }
    wp = D_00709290[(s8)((s8)((s8)v->step - 1) & 0xF)];
    /* The faulty test (see @bug above). */
    if (wp != -1 || gRoomNavNodes[wp].used != 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_00394F24[wp].pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    } else {
        *(Vec3 *)v->dest = *(Vec3 *)gScriptedThanatosTarget->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    }
    v->step = v->step + 1;
    if (v->step > 0x10) {
        v->step = 1;
    }
}

/* Action 3 (reacting to a hit) of the room script's Thanatos (Thanatos_UpdateScripted runs its actions): it puts
   mark 0x10 on Thanatos's enemy set (what that mark does is not known yet), copies one of Thanatos's values into a
   shared place the steps read (what the value is is not known yet), and runs this frame's sub-step from the list of
   hit-reaction steps (Enemy_StepHitReaction and the others). Runs every frame while Thanatos is in action 3: you
   see him react to the hit.
   Games: Both games.
   Versions: Japanese. */
void func_006D3320(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023C024 = FIELD(t, s32, 0x11C);
    jtbl_00709270[t->act[1]](t);
}

/* The hit-reaction sub-step of the room script's Thanatos (one of the steps func_006D3320 runs): reacts to a hit with
   a motion picked by where the hit came from (from a fixed list of 8), plays it, then recovers
   (Enemy_RecoverFromHit). When the motion playing is one particular motion (the first of a small fixed list) and is
   at frame 40 or later, it instead turns him half round (0x8000; 0x10000 is a full turn) and starts a reaction from a
   second list of 8. Blending: 10 motion frames for the half turn, 20 for a normal reaction. Runs every frame while
   he reacts: you see him flinch, or turn round and flinch.
   @bug: on the half-round branch the step is not moved on to 1, so the next frame starts the reaction again (from 0
   it runs Enemy_RunHitReaction a second time), and the normal reaction motion replaces the turn-round one at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StepHitReaction(Thing *t) {
    switch (t->act[2]) {
    /* start: pick the reaction (runs on into 0xFF) */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00709540[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            Enemy_StartMotionForSet(t, D_0023B3C8[t->hitWhere & 7], 0, 0.0f, 10.0f);
            break;
        }
        Enemy_StartMotionForSet(t, D_0023B3C0[t->hitWhere & 7], 0, 0.0f, 20.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    /* play the reaction to its end, then recover */
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* Starts a motion (by its row in a fixed table of motion numbers) on every animation layer (one part of the body's
   animation) of the enemy whose motion bank number is 0, from frame start, blended in from the old motion over blend
   frames. Layers with a bank number of their own keep what they play. Enemy_StartMotionForSet calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StartMotionsFromTable(Thing *t, s32 motion, u32 blend, f32 start) {
    s16 i;
    s16 *id = &D_00709500[(s16)motion].motion;

    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            Actor_StartMotionTrack(t, t->anims, *id, i, start, (f32)blend);
            t->layers[i].motion = *id;
        }
    }
}
