/* BOTH GAMES | game > not sorted yet > enemy_messages_knockback_and_motions.c */
/* Telling other players about an enemy, enemy knockbacks and starting an enemy's motion. A catch-all file whose
 * subjects are not split yet.
 *
 * Online messages about an enemy: Enemy_SendChangedMessage,
 * Enemy_TellOthersFlag and Enemy_SendScenarioMessageOnce. Knockbacks (a push that fades
 * out): Knockback_StartRandomPair sets two up and Enemy_RunKnockbacks runs them, using
 * Quat_AlignToAxis and
 * Quat_FromDirections. Motions:
 * Enemy_StartMotion (all tracks) and Enemy_StartMotionOnTrack.
 * Reactions: Enemy_StartReactionTimer and
 * Enemy_StartReactionTimerAtStep;
 * Npc_MayInteractWith and Enemy_GetScale. */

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

/* A motion of an enemy type: its set (in motions) and the frames its layers start on. */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: other layers */
    s16 frame0;         /* 0xA: layer 0 */
} EnemyMotion;          /* 0xC */

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;


typedef struct {
    f32 v[3];
} AxisVec;

extern u8 *D_006D61E0[4];       /* per mode: per room, the message */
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

/* In an online game, tells the other players about an enemy (event se; 0 means none) when its message has something
   new.
   Both games. */
void Enemy_SendChangedMessage(Thing *t, s32 se) {
    u8 done;

    if (is_session_submode_1_or_2() == 1 && se != 0) {
        done = 0;
        construct_actor_state_message_by_opcode_and_update_snapshot_candidate(t, se, &done);
        if (done) {
            Enemy_PublishNetMessage(t);
        }
    }
}

/* Moves an enemy's set entry to the room and place a door link leads to (a point of that room's route, or where it
   was when there is none) and tells the other players; event 0x23 also carries v, the place and the route node.
   Only in an online game when the enemy is not scripted and the link leads somewhere.
   Both games. */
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
    gNetMsg[1] = D_006DC780[kind];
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
    *(s16 *)&rec->unk3Ba[3] = v; /* 0x3E */
    rec->unk39 = 0;
    Enemy_PublishNetMessage(t);
}

/* In an online game, queues a four-byte message (3, m) about an enemy set for this machine's player, unless the
   enemy is scripted.
   Both games. */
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

/* Once for each enemy (when its enemy set is run by this machine), tells the other players one of four messages (0
   to 3) taken from a table for the scenario.
   Both games. */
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

/* Sets up an enemy's two knockbacks to wait 2 frames, with arguments from one of four pairs picked at random (0xFF
   means none).
   Both games. */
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

/* Builds the turn that lines a direction up with a fixed axis: kind 1 is one turn, kind 2 two turns multiplied
   together, any other kind is no turn.
   Both games. */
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

/* Builds the turn that carries direction a onto direction b (from the normalised sum of the two, their outer and
   inner products).
   Both games. */
void Quat_FromDirections(const f32 *a, const f32 *b, f32 *q) {
    f32 axis[4];
    f32 v[4];

    Vec3_Add(axis, a, b);
    flvecNormalize(axis);
    flvecOuterProduct(v, a, axis);
    q[0] = v[0];
    q[1] = v[1];
    q[2] = v[2];
    q[3] = flvecInnerProduct(a, axis);
}
/* Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs. A draft.
   Both games. */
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
        case 1:
            if (--k->timer <= 0) {
                k->state++;
            }
            break;
        case 2:
            k->state++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, (f32 *)((u8 *)t + 0x12C), m);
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
            k->dx = -(k->vx / d->frames);
            k->dz = -(k->vz / d->frames);
            k->dx /= (s16)gFrameStep;
            k->dz /= (s16)gFrameStep;
            break;
        case 3:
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
            if (k->vx == 0 && k->vz == 0) {
                ks[i].state = 0;
                return;
            }
            break;
        case 0:
            continue;
        }
        Model_SetPartRotation((Character *)t, ks[i].arg, (s16 *)&ks[i]);
    }
}
#endif

/* Tells whether the character that an enemy has touched still exists (the second one it touched, or the first when
   there is no second).
   Both games. */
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

/* Starts a motion on all of an enemy's motion tracks, from the motion table of its type.
   File 1 only. */
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
        f32 blend) {
    s32 i;
    EnemyMotion *m = &((EnemyMotion *)gEnemyMotionTables[t->kind])[motion];
    MotionSet *ms = t->motions[m->set];
    s32 frames[2];
    s32 f;

    t->motion = motion;
    frames[0] = m->frame1;
    frames[1] = m->frame0;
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

/* Starts a motion on one motion track of an enemy, from the motion table of its type.
   File 1 only. */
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

/* Puts an enemy in action 1, step 31 (it still asks whether the game is offline, and ignores the answer).
   File 2 only. */
#ifdef VERSION_F2
void Enemy_StartAction1ByOnline(Thing *t) {
    is_session_offline();
    Enemy_EnterAction(t, 1, 0x1F);
}
#else
/* Puts an enemy in action 1: step 31 in an offline game, step 6 in an online one.
   File 1 only. */
void Enemy_StartAction1ByOnline(Thing *t) {
    if (is_session_offline() == 1) {
        Enemy_EnterAction(t, 1, 0x1F);
    } else {
        Enemy_EnterAction(t, 1, 6);
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Tells whether enemy t notices victim p: not while t is in action 2 or p is out of the fight (when p is down it
   forgets p), nor while p is in some motions; otherwise Enemy_Notices decides.
   File 1 only. */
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

/* Gives an enemy's size, the scale of its variant.
   Both games. */
f32 Enemy_GetScale(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].scale;
}

/* Starts the timer of an enemy's reaction: online, when another player runs the enemy, its enemy set's timer
   restarts by difficulty (plus 2 up to 255); otherwise Enemy_StartSetTimerByDifficulty. Then it keeps its current
   step and tells the other players (event 9).
   File 1 only. */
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

/* The same as the function before it, but keeps the given step instead of the current one.
   Both games. */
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
