/* BOTH GAMES | game > not sorted yet > enemy_messages_knockback_and_motions.c */
/* GAME.BIN: code with no folder of its own yet, about enemies: telling the other players about an enemy online
   (Enemy_SendChangedMessage, EnemySet_MoveThroughLinkAndTell, Enemy_TellOthersFlag, Enemy_SendScenarioMessageOnce),
   knockbacks (a body part of a hit enemy jolts back and eases straight again: Knockback_StartRandomPair,
   Enemy_RunKnockbacks), the turns that stand a wall-walking enemy on a surface (Quat_AlignToAxis,
   Quat_FromDirections), starting an animation, the enemy set's timer, whether an enemy notices someone, and its size.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "enemy_motion.h"
#include "ver.h"
#include "thing.h"
#include "enemy_knock.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "game_player_decls.h"
#include "choosing_a_goal_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "messages_knockback_and_motions_decls.h"
#include "enemy_messages_decls.h"

/* A character as Npc_MayInteractWith sees it. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x003: the player number */
    u8 unk4[0x54F - 0x4];
    u8 motion;          /* 0x54F */
    u8 unk550[0xBA0 - 0x550];
    s32 status;         /* 0xBA0 */
} Victim;

/* A row of an enemy type's animation table: which of its animation sets to use and the two animation numbers its
   layers play. The two functions below read the two numbers the other way round (see Enemy_StartMotion). */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: layer 0 and layers 2 on in Enemy_StartMotion; layers 1 on in Enemy_StartMotionOnTrack */
    s16 frame0;         /* 0xA: layer 1 in Enemy_StartMotion; layer 0 in Enemy_StartMotionOnTrack */
} EnemyMotion;          /* 0xC */

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;


typedef struct {
    f32 v[3];
} AxisVec;

extern u8 *D_006D61E0[4];       /* per mode: per scenario, the message */
extern AxisVec D_006D61F0;      /* (an axis) */
extern AxisVec D_006D6200;      /* (another axis) */
extern u8 gEnemySetTimer[0x100];   /* per enemy set: a timer (0xFF: off) */

s32 Npc_MayInteractWith(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void Actor_StartMotionTrack(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
#ifdef VERSION_F2
#else
#endif
void Enemy_PublishNetMessage(Thing *t);
s32 Room_EnemyIsOurs(Thing *t);
void Quat_FromDirections(const f32 *a, const f32 *b, f32 *q);
s8 Enemy_Notices(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
        f32 blend);

/* In an online game, sends the other players' machines an event about an enemy: `se` is the event's number (0: none,
   send nothing). Enemy_WriteMessage writes the event into the enemy's outgoing message and says whether that changed
   it; only then does the message go out (Enemy_PublishNetMessage). Enemy steps call it when the enemy does something
   the other players must see (the alpha hunter appearing, an enemy going down, and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy_SendChangedMessage(Thing *t, s32 se) {
    u8 done;

    if (is_session_submode_1_or_2() == 1 && se != 0) {
        done = 0;
        Enemy_WriteMessage(t, (s8)se, &done);
        if (done) {
            Enemy_PublishNetMessage(t);
        }
    }
}

/* When an enemy walks out through a door in an online game: moves its enemy set's record (where the room keeps the
   enemy while it is not on screen) to the room and place the door leads to, at a point of that room's route (or
   where it was when the room has no route), and tells the other players' machines. Message `kind` 0x23 also carries
   `v` (a value the set keeps at byte 0x3E; what it is is not known yet), the new room and place, and the set's place
   on its route (the route node: the numbered point of the route it is at). Nothing happens offline, for a scripted
   enemy, or when the door leads nowhere. Thanatos_AdvanceRoute, Enemy45_MoveThroughDoor and the zombies' door steps
   call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void EnemySet_MoveThroughLinkAndTell(Thing *t, u8 link, s8 kind, s16 v) {
    EnemySet *rec;
    f32 pos[3];
    u8 ok;
    u8 room;
    u8 place;
    u8 spare;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    if (t->scripted == 1) {
        return;
    }
    if (!read_zone_link_endpoint(link, &ok, &room, &place)) {
        return;
    }
    if (ok == 0) {
        return;
    }
    gNetMsg[0] = kind;
    gNetMsg[1] = gEnemyMessageLengths[kind];
    gNetMsg[3] = t->set;
    rec = &gEnemySets[t->set];
    if (Enemy_PickRoutePoint(pos, room, rec->room) < 0) {
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
    }
    switch (kind) {
    case 0x23:
        *(s16 *)&gNetMsg[6] = v;
        gNetMsg[4] = room;
        gNetMsg[5] = place;
        gNetMsg[0xF] = rec->routeNode;
        spare = 0;
        encode_float_xyz(pos, &gNetMsg[8], 0, (s8 *)&spare);
        break;
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->room = room;
    rec->place = place;
    *(s16 *)&rec->unk3Ba[3] = v; /* byte 0x3E: v (what it is is not known yet) */
    rec->unk39 = 0; /* byte 0x39 cleared (the value write_record39_and_optionally_send sets) */
    Enemy_PublishNetMessage(t);
}

/* In an online game, queues a four-byte message about an enemy set, unless the enemy is scripted: message group 2 for
   that set, bytes 3 (the message's kind), m (the value to pass on), 0, 0, sent from this machine's player.
   Enemy_SendScenarioMessageOnce uses it. (The name says "flag"; the value m is a scenario's message number.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_TellOthersFlag(Thing *t, s32 unused, u8 m) {
    u8 b[4];

    if (is_session_submode_1_or_2() && t->scripted != 1) {
        b[1] = m;
        b[0] = 3;
        b[2] = 0;
        b[3] = 0;
        Room_QueueActorMessage(2, t->set, b, gGame.playerNo);
    }
}

/* Once for each enemy, tells the other players one of four messages (`mode` 0 to 3) from a table for the scenario
   (D_006D61E0). It only does so online, for an enemy that is not scripted, that its set places in every scenario (its
   `always` mark is 1), and that this machine runs (Room_EnemyIsOurs); then it marks the enemy as told. Several
   enemies' every-frame updates call it (AlphaHunter_Update, Leechman_Update, Thanatos_Update).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps the told-once mark in another member (f2unkC49, its byte at 0xC49).
   Games: Both games.
   Versions: Japanese. */
void Enemy_SendScenarioMessageOnce(Thing *t, s32 mode) {
#ifdef VERSION_F2
    if (is_session_submode_1_or_2() && t->scripted != 1 && t->always == 1 && (u8)mode < 4 && t->f2unkC49 == 0
            && Room_EnemyIsOurs(t)) {
        Enemy_TellOthersFlag(t, 0, D_006D61E0[(u8)mode][gOptions.scenario]);
        t->f2unkC49 = 1;
    }
#else
    if (is_session_submode_1_or_2() && t->scripted != 1 && t->always == 1 && (u8)mode < 4 && t->toldOthers == 0
            && Room_EnemyIsOurs(t)) {
        Enemy_TellOthersFlag(t, 0, D_006D61E0[(u8)mode][gOptions.scenario]);
        t->toldOthers = 1;
    }
#endif
}

/* As an enemy takes a hit, sets up its two knockbacks (a body part jolts back and eases straight again) to start in
   2 sixtieths of a second (2 divided by gFrameStep, the frames per sixtieth: one frame at 30 a second). It picks one
   of the four pairs of body-part numbers in `args` at random; 0xFF in a pair leaves that knockback off. Crow_TakeHit,
   Dog_TakeHit and other enemies' hit code call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Knockback_StartRandomPair(u8 *args, Knock *ks) {
    s8 i;
    u8 *pair;

    pair = &args[(random_number(1) & 0xFFFF & 3) * 2];
    for (i = 0; i < 2; i++) {
        ks[i].arg = pair[i];
        ks[i].state = 1;
        ks[i].timer = 2 / gFrameStep;
        if (ks[i].arg == 0xFF) {
            ks[i].state = 0;
        }
    }
}

/* Builds the turn (as a quaternion, four numbers for a turn in 3D) that stands a wall-walking enemy's body on a
   surface whose up direction is `v`. Kind 1 turns the first fixed direction (D_006D61F0) onto `v`. Kind 2 does that
   and also turns `v` onto a second fixed direction (D_006D6200), and combines the two turns into one. Any other kind
   gives no turn. The giant bee's and the giant spider's wall-walking steps use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode) {
    AxisVec a = D_006D61F0;
    AxisVec b = D_006D6200;
    f32 q1[4];
    f32 q2[4];

    switch (mode) {
    case 1:
        Quat_FromDirections(a.v, v, q);
        break;
    case 2:
        Quat_FromDirections(a.v, v, q1);
        Quat_FromDirections(v, b.v, q2);
        flQuatMul(q1, q2, q);
        break;
    default:
        q[2] = 0.0f;
        q[1] = 0.0f;
        q[0] = 0.0f;
        q[3] = 1.0f;
        break;
    }
}

/* Builds the turn (a quaternion, four numbers for a turn in 3D) that carries direction `a` onto direction `b`: it
   takes the direction halfway between them, and from it the axis to turn about (at right angles to both) and how
   far to turn. Quat_AlignToAxis and the wall-walking steps of the giant bee and the giant spider use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Quat_FromDirections(const f32 *a, const f32 *b, f32 *q) {
    f32 axis[4];
    f32 v[4];

    Vec3_Add(axis, a, b);
    flvecNormalize(axis); /* halfway between a and b */
    flvecOuterProduct(v, a, axis); /* the axis, sized by half the turn */
    q[0] = v[0];
    q[1] = v[1];
    q[2] = v[2];
    q[3] = flvecInnerProduct(a, axis);
}
/* Each frame, runs an enemy's two knockbacks: a hit makes a body part jolt back, then ease straight again. `defs`
   holds each knockback's strength across and along (two angles) and how many frames it lasts. Many enemies'
   every-frame updates call it (Dog_Update, AlphaHunter_Update, GammaHunter_Update and others); the player sees the
   enemy reel from the shot.
   Each knockback's steps (state): 0 off; 1 the short wait Knockback_StartRandomPair set; 2 start: the hit's direction
   is seen from the enemy's own facing, and the bigger of its two flat parts decides which way the part tips; 3 ease
   back a little each frame until both angles are 0, which ends it.
   A draft: it behaves the same but does not rebuild the original yet (the same steps; the processor's working places
   are used differently), so the game uses the original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* structure right; register use and a kept &state */
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks) {
    f32 m[16];
    f32 v[3];
    f32 ax;
    u8 i;
    Knock *k;
    KnockDef *d;

    for (i = 0; i < 2; i++) {
        k = &ks[i];
        switch (k->state) {
        case 1: /* wait */
            if (--k->timer <= 0) {
                k->state++;
            }
            break;
        case 2: /* start: tip the part away from the hit */
            k->state++;
            /* the hit's direction as seen from the enemy's own facing */
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, t->hitDir, m);
            ax = flAbs(v[0]);
            d = &defs[i];
            k->vx = d->x;
            k->vz = d->z;
            if (!(ax <= flAbs(v[2]))) {
                k->vx = v[0] * k->vx;
                k->vz = v[2] * k->vz;
            } else {
                k->vz = v[0] * k->vz;
                k->vx = v[2] * k->vx;
            }
            /* the easing back per frame: the whole tip spread over its frames (by sixtieths of a second) */
            k->dx = -(k->vx / d->frames);
            k->dz = -(k->vz / d->frames);
            k->dx /= (s16)gFrameStep;
            k->dz /= (s16)gFrameStep;
            break;
        case 3: /* ease back; each angle stops at 0 rather than overshoot */
            if (k->vx != 0) {
                k->vx += k->dx;
                if (k->dx > 0) {
                    if (k->vx > 0) {
                        k->vx = 0;
                    }
                } else if (k->dx < 0) {
                    if (k->vx < 0) {
                        k->vx = 0;
                    }
                }
            }
            if (k->vz != 0) {
                k->vz += ks[i].dz;
                if (ks[i].dz > 0) {
                    if (k->vz > 0) {
                        k->vz = 0;
                    }
                } else if (ks[i].dz < 0) {
                    if (k->vz < 0) {
                        k->vz = 0;
                    }
                }
            }
            if (k->vx == 0 && k->vz == 0) { /* straight again: the knockback is over */
                ks[i].state = 0;
                return;
            }
            break;
        case 0:
            continue;
        }
        Model_SetPartRotation((Character *)t, ks[i].arg, (s16 *)&ks[i]); /* tip the body part by the angles */
    }
}
#endif

/* Answers 1 when the enemy has touched a character and that character is still in the game (the second one it
   touched, or the first when there is no second; Char_Get finds it), else 0. Attack steps ask it to see whether their
   bite or peck landed on someone (Crow_DivePeckStep, Dog_LeapAttackStep, GiantBee_DartAttackStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_HasTouchedCharacter(Thing *t) {
    void *r;

    if (t->touched != 0) {
        if (t->touch2Index != 0xFF) {
            r = Char_Get(t->touch2Type, t->touch2Index);
        } else {
            r = Char_Get(t->touch1Type, t->touch1Index);
        }
        if (r != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Starts animation row `motion` of the enemy type's animation table on every animation layer (an enemy's body plays
   up to several animations at once, one per layer). The row names the animation set and two animation numbers:
   layer 1 plays the one at 0xA, and layer 0 and every layer from 2 on play the one at 0x8. Each plays from frame
   `start`, blended in over `blend` frames. Enemy steps call it whenever an enemy changes what it does.
   Enemy_StartMotionOnTrack reads the two numbers the other way round (layer 0 gets 0xA); which one the table intends
   is not known yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
        f32 blend) {
    s32 i;
    EnemyMotion *m = &((EnemyMotion *)gEnemyMotionTables[t->kind])[motion];
    MotionSet *ms = t->motions[m->set];
    s32 frames[2];
    s32 f;

    t->motion = motion;
    frames[0] = m->frame1; /* layer 0 (and layers 2 on) */
    frames[1] = m->frame0; /* layer 1 */
    for (i = 0; i < ms->nlayers; i++) {
        if (i < 2) {
            f = frames[i];
        } else {
            f = frames[0];
        }
        Actor_StartMotionTrack(t, ms, f, i, start, blend);
        t->layers[i].motion = f;
    }
}

/* As Enemy_StartMotion, but on one animation layer only (`layer`; each layer plays its own animation on the same
   body): layer 0 plays the row's animation at 0xA, any other layer the one at 0x8. The zombies' animation setters
   call it (Zombie_SetMotion and the others).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartMotionOnTrack(Thing *t, s16 motion, s8 layer, f32 start, f32 blend) {
    EnemyMotion *m = &((EnemyMotion *)gEnemyMotionTables[t->kind])[motion];
    MotionSet *ms = t->motions[m->set];
    s32 f;

    t->motion = motion;
    if (layer == 0) {
        f = m->frame0;
    } else {
        f = m->frame1;
    }
    Actor_StartMotionTrack(t, ms, f, layer, start, blend);
    t->layers[layer].motion = f;
}

/* When a zombie's hold on a player ends, puts it into action 1 (moving about), step 31 (0x1F: it walks after its
   target, Zombie_WalkAfterTarget). It still asks whether the game is offline and does not use the answer. Zombie grab
   steps call it (Zombie_GrabAWaitForHold, Enemy_RunStepWhileTargetInMotionB0); the player sees the zombie let go and
   follow.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1's copy (below) picks step 31 offline and step 6 online.
   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2
void Enemy_StartAction1ByOnline(Thing *t) {
    is_session_offline();
    Enemy_EnterAction(t, 1, 0x1F);
}
#else
/* File 1's copy: action 1, step 31 (walk after the target) in an offline game, step 6 (pause, Zombie_Pause) in an
   online one.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartAction1ByOnline(Thing *t) {
    if (is_session_offline() == 1) {
        Enemy_EnterAction(t, 1, 0x1F);
    } else {
        Enemy_EnterAction(t, 1, 6);
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Answers 1 when enemy t notices character p, else 0. It answers 0 while t is in action 2 (hurt), while p is out of
   the fight (status bit 0x2000000), and while p is down (status bits 8, 0x10, 0x20, 0x40 or 0x100; t also forgets its
   interest in p then). It also answers 0 while p's move (what others see it doing) is 0x90 (shoved or knocked over),
   0xA0 (dying), 0xB0 (held by an enemy), 0xD or 0x2B (not named yet). Otherwise Enemy_Notices decides. Enemies'
   target choices ask it (Dog_ChooseTargetAction, Enemy_PickActionByTarget and others). (The name says "Npc", but it
   is the enemy that notices.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_MayInteractWith(Thing *t, Victim *p, u32 range, s32 a, f32 far) {
    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x2000000) {
        return 0;
    }
    if (p->status & 0x178) {
        t->interest[0][p->kind] = 0;
        return 0;
    }
    switch (p->motion) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    return Enemy_Notices(t, p, range, a, far) != 0;
}

/* Answers an enemy's size: the scale of its variant (each enemy type has several variants, its look and strength
   settings; this is the variant's size number, 1.0 normal). Enemy setups read it (TentacleTip_Init,
   Enemy_RunAction).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 Enemy_GetScale(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].scale;
}

/* When an enemy goes down or hides, starts its enemy set's timer: the time until the set acts again (for example a
   zombie getting back up), counted in steps of five seconds of game time (Enemy_UpdateAll takes one off every five
   seconds; at 0 it sends event 0x49). Online, on a machine that does not own the enemy's room, the timer starts from
   the difficulty's table (D_006F7617) plus 2 (only when that is 252 or less, so it tops out at 254); otherwise
   Enemy_StartSetTimerByDifficulty sets it. Then it saves the enemy's current step (byte 0xB9E, sent with the event)
   and tells the other players (event 9). Enemies' lie-down and hidden steps call it (Dog_LieDownAndTwitch,
   GammaHunter_LieDownStep and others). (The name says "reaction"; it is the set's timer.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartReactionTimer(Thing *t) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = gGame.playerNo;
        if (me != get_first_room_owner(t->room)) {
            gEnemySetTimer[t->set] = D_006F7617[gGameDifficulty[0] & 3][0];
            if (gEnemySetTimer[t->set] <= 0xFC) {
                gEnemySetTimer[t->set] += 2;
            }
        } else {
            Enemy_StartSetTimerByDifficulty(t, t->unkC85);
        }
    } else {
        Enemy_StartSetTimerByDifficulty(t, t->unkC85);
    }
    t->unkB9E = t->act[1];
    Enemy_SendChangedMessage(t, 9);
}

/* As Enemy_StartReactionTimer (the enemy set's timer, in steps of five seconds of game time), but it saves the given
   step (byte 0xB9E) in place of the current one. Enemies call it as they take a hit or go down (Crow_TakeHit,
   GiantBee_TakeHit, Moth_TakeHit, Enemy_Wither).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy_StartReactionTimerAtStep(Thing *t, s32 step) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = gGame.playerNo;
        if (me != get_first_room_owner(t->room)) {
            gEnemySetTimer[t->set] = D_006F7617[gGameDifficulty[0] & 3][0];
            if (gEnemySetTimer[t->set] <= 0xFC) {
                gEnemySetTimer[t->set] += 2;
            }
        } else {
            Enemy_StartSetTimerByDifficulty(t, t->unkC85);
        }
    } else {
        Enemy_StartSetTimerByDifficulty(t, t->unkC85);
    }
    t->unkB9E = step;
    Enemy_SendChangedMessage(t, 9);
}
