// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > effects_npc_walk_and_room_cells_f2.c */
/* GAME.BIN (File 2): code with no folder of its own yet: effect updates and starters, the door zone's touch, keeping
   tall poses on the floor, an attack's hit-point sweep against characters and the room, and the room cells filled by
   difficulty.
   Words: effect numbers are rows of the game's effect table, each a picture or particle set; most have no name yet,
   and which picture each is has not been checked in the game. A "shot step" is one of the update functions a shot
   (any thing the game moves on its own each frame) can have; Shot_Update runs it every frame. Callers named func_
   plus an address are File 2 routines not yet turned into C. "@bug" marks a mistake in the original game, kept so
   the game plays the same.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "contact_basis.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_effects_pool_decls.h"
#include "game_player_motion_events_decls.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "hit_sweep_f1.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
#include "coll_find_ball_hit_decl.h"

/* The effect's child records: their ids, then their parts. */

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    f32 base[3];        /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 pad9[0x24 - 9];
    Thing *target;      /* 0x024 */
    void *owner;        /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} PoseFx;

extern f32 D_00239CCC;
void Effect_ReleaseParts(Obj250L *e);
void Effect_PushPartTowardCamera(f32 dist, Obj250L *e, void *part);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
    u8 *kind);
void play_bank_12_sound_when_tagged(Thing *t, s32 a, f32 *pos);
Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
void build_matrix_from_rotation_and_position(SpinFx *e);
void Sound_StartFromBank(Thing *t, s32 id, u8 flag);
void Effect_SpawnThrownLiquid();
void Actor_AddRotatedVelocity(Obj250L *t);
void Shot_HideAndFree(void *w);

/* Gives back v unchanged. It exists only so the compiler reads the model's place after it works out the bone's
   place in the list, the original's order, to rebuild the original exactly (Effect_SpawnSurfaceEffectAtBone uses it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u32 Identity_U32(u32 v) {
    return v;
}

/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */
typedef struct {
    s8 active;          /* 0x000 */
    u8 pad1[2];
    u8 kind;            /* 0x003 */
    u8 pad4[8];
    s16 delay;          /* 0x00C */
    u8 padE[0xDB0 - 0xE];
} DelaySlot;

typedef struct {
    u8 pad0[8];
    u16 fill;           /* 0x08 */
    u8 pad0A[0x20 - 0x0A];
} FillRow;

extern struct {
    u8 pad0[0x2F00];
    u16 cell[0x80][0x20];   /* 0x2F00 */
} D_00470090;
extern FillRow D_007253B0[];
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 index;          /* 0x00C */
    s16 wait;           /* 0x00E */
    u8 pad10[0x115 - 0x10];
    u8 flags;           /* 0x115 */
} FlagFx;
extern DelaySlot gEnemyPool[];


typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;
extern NpcModelScale gNpcModelTable[];
extern f32 D_00239E8C;
extern f32 D_00239E90;

typedef struct {
    u8 pad0[0x40];
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C */
    u8 pad50[8];
    s32 dir;            /* 0x58 */
    u8 pad5C[0x6A - 0x5C];
    u16 callArg;        /* 0x6A */
    u8 pad6C[0x73 - 0x6C];
    s8 call;            /* 0x73 */
} DoorEntry;

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x40 - 0x38];
    DoorEntry *door;    /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 type;           /* 0x54 */
} DoorTouch;

void set_missing_session_flag(s32 a, s32 b);




extern u8 gDoorOpen[];
extern s16 D_004776E0[][32];

/* Gives back v unchanged. It exists only so the compiler reads numbers in the original's order, to rebuild the
   original exactly (Contact_SweepTrackedPoint uses it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Part of an effect that falls (Effect_StepSplashPieces calls it each frame): on its
   first frame it plays its start sound once (the sound number the effect keeps in its third timer, a sound of sound
   bank 12 for its owner); until it lands it looks
   30 game units below pos, and on the first floor it finds it marks itself landed and starts splash effect 0x6A 3
   game units above that floor. Which falling thing uses it is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_StartSplashOnFloorHit(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->timer2 == 0 && e->timer3 != 0) {
        play_bank_12_sound_when_tagged(actor, e->timer3, pos);
    }
    if (e->act[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->mtxCopy);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (Grid_FirstTriangleHit(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->act[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            Effect_SpawnStandard(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->act[2] = 1;
        }
    }
}

/* Moves a spinning particle one frame: it turns, its offset from its base point turns with the spin angle, moves by
   its speed and speeds up. When its time (frames, 30 a second) runs out it fades a little each frame and ends once
   it has faded away. It is the second entry (step 1) of its effect's list of steps (jtbl_006D53C8); which particle
   the player sees has not been checked in the game.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    Mtx_SetAngles(0, e->spin, 0, (Mat44 *)m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos[0] = e->base[0] + rotated[0];
    e->pos[1] = e->base[1] + rotated[1];
    e->pos[2] = e->base[2] + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_matrix_from_rotation_and_position(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0; /* not drawn */
        }
    }
}

/* The every-frame update of an effect whose parts lean toward the camera: on its first frame it shows at its offset;
   each frame it places its parts (the pieces it is drawn from) from their recorded movements and moves each placed
   part 15 game units toward the camera, so it draws in front of what it sits on; it ends when its time (60ths of a
   second, 2 off each frame) runs out. Effect starters such as Effect_StartAtTargetBone set it; which effect the player
   sees has not been checked in the game.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_camera_adjusted_effect(Obj250L *e) {
    PartList *list;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1; /* drawn */
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        /* fall through */
    case 1:
        e->timer1 -= 2;
        list = (PartList *)e->partIds;
        if (e->timer1 < 0) {
            if (e->flags & 0x2000) {
                Effect_ReleaseParts(e);
            }
            Effect_Free(e);
            return;
        }
        for (i = 0; i < e->nparts; i++) {
            void *part = list->part[i];
            u8 sampled = Effect_SamplePartPose(e, part, list->id[i]);

            e->unkF4[i] = sampled;
            if (sampled != 0) {
                Effect_PushPartTowardCamera(15.0f, e, part);
            }
        }
        e->timer2 += 2;
        break;
    case 2:
        break;
    }
}

/* An enemy step (the fourth entry of a File 2 enemy's step table, D_007173F0; which enemy is not worked out yet) run
   every frame: nothing can hit the enemy, and its timer counts down (frames, 30 a second); once it has passed 0 it
   sets story flag 44 (0x2C) and tells the other machines our player set it, unless that flag is already set. What the
   flag moves on in the story is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RaiseEventFlagWhenTimeUp(Thing *t) {
    s32 left;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    left = t->timer2;
    left--;
    t->timer2 = left;
    if ((s16)left < 0 && !(gWorldState.flagBanks[6][1] & 0x1000)) {
        EvFlag_PutAsOurs(0x2C, 1);
    }
}

/* Gives every enemy of type 11 or 14 (0xB or 0xE; neither is named in the type list yet) in the room's pool (50
   places) a delay of one second (60 divided by gFrameStep: 30 frames in normal play). What the delay holds back is
   not worked out yet. A File 2 routine not yet turned into C (Enemy_TakeHitAndMarkDead) calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ResetKindBAndEDelays(void) {
    s32 i;
    DelaySlot *t = gEnemyPool;

    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && (t->kind == 0xB || t->kind == 0xE)) {
            t->delay = 60 / gFrameStep;
        }
    }
}

/* A thing thrown in an arc at a target point (a shot step: Shot_Update runs it each frame; the point is kept in the
   game's memory at D_00476E08, and who sets it is not traced yet): on its first frame it faces the target, starts
   upward at 15 game units a frame, plays sound 27 (0x1B) of its sound set and starts two trails behind it
   (Effect_SpawnThrownLiquid). It then flies and falls; when it reaches the floor it plays sound
   7 of sound bank 12 for its owner, makes four shots of kind 3 there (Shot_Create; what they are in the game is not
   worked out yet) and ends. File 1's copy is in pose_launch_arc_f1.c.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Pose_LaunchArc(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
    /* first frame: aim at the target and throw */
    case 0:
        e->state++;
        e->vel[0] = 0;
        e->vel[1] = 15.0f;
        e->vel[2] = -9.0f;
        e->acc[0] = 0;
        e->acc[1] = D_00239D5C;
        e->acc[2] = D_00239CCC;
        Geom_PitchAndHeadingTo(angle, D_00476E08, e->pos);
        e->rot[1] = angle[1];
        e->rot[0] = 0;
        e->rot[2] = 0;
        Sound_StartFromBank((Thing *)e, 0x1B, 1);
        Effect_SpawnThrownLiquid(e->owner, e, 0, 0, 0);
        Effect_SpawnThrownLiquid(e->owner, e, 1, 0, 0);
        break;
    /* flying: fall until the floor, then burst into four shots */
    case 1:
        Actor_AddRotatedVelocity((Obj250L *)e);
        e->vel[1] += e->acc[1];
        e->vel[2] += e->acc[2];
        if (e->vel[2] > 0.0f) {
            e->vel[2] = 0.0f;
            e->acc[2] = 0.0f;
        }
        e->floor = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        if (e->pos[1] <= e->floor) {
            e->state++;
            e->pos[1] = e->floor;
            request_spatial_actor_sound_bank12(e->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                Shot_Create(e->target, e->mtx, e->pos, e->rot, 3, (u8)i);
            }
            e->flags |= 1;
            Shot_HideAndFree(e);
        }
        break;
    }
}

/* A shot step (Shot_Update runs it each frame) that waits: after its wait (frames, 30 a second) it ends as soon as
   its world flag (flag number index of the world state's flags) is set. Until then it is drawn. Which thing
   uses it is not worked out yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_005542A0(FlagFx *e) {
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1; /* drawn */
        break;
    default:
        break;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    if (gWorldState.flags[e->index >> 5] & (1 << (e->index & 0x1F))) {
        e->flags |= 1;
        Shot_HideAndFree(e);
    }
}

/* Whether enemy type id may appear in this scenario: one yes/no mark per enemy type in a table kept in the program's
   data (D_00718200). In the three showdown scenarios (SCENARIO_SHOWDOWN_1 to scenario 23, 0x17) only types 41 and 43
   may (0x29 the Tyrant and 0x2B Thanatos, in the type list). Answers 1 or 0. Placing a room's enemies asks it
   (Placement_CreateRoomEnemies), so the player meets only the allowed ones.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_IsTypeAllowed(s32 id) {
    if (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario < 0x18) {
        if (id == 0x29 || id == 0x2B) {
            return 1;
        }
        return 0;
    }
    return ((1 << (id & 0x1F)) & D_00718200[id >> 5]) != 0;
}

/* Runs when a character touches a door's zone (entry 4 of the touch table D_006D6D40). Our player gets the door's
   prompt (its door action, standing 140 game units off) and, when this machine controls them, the next room and the
   door's switch are set and the door is marked as seen; an enemy gets door action 7, 168 game units
   off; a computer-run person nothing. Each faces away from the door. A door marked to report itself
   (its "call" mark at 1) tells the online session once, with two numbers the door holds (set_missing_session_flag);
   the mark then goes to -1 so it never reports again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void DoorZone_TouchPrompt(DoorTouch *z) {
    DoorEntry *door = z->door;
    DrawObjFull *who = z->who;

    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        if (who->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(who) != 0) {
            gOptions.unk20 = gOptions.scenario;
            gOptions.nextRoom = door->room2;
            gGame.unk35 = door->id2;
            gGame.unk37 = 5;
            gWorldState.rooms[gOptions.room][1] |= (u16)(1 << door->id);
        }
        who->walkOn = 140.0f;
        who->doorAction = D_0023A8F0[z->type] + 0x1F;
        who->doorPending = 1;
        who->atDoor = 1;
        who->doorId = door->id;
        who->unkAD1 = 0xFF;
        break;
    case ACTOR_TYPE_NPC:
        return;
    case ACTOR_TYPE_ENEMY:
        who->doorAction = 7;
        who->doorPending = 1;
        who->walkOn = 168.0f;
        who->unkAD1 = 0xFF;
        break;
    }
    who->standHeading = (door->dir - 0x8000) & 0xFFFF;
    who->doorModel = door->model;
    if (who->type == ACTOR_TYPE_PLAYER && who->kind == gGame.playerNo && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((door->callArg & 0xF000) >> 12, door->callArg & 0x1FF);
    }
}

/* Keeps tall poses on the floor: when a character's head bone is higher above their feet than a limit (a fixed number
   kept in the program's data, D_00239E8C), it lowers the model's root bone (its main part) by the excess, scaled by
   the character's size and divided by a second fixed number (D_00239E90); the change is never less than the size
   factor itself. It does nothing during a message (cutscene) for a character whose byte unkB40 is 1 (what that mark
   is is not named yet). The skeleton posers call it every frame (Character_PoseSkeleton, Enemies_PoseSkeletons).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Model_AdjustRootY(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (gGame.msgPlaying && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->pos[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        s = o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                : gCharacterScales[o->character][0]));
        break;
    case ACTOR_TYPE_ENEMY:
        s = o->gravity;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}

/* Clears 12 bytes of its own that nothing reads, so it changes nothing in the game. A File 2 routine not yet turned
   into C (Char_StepAimWhileWalking) calls it; the original program has it, so it stays to rebuild the original exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_ClearUnusedScratch(void) {
    u8 buf[12];
    u8 *p = buf;
    u32 n = 12;

    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

/* Fills a 128-by-32 table of the room work area (D_00470090.cell: 4,096 small numbers, one per "cell"; what the
   cells stand for in the game is not worked out yet) with the number a table in the program's data (D_007253B0, one
   entry per difficulty) gives for the current difficulty. A File 2 routine not yet turned into C
   (Script_StartRoomScript) calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_FillCellsByDifficulty(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 31; j >= 0; j--) {
            D_00470090.cell[i][j] = D_007253B0[gGame.difficulty].fill;
        }
    }
}

/* A bit of byte 22 of an attack's record: it is not tested against doors. */
#define ATTACK_SKIPS_DOORS 8

/* Moves one hit point of an attack (a ball on the actor's body, or on one of its bones) from where it was last frame to
   where it is now, and tests that path: first against the characters (Hit_SweepBall), then, when the attack hits the
   room, against the room grid (the room's solid parts kept in a grid of squares) twice (doors and walls, then other
   room parts), and, when the attack asks for it, against the room's surfaces (its floor and walls as flat
   three-cornered pieces). The first hit is kept in the record (its hit mark: 1 for the grid, 2 for a surface), the
   caller's "hit" mark is set, and a hit effect starts unless the attack's record turns it off. Answers 1 for a door
   that is not open, 2 for another room part (the caller's out number gets the part's number), else 0: both come from
   room hits; a hit on a character gives 0. When the moving thing is itself a thrown or flying thing (actor type 9), a
   grid hit writes the hit place and the surface's direction into it, and a surface hit on a water floor (kind 0x81)
   marks it as in water. An enemy in action 3 (the hurt action) tests nothing. Attacks_UpdateInProgress calls it every
   frame for each hit point of an attack in progress; the player sees a blow stop at a wall or a door, or land on
   someone.
   How the games differ: File 1's copy is in contact_sweep_tracked_point.c; File 2's also tests the doors alone for
   some attacks, can mark the moving thing when a door part of the room's table is hit, and tests the surfaces only
   for attacks that ask for it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Contact_SweepTrackedPoint(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == ACTOR_TYPE_ENEMY && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)a->unk50);
        cur.x += a->pos[0];
        cur.y += a->pos[1];
        cur.z += a->pos[2];
    } else {
        /* match: the matrix of bone p->bone. Read as an element of the model's bone list, 21 instructions differ (the
           list's place is worked out before the bone's). */
        m = *(f32 **)((s32)a->model + Identity_S32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += m[12];
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (Hit_SweepBall((f32)(u32)p->radius, (HitSweep *)rec, &prev, &cur) == 0) {
        if (rec->flags & 0x50) {
            found = 0;
            if (!(rec->info[22] & ATTACK_SKIPS_DOORS)) {
                /* match: the mask is narrowed to 16 bits before the 0x20000 is added; without that it is an instruction
                   short. 0x4000 tests the doors alone, 0x4002 the walls too. */
                if (Coll_FindBallHit((f32)(u32)p->radius,
                        &prev.x, &cur.x, rec->hitPos, nrm, (u16)(rec->flags & 0x40 ? 0x4000 : 0x4002) + 0x20000, 0,
                        (s32 *)&flags) == 1) {
                    /* the part's number, bits 24 to 27. match: in one shift and one mask it is 3 instructions short. */
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (((u8 (*)[0x60])gDoorOpen)[*out][0] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    /* match: a has been read long before, so these tests are always true; without them the code is
                       short by an instruction each. */
                    if (a != NULL) {
                        if (flags & 0x4000) {
                            if (D_004776E0[gOptions.room][*out] != 0) {
                                ((Actor *)a)->unk11B |= 1;
                            }
                        }
                    }
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            /* match: without the mask, which changes nothing, it is an instruction short. */
            if (!(found & 0xFF)) {
                if (Coll_FindBallHit((f32)(u32)p->radius,
                    &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, (s32 *)&flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0 && (rec->flags & 0x20)) {
            if (Grid_FirstTriangleHit(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        a->inWater = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            /* bit 1 of the same byte turns off the effect of a grid hit, bit 2 that of a surface hit */
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor((ContactBasisHit *)rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->hitFrames++;
    }
    return ret;
}

/* Starts surface effect kind on the floor under bone number node of a character's model: mode 0 only on a water
   floor (floor kind 0x81), mode 1 on any floor. mat (a turn, as a matrix), when given, turns the bone's offset first;
   scale, when given, becomes the effect's size (the effect's drawing flag 4 makes the size count). An enemy's
   animation event calls it (Enemy_SpawnFloorEffectAtFrame), so the player sees a mark on the floor under the enemy's
   part.
   @bug: when the effect store is full the effect starter answers nothing (NULL), and the size is written without a
   test for that.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnSurfaceEffectAtBone(Actor *t, s32 node, f32 *mat, f32 *scale, s32 kind, s32 mode) {
    Vec3 pos;
    Vec3 rot;
    u8 surface;
    Obj250L *e;
    f32 **slot = (f32 **)((node << 2) + Identity_U32((s32)t->model) + 0x820);

    pos.x = (*slot)[12];
    pos.y = (*slot)[13];
    pos.z = (*slot)[14];
    if (mat != NULL) {
        flvecApplyMat33(&rot.x, *slot, mat);
        pos.x += rot.x;
        pos.y += rot.y;
        pos.z += rot.z;
    }
    if (mode == 0) {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0x81);
    } else {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0xFF);
    }
    if (surface == 0x81 || (mode == 1 && surface != 0xFF)) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &pos.x);
        if (scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}
