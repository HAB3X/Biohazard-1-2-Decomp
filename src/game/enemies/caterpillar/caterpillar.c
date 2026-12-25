/* BOTH GAMES | game > enemies > caterpillar > caterpillar.c */
/* The giant caterpillar (enemy type 10), File 1: how it idles, crawls at a target and spits, and how it picks what
   to do next.

   Every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"): act[0] is its action, act[1] the
   step of that action, act[2] where it is inside the step. act[2] = 0xFF is the first frame of a step that the other
   players' machines have not heard of yet: the step sets tellOthers (the message for them) and runs straight on into
   piece 0.

   The caterpillar's actions (the table in step_tables_f1.c):
     0  set up (Caterpillar_Init)
     1  moving about: step 0 idle, 1 a chain of motions, 2 crawl along its route, 3 wait, crawl, rest
     2  spit a shot at a near target
     3  flinch back from a hit
     4  die and shrink away
     5  crawl at its target
     6  hang hidden, then drop in
     7  glide to the pose another player's machine sent

   File 2's caterpillar has its own copies of most of these (caterpillar_f2.c and the other _f2 files); File 2 builds
   only test_byte_is_one_or_five from this file.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "caterpillar.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "enemy_splash.h"
#include "game_enemies_caterpillar_decls.h"

s32 Enemy_PickTarget(Thing *t, s32 a);
void Caterpillar_ChooseAction(Thing *t);
/* The function takes (t, motion, start, blend); this declaration adds an unused number after motion. Written this
   way so it rebuilds the original exactly; the game plays the same. match: the extra parameter makes each call set
   a2 = 0, as the original does. */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

s32 Caterpillar_IdleIfNotRoomOwner(Thing *t);
extern u8 D_006D74A0[]; /* the motion chains: three rows of four motions, 0xFF ends a row (action_data_f1.c) */
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
s32 Caterpillar_StepMotionAndWait(Thing *t);

void Shot_Create();

extern void *D_0023BE64; /* the enemy's target, kept for this frame */
void Caterpillar_ChooseNearAction(Thing *t);

/* Puts the enemy in action 1 (moving about), step "kind", from the step's start. */
#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
s32 Enemy_IsRunByThisMachine(Thing *t);


/* Hands back the number it is given. Caterpillar_ApplyLocalDisplacement uses it each time it pushes the caterpillar.
   Code note: going through this tiny helper makes the compiler read the push's numbers before the caterpillar's
   place, as the original does, so the code rebuilds exactly.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 1 (moving about). Each frame it looks for someone to go for; when it finds one it picks an attack or a
   crawl (Caterpillar_ChooseAction). Otherwise it carries on with its current step (the table in step_tables_f1.c).

   When the game runs it: every frame while the caterpillar is in action 1. In: t, the caterpillar. Out: nothing.
   A "busy" mark of the caterpillar (unkCE6) is 1 while it carries out a move it picked after finding a target; then
   it does not look for a target. Its steps come from action 1's table of steps (D_006D7490).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_RunMoveAction(Thing *t) {
    if (t->unkCE6 == 0 && Enemy_PickTarget(t, 0xFA) != 0) { /* someone holds 250 or more of its interest */
        Caterpillar_ChooseAction(t);
    } else {
        D_006D7490[t->act[1]](t); /* run the step */
    }
}

/* Action 1, step 0: the caterpillar idles until its timer runs out, then picks what to do next.

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_IdleStep(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0xFF:
        /* First frame: tell the other players its place, heading, timer, action and step (message 0x3D). */
        t->tellOthers = 0x3D;
        /* runs straight on into piece 0 */
    case 0:
        /* Start the idle motion (motion 0), unless it is playing already (the game's table of the caterpillar's
           motion numbers, D_006D6434, gives the number motion 0 plays). */
        t->act[2] = 1;
        if (D_006D6434[0] != (u16)t->layers[0].motion) {
            Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* Count the timer down; at 0, pick the next move. */
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n <= 0) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 1: the caterpillar plays a short chain of motions, one after the other, then picks what to do next.
   The chains are a table in the game's data (D_006D74A0): three rows of four motions, 0xFF ends a row; a value the
   caterpillar keeps (unkCE7) says which row. Motion 3 in a chain lasts one and a half seconds
   (Caterpillar_StepMotionAndWait); the others last until they end. What each motion looks like is not known yet.

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_PlayMotionChain(Thing *t) {
    s32 m;
    u8 *row;

    switch (t->act[2]) {
    case 0xFF:
        /* First frame: set the one and a half second timer, tell the other players (message 0x3D) and start the
           chain's first motion. */
        t->timer1 = 90 / gFrameStep;
        t->tellOthers = 0x3D;
        Caterpillar_SetMotion(t, D_006D74A0[FIELD(t, u8, 0xCE7) * 4], 0, 0.0f, 10.0f);
        t->act[2] = 1;
        break;
    default:
        /* When the current motion is over, start the next one in the row; at the row's end, pick the next move.
           act[2] counts along the row. */
        if (Caterpillar_StepMotionAndWait(t)) {
            row = D_006D74A0 + FIELD(t, u8, 0xCE7) * 4;
            m = row[t->act[2]];
            t->act[2]++; /* on to the next piece */
            if (m == 0xFF) {
                Caterpillar_ChooseNext(t);
            } else {
                Caterpillar_SetMotion(t, m, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Sets the caterpillar's timer to 2, 3 or 5 seconds at random (from a small table of times in the game's data,
   D_0023A8D8) and starts the idle motion (motion 0) unless it is playing already.

   When the game runs it: when a crawl ends and the caterpillar rests. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_StartIdle(Thing *t) {
    u16 r = random_number(1);

    t->timer1 = D_0023A8D8[r & 3];
    t->timer1 /= gFrameStep; /* frames at the game's speed */
    if (D_006D6434[0] != (u16)t->layers[0].motion) {
        Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
    }
}

/* Action 2: the caterpillar spits at a near target. It plays its spit motion (motion 5), lets the shot go on frame
   70 and picks what to do next when the motion ends.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.
   The shot (Shot_Create, shot kind 10) leaves from one point of its model: the fifth point of the model's list of
   points (48 bytes, four 12-byte points, past the list's start; which body part that is is not known yet), facing the
   way the caterpillar faces.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_SpitShot(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: tell the other players its place, heading, a timer, its step and its route point (message
           0x41). */
        t->act[2] = 0;
        t->tellOthers = 0x41;
        /* runs straight on into piece 0 */
    case 0:
        /* Start the spit motion. */
        t->act[2]++; /* on to the next piece */
        Caterpillar_SetMotion(t, 5, 0, 0.0f, 10.0f);
        return;
    case 1:
        /* On frame 70, let the shot go. */
        if (!(t->layers[0].frame < 70.0f)) {
            t->act[2]++; /* on to the next piece */
            Shot_Create(t, t->mtx, (f32 *)(*(u8 **)((u8 *)t->model + 0x830) + 0x30), t->rot, 10, 0);
        }
        break;
    case 2:
        /* When the motion ends, pick the next move. Until then the animation moves on twice a frame here: once in
           this test and once below. */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Caterpillar_ChooseNext(t);
            return;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 5 (crawl at its target): runs the current step from action 5's list of steps (jtbl_23A8C8); the action has
   one step, Caterpillar_CrawlToTarget, so the player sees it crawl after them.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_RunCrawlAction(Thing *t) {
    (&jtbl_23A8C8)[t->act[1]](t);
}

/* Action 5, step 0: the caterpillar crawls at its target (motion 4), turning toward the target's place. It gives up
   and picks another move when it loses interest (under 250). When the target comes within 200 and in front of it,
   it picks one of its near moves (mostly the spit, Caterpillar_ChooseNearAction).

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.
   Angles here count a whole turn as 0x10000: 0x2AA8 is 60 degrees, 0xE38 20 degrees, 0x6AA4 150 degrees.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_CrawlToTarget(Thing *t) {
    s32 r;

    /* Look for a target again; stop crawling when its interest in this one has dropped under 250. */
    Enemy_PickTarget(t, 0xFA);
    if (t->interest[0][t->targetIndex] < 0xFA) {
        Caterpillar_ChooseNext(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: tell the other players its place, heading, health, action, step and target (message
           0x40). */
        t->tellOthers = 0x40;
        /* runs straight on into piece 0 */
    case 0:
        /* Start the crawl motion (motion 4), unless it is playing already. */
        t->act[2] = 1;
        if (D_006D644C[0] != (u16)t->layers[0].motion) {
            Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* Crawl. When this machine runs the caterpillar and it notices the target within 200 in a 60-degree view
           ahead, pick a near move. */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (Enemy_NoticesIfRunHere(t, D_0023BE64, 0x2AA8, 0, 200.0f)) {
            Caterpillar_ChooseNearAction(t);
            return;
        }
        break;
    }
    /* Turn toward the goal. When the goal was outside its view last time, it turns at its route speed and looks
       every frame within 20 degrees; otherwise at its normal speed, within 150 degrees, every so many frames (a
       number the caterpillar keeps, unkC84). */
    if (t->targetHidden != 0) {
        r = Enemy_TurnTowardPos(
            t, (SeePos *)t->goalPos, t->turnSpeed2, 0xE38, 0);
        t->rot[1] = t->rot[1] + r;
    } else {
        r = Enemy_TurnTowardPos(
            t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        t->rot[1] = t->rot[1] + r;
    }
}

/* Picks the caterpillar's next step of action 1 (moving about) at random from a 16-entry table in the game's data
   (D_006D74B0, which holds six 1s, four 0s and six 3s): idle 4 times in 16, a chain of motions 6 and wait-crawl-rest 6.
   It also gets a timer of 2, 3 or 5 seconds, and a chain gets one of the first two chains at random. On a machine that
   does not run this caterpillar it idles instead.

   When the game runs it: through Caterpillar_ChooseNext, when a move ends. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_ChooseMoveStep(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        gCaterpillarRandom = (u16)random_number(1) & 0xF; /* 0 to 15 */
        t->act[0] = 1;
        t->act[1] = D_006D74B0[gCaterpillarRandom];
        t->act[2] = 0xFF; /* a new step: the other players are still to be told */
        t->act[3] = 0;
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep; /* frames at the game's speed */
        if (t->act[1] == 1) {
            FIELD(t, u8, 0xCE7) = (u16)random_number(1) % 2; /* which chain: row 0 or 1 */
        }
    }
}

/* Picks what the caterpillar does once it has found a target, at random from a 16-choice table in the game's data
   (four bytes a choice: action, step, not used, and the "busy" mark): crawl at the target (action 5) half the time,
   else a chain of motions or an idle (action 1) during which it does not look for a target. It also gets a timer of
   2, 3 or 5 seconds. On a machine that does not run this caterpillar it idles instead.

   When the game runs it: from Caterpillar_RunMoveAction when a target is found. In: t, the caterpillar. Out:
   nothing. Code note: the code reads the table's action, step and mark bytes through three names (D_006D74C0,
   D_006D74C1, D_006D74C3), one for each, as the original does.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_ChooseAction(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        gCaterpillarRandom = (u16)random_number(1) & 0xF; /* 0 to 15 */
        t->act[0] = D_006D74C0[gCaterpillarRandom * 4];
        t->act[1] = D_006D74C1[gCaterpillarRandom * 4];
        t->act[2] = 0xFF; /* a new step: the other players are still to be told */
        t->act[3] = 0;
        t->unkCE6 = D_006D74C3[gCaterpillarRandom * 4];
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep; /* frames at the game's speed */
    }
}

/* Picks what the caterpillar does when its target is close, at random from a second 16-choice table in the game's
   data (D_006D7500, laid out as the one Caterpillar_ChooseAction reads): the spit (action 2) ten times in 16, else a
   chain of motions or an idle (action 1). It also gets a timer of 2, 3 or 5 seconds and the "busy" mark; on a
   machine that does not run this caterpillar it idles instead.

   When the game runs it: from Caterpillar_CrawlToTarget when the target comes within reach. In: t, the caterpillar.
   Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_ChooseNearAction(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        gCaterpillarRandom = (u16)random_number(1) & 0xF; /* 0 to 15 */
        t->act[0] = D_006D7500[gCaterpillarRandom * 4];
        t->act[1] = D_006D7501[gCaterpillarRandom * 4];
        t->act[2] = 0xFF; /* a new step: the other players are still to be told */
        t->act[3] = 0;
        t->unkCE6 = D_006D7503[gCaterpillarRandom * 4];
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep; /* frames at the game's speed */
    }
}

/* Online, one machine runs each enemy and the others copy it ("room owner" in this function's name is that machine:
   the one that runs the caterpillar). On a machine that does not run this caterpillar, this puts it in action 1,
   step 0 (idle) and answers 1; the real choice comes from the machine that runs it. Answers 0 on the machine that
   runs it. The three choosers call it before they choose.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Caterpillar_IdleIfNotRoomOwner(Thing *t) {
    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        ENTER_ACTION_ONE(t, 0);
        return 1;
    }
    return 0;
}

/* Moves the caterpillar by its push from a blow, turned the way it was hit. The push (three numbers kept at 0xCD8 of
   its record) is measured from the caterpillar; its own tilt angles together with the hit's direction (kept at 0xCE4)
   turn it into a move in the room. The flinch and the death (Caterpillar_FlinchBack, Caterpillar_DieAndShrink) call
   it every frame of the push, so the player sees it knocked back.

   In: o, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_ApplyLocalDisplacement(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    Mtx_SetAngles(o->unk90, FIELD(o, s16, 0xCE4), o->unk94, &m); /* a turn made of the hit's direction */
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xCD8), (f32 *)&m);   /* the slip turned that way */
    o->pos[0] += v[0];
    /* Code note: going through Identity_F32 makes the compiler read the height and depth moves before the place, as
       the original does; a plain += reads the place first and no longer rebuilds exactly. */
    o->pos[1] += Identity_F32(v[1]);
    o->pos[2] += Identity_F32(v[2]);
}

/* In an online game (is_session_submode_1_or_2 answers 1 when the session is an online one), sends the other
   players the message the caterpillar set this frame (tellOthers; 0 is none).

   When the game runs it: at the end of the caterpillar's update, every frame. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_TellOthersOfAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Answers 1 when the pose another player's machine sent for this enemy goes back to action 1 (moving about) or 5
   (crawl at the target); else 0. It reads the sent action (the enemy's slideAct[0], kept at 0xCC2 in File 1 and
   0xCDA in File 2). Caterpillar_IsNearSavedTarget and Caterpillar_MeasureSavedPoseDistance ask it. The name, from a
   fan's label list, says only what the test is.

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_byte_is_one_or_five(void *o) {
    if (FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1) {
        return 1;
    }
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 5;
}

/* Puts the caterpillar in action 7, the glide to the pose another player's machine sent, from its first piece. The
   game's enemy message handler (online) calls it when such a pose arrives, so the player sees the caterpillar move
   smoothly to where the other machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_BeginGlide(DrawObjFull *o) {
    o->act[0] = 7;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
}
