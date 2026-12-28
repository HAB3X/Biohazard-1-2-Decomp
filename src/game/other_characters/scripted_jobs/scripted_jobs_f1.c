/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_f1.c */
/* Steps and tests of File 1's scripted jobs of computer-run characters (Npc_StepScriptedJob in scripted_jobs.c runs
   them): who is in the room, how near a fixed place the character is, a turn, a walk and following a player.
   Games: File 1 only.
   Versions: Japanese. */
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
    u8 pad[CHR(0xFB7)];
    u8 held;
    s8 heldB;
} ScriptedHeldView;
extern ScriptedPos3 D_006FB690;
void Npc_WalkTo(Thing *t, f32 *pos);

/* The fields of an actor that runs a scripted motion. */
typedef struct {
    u8 pad0[CHR(0xBA0)];
    s32 bits; /* 0xBA0: 0x80000 holds the actor's mode */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 mode; /* 0xFB7 */
    s8 step; /* 0xFB8: the mode's own step */
    u8 padFB9[0xFCC - 0xFB9];
    s8 pending; /* 0xFCC: back to 0 once the publication is done */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase; /* 0xFD2 */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 yaw; /* 0xFF4 */
} MotionView;

/* Sets the character's way (how it moves) to mode and shows it, unless it is held (status bit 0x80000: a scripted
   action running); a new way starts its own step again. start_scripted_motion uses it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* Answers 1 when Mark (character 1; the "character one" of the name) is in the game, in the same room as the
   computer-run character, and up (not dying, dead or down: none of his status bits 0x1F0), else 0. Phase 14 of
   Npc_StepScriptedJob (scripted_jobs.c) waits on it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Answers 1 when test_near_script_position passes, or when event flag 3 is set and event flag 0x11 is clear, else 0.
   (The "flag8" of the name is the bit value 8, which is event flag 3.) Phase 1 of Npc_StepScriptedJob (scripted_jobs.c)
   waits on it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Answers 1 when the character's scripted move has ended (its scriptKind, byte 0xFCC, is back to 0), else 0. Phases 3,
   7 and 11 of Npc_StepScriptedJob (scripted_jobs.c) wait on it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* match: (kept this way to rebuild the original exactly) written as "not (not 0)", which gives the original's two
       instructions; "is 0" gives one other instruction. */
    return !(n->scriptKind != 0);
}

/* Answers 1 when the character is within 100 game units of a set place ((9180, 500, 13060); D_006FB678), or when room
   5's mark 8 is clear (bit 8 of room 5's first state word, D_0048AFEC; what it stands for is not known yet), else 0.
   Phases 1 to 4 of Npc_StepScriptedJob (scripted_jobs.c) ask it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_near_script_position(Thing *t) {
    Vec3 p = D_006FB678;

    /* match: (kept this way to rebuild the original exactly) 100 is written first: the other order gives a different
       compare instruction from the original's. */
    if (100.0f > Char_GetDistance(t, &p.x) || !(D_0048AFEC[0] & 8)) {
        return 1;
    }
    return 0;
}

/* Walks the character (way 1, unless it is held: status bit 0x80000, a scripted action running) toward the idx-th of
   three set places ((9510, 500, 12880), (8280, 500, 13110), (8410, 900, 13410); D_006FB690), kept as its goal. Phases
   2, 6 and 10 of Npc_StepScriptedJob (scripted_jobs.c) call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WalkToScriptPosition(Thing *t, s32 idx) {
    ScriptedPos3 p = D_006FB690;
    ScriptedHeldView *v = (ScriptedHeldView *)t;

    FIELD(t, f32, CHR(0x1124)) = p.v[idx].x;
    FIELD(t, f32, CHR(0x1128)) = p.v[idx].y;
    FIELD(t, f32, CHR(0x112C)) = p.v[idx].z;
    Npc_WalkTo(t, &p.v[idx].x);
    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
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

/* Turns the character to face kind's way (0: 0; 1: 0x4000, a quarter turn; 2: 0x9000, about 200 degrees; 0x10000 is a
   full turn) with way 0xD (turn to a given facing), and tells the other players; once the turn ends, it stands (way 0).
   Phases 3, 7 and 11 of Npc_StepScriptedJob (scripted_jobs.c) call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Answers 1 when this step of the job is done: within 250 game units of a set place ((8390, 500, 13020); D_006FB6B8) it
   queues the character's change message (Npc_QueueTransitionMessage, kind 1) for the other players; else, while room
   5's mark 8 is clear (D_0048AFEC), it tells the other players its action. Otherwise it answers 0. Phase 5 of
   Npc_StepScriptedJob (scripted_jobs.c) waits on it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Makes the character follow a player (Npc_FollowPlayer). Npc_StepScriptedJob (scripted_jobs.c) calls it as one step
   of a character's scripted job.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepFollowPlayer(Npc *n) {
    Npc_FollowPlayer(n);
}
