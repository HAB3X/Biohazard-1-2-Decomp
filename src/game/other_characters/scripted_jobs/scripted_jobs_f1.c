/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_f1.c */
/* Scripted jobs of computer-run characters. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "game_setup.h"
#include "other_characters_scripted_jobs_decls.h"
#include "characters_scripted_jobs_file_types.h"
#include "enums/character.h"

extern Vec3 D_006FB6B8;
extern u16 D_0048AFEC[];
s32 test_near_script_position(Thing *t);
f32 Char_GetDistance(Thing *o, f32 *pos);
void Npc_QueueTransitionMessage(Thing *t, u8 kind);
void Npc_SendActionToOthers(Thing *t, u8 kind);

extern Vec3 D_006FB678;
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
} ScriptedHeldView;
extern ScriptedPos3 D_006FB690;
void Npc_WalkTo(Thing *t, f32 *pos);

/* The fields of an actor that runs a scripted motion. */
typedef struct {
    u8 pad0[0xBA0];
    s32 bits; /* 0xBA0: 0x80000 holds the actor's mode */
    u8 padBA4[0xFB7 - 0xBA4];
    u8 mode; /* 0xFB7 */
    s8 step; /* 0xFB8: the mode's own step */
    u8 padFB9[0xFCC - 0xFB9];
    s8 pending; /* 0xFCC: back to 0 once the publication is done */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase; /* 0xFD2 */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 yaw; /* 0xFF4 */
} MotionView;

/* Unless the actor is held, moves it to a mode (restarting its actions if the mode changes) and shows it.
   File 1 only. */
static inline void SetActorMode(Thing *t, MotionView *v, u8 mode) {
    if (!(v->bits & 0x80000)) {
        if (v->mode != mode) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->step = 0;
        }
        v->mode = mode;
        t->visible = 1; /* drawn */
    }
}

/* Tells whether an active player of kind 1 is in the same room as the actor and has none of the flags 0x1F0.
   File 1 only. */
s32 test_character_one_present_in_room(Actor *t) {
    DrawObjFull *r;
    u32 i;

    r = gPlayers;
    for (i = 0; i < gCharacterCount; i++, r++) {
        if (r->active != 0 && r->character == CHARACTER_MARK && r->room == t->room && !(r->status & 0x1F0)) {
            return 1;
        }
    }
    return 0;
}

/* 1 when the script position test passes, or when bit 3 of gWorldState.flagBanks[6] is set and bit 17 is clear.
   File 1 only. */
s32 test_near_position_or_event_flag8(Thing *t) {
    u32 v;

    if (test_near_script_position(t) != 0) {
        return 1;
    }
    v = gWorldState.flagBanks[6][0];
    if ((v & 8) && !(v & 0x20000)) {
        return 1;
    }
    return 0;
}

/* Tells whether the NPC's byte at 0xFCC is zero.
   File 1 only. */
s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: `!(x != 0)` gives the
       original's sltu/xori; `x == 0` gives sltiu. */
    return !(n->scriptKind != 0);
}

/* Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear.
   File 1 only. */
s32 test_near_script_position(Thing *t) {
    Vec3 p = D_006FB678;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: 100.0f on the left; the
       other order compiles to c.lt, the original has c.le. */
    if (100.0f > Char_GetDistance(t, &p.x) || !(D_0048AFEC[0] & 8)) {
        return 1;
    }
    return 0;
}

/* Walks the actor to the idx-th of three fixed script positions (D_006FB690), kept as its goal at 0x1124; unless flag
   0x80000 is set it also shows the actor and, when its way changes to 1, clears its action.
   File 1 only. */
void Npc_WalkToScriptPosition(Thing *t, s32 idx) {
    ScriptedPos3 p = D_006FB690;
    ScriptedHeldView *v = (ScriptedHeldView *)t;

    FIELD(t, f32, 0x1124) = p.v[idx].x;
    FIELD(t, f32, 0x1128) = p.v[idx].y;
    FIELD(t, f32, 0x112C) = p.v[idx].z;
    Npc_WalkTo(t, &p.v[idx].x);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 1;
        t->visible = 1; /* drawn */
    }
}

/* Starts an actor's scripted motion: turns it as the kind says, puts it in mode 0xD and queues the publication; once
   the publication is done it puts the actor back to idle.
   File 1 only. */
void start_scripted_motion(Thing *t, s32 kind) {
    MotionView *v = (MotionView *)t;

    switch (v->phase) {
    case 0:
        if (kind == 0) {
            v->yaw = 0;
        } else if (kind == 1) {
            v->yaw = 0x4000;
        } else if (kind == 2) {
            v->yaw = 0x9000;
        }
        v->pending = 1;
        SetActorMode(t, v, 0xD);
        Npc_QueueTransitionMessage(t, 1);
        v->phase = 1;
        /* fall through */
    case 1:
        if (v->pending == 0) {
            SetActorMode(t, v, 0);
        }
    }
}

/* Within 250 units of the fixed script position: queues the publication mode and finishes; otherwise, unless bit 3 of
   D_0048AFEC is set, publishes the actor transition.
   File 1 only. */
s32 finish_near_point_or_send_to_others(Thing *t) {
    Vec3 p = D_006FB6B8;

    if (250.0f > Char_GetDistance(t, (f32 *)&p)) {
        Npc_QueueTransitionMessage(t, 1);
        return 1;
    }
    if (!(D_0048AFEC[0] & 8)) {
        Npc_SendActionToOthers(t, 1);
        return 1;
    }
    return 0;
}

/* Calls Npc_FollowPlayer with its arguments.
   File 1 only. */
void Npc_StepFollowPlayer(Npc *n) {
    Npc_FollowPlayer(n);
}
