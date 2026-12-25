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
extern Thing *D_0023C028;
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

/* A room script if: tests flag args[1] of flag bank args[0] (0 to 2, gWorldState.flagBanks). With args[2] set the
   block runs when the flag is set; with it 0, when the flag is clear. Otherwise it skips to the block's end and
   answers 2 (an if failed and jumped); a bank of 3 or more answers 0 (go on). It sits at row 0x1AC of the per-player
   table (gScriptOpHandlersPerPlayer, single play).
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
   the waypoints listed in D_00709290 in turn, then it starts over at 1. A route entry that is not a waypoint uses
   the target's place. The scripted leap steps call it as Thanatos lands (Thanatos_ScriptedLeapAlongRoute,
   Scr_MotionStepSpawningFloorEffects).
   @bug: || takes unused waypoints, and for -1 reads the flag before the first waypoint; && would skip both.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StepToWaypoint(Thing *t) {
    RouteView *v = (RouteView *)t;
    s8 wp;

    if (v->step == 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
        return;
    }
    wp = D_00709290[(s8)((s8)((s8)v->step - 1) & 0xF)];
    /* @bug: || takes unused waypoints, and for -1 reads the flag before the first waypoint; && would skip both. */
    if (wp != -1 || gRoomNavNodes[wp].used != 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_00394F24[wp].pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    } else {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    }
    v->step = v->step + 1;
    if (v->step > 0x10) {
        v->step = 1;
    }
}

/* Action 3 of Thanatos's scripted actions (the room script's Thanatos, Thanatos_UpdateScripted): marks the enemy's
   set (bit 0x10 of gEnemySets[].dead), notes its word at 0x11C in D_0023C024, and runs its sub-step from
   jtbl_00709270. Runs every frame while Thanatos is in action 3.
   Games: Both games.
   Versions: Japanese. */
void func_006D3320(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023C024 = FIELD(t, s32, 0x11C);
    jtbl_00709270[t->act[1]](t);
}

/* Each sub-step of jtbl_00709270 (Thanatos's scripted actions (the room script's Thanatos,
   Thanatos_UpdateScripted)): reacts to a hit with the motion for where the hit came from (D_0023B3C0, or D_0023B3C8
   turning it half round when its motion D_00709540 is past frame 40), plays it, then recovers
   (Enemy_RecoverFromHit). Runs every frame while it reacts.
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

/* Starts motion row motion of D_00709500 on every animation layer of the enemy that has no bank of its own playing,
   from frame start, blended in over blend frames. Enemy_StartMotionForSet calls it.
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
