/* BOTH GAMES | game > not sorted yet > not_sorted_yet.c */
/* GAME.BIN: gameplay pieces not yet sorted into their own files: room lights and their effects, the grab and
   break-free steps, sliding room objects, motion event sets 3 and 9, small effects and jobs, and enemy set changes
   sent online.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_items_item_actions_f2_decls.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "room_change_decls.h"
#include "engine_maths_decls.h"
#include "engine_models_and_animation_decls.h"
#include "game_effects_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_player_motion_events_decls.h"
#include "shared_types.h"
#include "room_model_turn.h"
#include "movement_2_decls.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "menus_title_screen_decls.h"
#include "game_player_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "not_sorted_yet_decls.h"
#include "enums/item_id.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "game_not_sorted_yet_types.h"

/* An effect's part lists (Obj250L.partIds and parts).
   Written this way so it rebuilds the original exactly; the game plays the same. match: both are reached through one
   pointer; the members themselves are each addressed from the effect. */

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
} EffectPart;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSoundByte;
extern WeaponSoundByte D_006E5946[];

void TimedText_ShowMode0WithPriority(u16 text, s32 life, s32 delay);
s32 Effect_FillPieceFromTrack(Obj250L *e, void *part, s16 id);
void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);

extern void (*jtbl_006D4F10[])(Thing *t);
extern void (*jtbl_006D53C8[])(Thing *t);
extern void (*jtbl_006D5480[])(Thing *t);
extern void (*jtbl_006D5BD8[])(Thing *t);

void Effect_WaitThenShow(Thing *t);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern u16 gOptionsRoom[];
extern void (*D_006D52D0[])(DrawObjFull *o);
extern void (*D_006D5300[])(DrawObjFull *o);
extern void (*D_006D65A0[])(DrawObjFull *o);
extern void (*D_006D6600[])(DrawObjFull *o);
#ifdef VERSION_F2
extern void (*D_0074DE40[])(DrawObjFull *o);
extern void (*D_0074DEA0[])(DrawObjFull *o);
#endif

u8 Char_FindItemSlot(DrawObjFull *o, u16 id);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
s32 Char_StepReadyWeapon(DrawObjFull *o);
void Slider_MoveAlongX(DrawObjFull *o);
void install_job(u8 slot, u8 kind, s32 fn,
                                                                                      u8 player);
void integrate_slider_velocity(DrawObjFull *o);
void Effect_ReleaseParts(Obj250L *p);
void Effect_UpdateStandard(Obj250L *p);
void Effect_TurnParts(Obj250L *p);

/* A motion layer's play state (0x20 bytes from 0x1E4). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04 */
    f32 loopStart;      /* 0x08 */
    s8 loop;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x10 held */
    u8 unkE[0x20 - 0xE];
} CharMotionTrack;
void MotionEvents_Set3(DrawObjFull *o, f32 speed);
void MotionEvents_Set9(DrawObjFull *o, f32 speed);
void Enemy_RunMotionEvents(DrawObjFull *o, f32 speed);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void request_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);

/* One channel group of a camera chunk: the channels in the mask share these keys. */
typedef struct CutEntry {
    u32 unk0;
    u32 mask;           /* 0x04: bit (5 + channel) per channel */
    u32 keyCount;       /* 0x08 */
    u32 size;           /* 0x0C: bytes to the next entry */
    CutKey keys[1];     /* 0x10 */
} CutEntry;

/* A camera chunk: the entries follow at 0x24. */
typedef struct CutChunk {
    u8 unk0[0x1C];
    u32 entryCount;     /* 0x1C */
    u32 unk20;
} CutChunk;

/* partIds and parts as one table. */
typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

/* The previous position of the target an effect follows is kept at 0x70. */
typedef struct EffectFollow {
    u8 unk0[0x70];
    Vec3 lastPos;       /* 0x70 */
} EffectFollow;
extern Obj250L *gRoomModelList;
void Effect_PushPartTowardCamera(Obj250L *p, EffectPart *part, f32 dist);
void Effect_InitParts(Obj250L *p, void *def, void *parts, s32 mask);
void Effect_UpdateStandard(Obj250L *p);


void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* Shows up to two text lines of the given message at fixed screen positions. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);

/* Answers 1 when no colour tags are left to change (tags is 0). Used only by patch_selected_color_markup.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the original builds the "no
   tags left" test as a value before branching on it.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 NoTagsLeft(s32 tags) {
    return !(tags != 0);
}

typedef struct {
    u8 kind;            /* 0x00 */
    u8 flags;           /* 0x01: 1 ..., 2 ..., 4 ..., 8 a blink, 0x10 its own matrix */
    u8 mtx;             /* 0x02: the room matrix it follows */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 blink[2];        /* 0x05 */
    u8 unk7;            /* 0x07 */
    u16 unk8;           /* 0x08 */
    u16 unkA;           /* 0x0A */
    u8 unkC[0x1C - 0xC];
    s32 unk1C;          /* 0x1C */
    f32 unk20[2];       /* 0x20 */
    f32 range[2];       /* 0x28: (flag 0x20) its fade by distance (camera_halfspace_ramp) */
} RoomLight;            /* 0x30 */

typedef struct {
    u8 kind;            /* 0x0: 0xFF none; 0x80 a light of its own */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} RoomFx;               /* 0x8 */

typedef struct {
    u8 unk0[2];
    s16 unk2;           /* 0x2 */
    f32 unk4[2];        /* 0x4 */
} RoomFx2;              /* 0xC */

/* A light effect as RoomLight_StartEffect sets it up (an Obj250L). */
typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;              /* 0x2: (the last of a run) its frames */
} LightKey;

typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;          /* 0x18 */
} LightDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[2];
    u8 unk4;
    u8 index;           /* 0x005: its number among the room's lights */
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 unkA[2];
    s16 timer;          /* 0x00C: the blink's */
    s16 period;         /* 0x00E */
    s16 blinkA;         /* 0x010 */
    s16 blinkB;         /* 0x012 */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    u8 unk1C[0x24 - 0x1C];
    RoomLight *light;   /* 0x024 */
    u8 unk28[0x30 - 0x28];
    u8 mtxId;           /* 0x030 */
    u8 unk31;
    u8 group;           /* 0x032: its group in def + 1 (0: none) */
    u8 unk33[5];
    f32 pos[3];         /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    Mat44 own;          /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 unkC0[3];       /* 0x0C0 */
    u8 unkCC[0xF0 - 0xCC];
    s16 frames[0x12];   /* 0x0F0: per channel (Effect_StepKeyedChannel) */
    u8 unk114[0x130 - 0x114];
    f32 stepA;          /* 0x130 */
    f32 stepB;          /* 0x134 */
    u8 countA;          /* 0x138 */
    u8 countB;          /* 0x139 */
    s8 blink;           /* 0x13A */
    u8 unk13B[0x18C - 0x13B];
    s32 delay;          /* 0x18C */
    u8 unk190[0x198 - 0x190];
    f32 unk198;         /* 0x198 */
    f32 unk19C;         /* 0x19C */
    u8 unk1A0[0x1F0 - 0x1A0];
    Mat44 *mtx;         /* 0x1F0 */
    LightDef *def;      /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[4];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208 */
    f32 unk218;         /* 0x218 */
    f32 unk21C;         /* 0x21C */
    f32 unk220;         /* 0x220 */
    f32 unk224;         /* 0x224 */
    f32 unk228;         /* 0x228 */
    f32 unk22C;         /* 0x22C */
    f32 unk230;         /* 0x230 */
    s32 unk234;         /* 0x234 */
    s16 kind;           /* 0x238 */
    s16 unk23A;         /* 0x23A: 1 ..., 0x10 its own matrix at the camera */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
} LightFx;

extern RoomLight D_00363310[];
extern RoomFx D_00363910[];
extern u8 D_00389750[];
extern u8 gMaterials[][0x4C];
extern RoomFx2 D_003632F0[];

void RoomLight_UpdateEffect(Obj250L *p);
void RoomLight_StartEffect(s32 i);
Obj250L *Effect_SpawnWithOwner(Obj250L *at, void *update, u8 list, s8 where);
void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k);
f32 camera_halfspace_ramp(f32 near, f32 far, f32 *pos);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);

/* Gives back the number it is handed, unchanged. The game's code adds i through a step like this when it picks the i-th
   entry of a list; we keep it so the code rebuilds the same.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) {
    return v;
}
/* GAME.BIN: showing lines of text. The names are from Monster Hunter's sound code, which compiles to the same bytes;
   here str_play_sub (a_more7.c) shows one or two lines of text.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c. */

void str_play_sub(int ch, int file, int vol, int pause);
void Room_StartTextureEffects(void);
void Room_StartColourEffects(void);

/* Each frame of an effect that follows a moving matrix (a bone or a room part): copies the matrix, places the effect at
   its offset turned by it, and moves each of its parts one step along its program. The effect's clock (timer1) drops by
   2 a frame (it counts in 60ths of a second) and starts over when it runs out. The game runs it from
   Effect_ShowAndRunStep1 and from an effect table.
   Games: File 1 only.
   Versions: Japanese. */
void func_005426E0(Obj250L *e) {
    PartTab *t;
    s32 i;
    s32 id;

    e->mtxCopy = *e->mtx;
    flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0xD8 - 0xC0], (f32 *)e->mtx);
    if (e->timer1 < 0) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        e->unkF4[i] = Effect_FillPieceFromTrack(
            e, t->parts[i], id);
    }
    e->timer1 -= 2;
    e->timer2 += 2;
}

/* Each frame of a thing made by spawn_effect_b9_burst or Effect_SpawnRandomColourParticle: runs the step for its action
   number (act[0]) from the table jtbl_006D4F10.
   Games: File 1 only.
   Versions: Japanese. */
void func_00542D00(Thing *t) {
    jtbl_006D4F10[t->act[0]](t);
}

/* Each frame of an effect that stays a while and then fades away: moves its parts on (Effect_TurnParts), counts its
   delay (timer3, in frames, 30 a second) down, then lowers its strength (the float at 0x214) by the step at 0xF0 each
   frame; below 0 it lets go of its parts and frees the effect. The game runs it from an effect table.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_effect_fade_after_delay(Obj250L *p) {
    f32 fade;
    s16 delay;

    Effect_TurnParts(p);
    delay = p->timer3 - 1;
    p->timer3 = delay;
    if (delay < 0) {
        fade = FIELD(p, f32, 0x214) - FIELD(p, f32, 0xF0);
        FIELD(p, f32, 0x214) = fade;
        if (fade < 0.0f) {
            Effect_ReleaseParts(p);
            Effect_Free(p);
        }
    }
}

/* Moves each part of an effect one step along its program and turns it by the effect's spin (unk9C, added to the part's
   angle each frame). The clock (timer1) drops by 2 a frame and starts over when it runs out, as in func_005426E0, but
   the effect does not follow a matrix. Called from tick_effect_fade_after_delay and integrate_local_effect_motion.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: s32 local for the s16 part id
   (loaded before the part pointer), declaration order from perm2.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_TurnParts(Obj250L *e) {
    PartTab *t;
    s32 id;
    EffectPart *p;
    s32 i;

    if (e->timer1 < 0) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        p = t->parts[i];
        e->unkF4[i] = Effect_FillPieceFromTrack(e, p, id);
        p->unk34 += e->unk9C;
    }
    e->timer1 -= 2;
    e->timer2 += 2;
}

/* Does nothing and answers 0; the first of the two handlers dispatch_optional_zero_stubs can pick.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
static s32 optional_handler_zero_stub_a(void *a, void *b) {
    return 0;
}

/* Does nothing and answers 0; the second of the two handlers dispatch_optional_zero_stubs can pick.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
static s32 optional_handler_zero_stub_b(void *a, void *b) {
    return 0;
}

/* Picks handler a (y 0) or b (y 1) when x is 0 and runs it. Both handlers do nothing and answer 0, so this always
   answers 0. EnemySet_RunScenarioOp calls it for one of the scenario's enemy set ops; it is a leftover hook with no
   effect in the finished game.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the stubs are static and take
   the two pointers, so the dispatcher keeps them live and masks y in its own register.
   Games: File 1 only.
   Versions: Japanese. */
s32 dispatch_optional_zero_stubs(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_a(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_b(a, b);
            break;
        }
    }
    return r;
}

/* Every frame, before an actor's animations move on: runs the timed events of its animations (footsteps, sounds, hits
   and effects at set frames). A player or a computer character uses MotionEvents_Dispatch, an enemy
   Enemy_RunMotionEvents; other actors have none. speed is how many animation frames the animations move this frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed) {
    if (o->type == ACTOR_TYPE_PLAYER || o->type == ACTOR_TYPE_NPC) {
        MotionEvents_Dispatch(o, speed);
    } else if (o->type == ACTOR_TYPE_ENEMY) {
        Enemy_RunMotionEvents(o, speed);
    }
}

/* Answers 1 when animation layer layer of o reaches frame frame during this step of speed animation frames, so an event
   set at that frame (a footstep, a sound) fires once. A layer held still (flag 0x10) never passes. In normal play
   (gOptions.halfRate 1, 30 frames a second) the step is twice speed. A looping animation that wraps past its end this
   step also passes the frames from its loop start. Called by every motion event (MotEvent_Footstep and the rest).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed) {
    CharMotionTrack *l = (CharMotionTrack *)((u8 *)o + layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (gOptions.halfRate == 1) {
        speed *= 2.0f;
    }
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

/* Does nothing. The G-Mutant's hit effects and an effect table use it as the step for effects that need none.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void effect_family_noop(void) {
}

/* Each frame of a sound helper in one scenario's rooms (scenario_callbacks_f1.c): finds the first live room model whose
   kind is D_0023A794[unk4] and follows it. While that model's y is below 1,117 game units (0x45D) it plays sound 0x2E
   or 0x2F (one of the two at random) where the model is, every 2 seconds (60 frames). With no such model it frees
   itself.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void update_periodic_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->act[0]) {
    case 0:
        for (target = gRoomModelList; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_0023A794[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->act[0] = 2;
            break;
        }
        p->target = target;
        p->timer0 = 0;
        p->act[0]++;
    /* Falls through from step 0. Every 2 seconds, while the model's y is low enough, play one of the two sounds. */
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (p->timer0 == 0) {
            if (pos[1] < (f32)0x45D) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(pos, 0x2E);
                } else {
                    request_bank2_sound_remapped(pos, 0x2F);
                }
                p->timer0 = 0x3C;
            }
        } else {
            p->timer0--;
        }
        break;
    case 2:
        Task_Free(p);
        break;
    }
}

/* Each frame of a sound helper in one scenario's rooms (scenario_callbacks_f1.c): finds the first live room model whose
   kind is D_0023A798[unk4] and follows it, playing sound 0x72 where it is each time the model moves across z = 0 going
   forward (from 0 or below to above 0). With no such model it frees itself.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void update_z_crossing_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->act[0]) {
    case 0:
        for (target = gRoomModelList; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_0023A798[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->act[0] = 2;
            break;
        }
        p->target = target;
        p->act[0]++;
        ((EffectFollow *)p)->lastPos = target->pos;
    /* Falls through from step 0. Play the sound when the model crosses z = 0. */
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (target->pos.z > 0.0f && ((EffectFollow *)p)->lastPos.z <= 0.0f) {
            request_bank2_sound_remapped(pos, 0x72);
        }
        ((EffectFollow *)p)->lastPos = target->pos;
        break;
    case 2:
        Task_Free(p);
        break;
    }
}

/* Runs the actor's step for its type (player, NPC, enemy...) from one of two tables: D_006D5300 in offline play when
   the actor's flag at unkF4[0xC] is set, D_006D52D0 otherwise. The game runs it from an actor table.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void dispatch_work_class_callback_through(DrawObjFull *o) {
    if (is_session_offline() == 1 && o->unkF4[0xC] != 0) {
        D_006D5300[o->type](o);
    } else {
        D_006D52D0[o->type](o);
    }
}

/* Marks the chosen answer of a question on screen: in message msg of the loaded message pack it finds the colour tags
   ("<cN>") in the first 64 bytes and makes the sel-th one colour 1 and the others colour 7, stopping after tags tags.
   Job_AskThreeChoicesThenReply calls it while the player picks one of three answers.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void patch_selected_color_markup(s32 msg, s32 sel, s32 tags) {
    s32 left = 0x40;
    u8 *pack = gMsgPack[0];
    s32 seen = 0;
    PackEntry *table = (PackEntry *)(pack + 4);
    PackEntry *e;
    s8 *p;

    if (table->offset != 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: built in two steps
           for the original's operand order. */
        e = (PackEntry *)(msg * sizeof(PackEntry));
        e = (PackEntry *)((s32)e + (s32)table);
        if (e->count != 0) {
            p = (s8 *)(pack + *(s32 *)(pack + e->offset + 4));
            for (; !NoTagsLeft(tags) && left-- != 0; p++) {
                if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
                    if (sel == seen++) {
                        p[2] = '1';
                    } else {
                        p[2] = '7';
                    }
                    tags--;
                }
            }
        }
    }
}

/* When a room loads: makes the light effect for room light i, from the room's light record D_00363310[i]. It copies the
   record's flags: 1 and 2 draw options, 4 scroll its texture with the camera, 8 blink (two counts and a speed), 0x10
   sit at the camera, 0x20 fade with the camera's distance. Nothing happens when the room has no lights or i is past the
   last.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void RoomLight_StartEffect(s32 i) {
    LightFx *p;
    RoomLight *l;
    s32 k;
    u8 *blink;

    if (D_003639A0[0] == 0) {
        return;
    }
    if (i > D_003639A0[0]) {
        return;
    }
    /* The light record and a free effect; no effect free: no light. */
    l = &D_00363310[i];
    if ((p = (LightFx *)Effect_Alloc(NULL, 1, 0)) == NULL) {
        return;
    }
    p->active = 1;
    p->update = RoomLight_UpdateEffect;
    p->unk4 = 0;
    p->draw = Actor_DrawByKind;
    p->ofs[0] = 0;
    p->ofs[1] = 0;
    p->ofs[2] = 0;
    p->timer = 0;
    p->period = 0;
    p->blinkA = 0;
    for (k = 0; k < 32; k++) {
        ((s16 *)p->frames)[k] = 0;
    }
    /* Draw options, from the record's flags 1 and 2. */
    p->flags = 0xC3D3;
    if (l->flags & 1) {
        p->flags |= 0x800;
        if (l->flags & 2) {
            p->flags |= 0x1000;
        }
    }
    p->unk23A = 0;
    p->unk228 = 0;
    p->unk22C = 0;
    if (l->flags & 4) {
        p->unk23A = 1;
    }
    if (l->flags & 0x10) {
        p->unk23A = 0x10;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original sets the
       flag through its address, formed before the test. */
    blink = (u8 *)&p->blink;
    *blink = 0;
    /* A blinking light: its two blink counts, how fast each steps, the start delay and the period. */
    if (l->flags & 8) {
        p->stepA = 1.0f / l->blink[0];
        p->stepB = 1.0f / l->blink[1];
        p->countA = l->blink[0];
        p->countB = l->blink[1];
        *blink = 1;
        p->delay = l->unk1C;
        p->timer = l->unk7;
        p->period = l->unk7;
    }
    p->blinkA = 0;
    p->blinkB = 0;
    p->group = l->unk3 + 1;
    p->mtxId = l->mtx;
    p->kind = l->kind;
    p->unk23C = l->unk8;
    p->unk23E = l->unkA;
    p->def = (LightDef *)D_0036397C;
    p->unk198 = l->unk20[0];
    p->unk19C = l->unk20[1];
    p->light = l;
    /* Follow the room part's matrix, or keep its own one (a light at the camera). */
    if (!(p->unk23A & 0x10)) {
        p->mtx = (Mat44 *)(*(u8 **)((u8 *)&gOptions + VER(0x68, 0x78)) + (p->mtxId << 6));
    } else {
        flmatInit((f32 *)&p->own);
        p->mtx = &p->own;
        p->flags |= 0x10000;
    }
    p->index = i;
}

/* When a room finishes loading (Room_FinishLoading, Msg_LoadResources): starts the room's moving textures, its colour
   programs and a light effect for each room light. With debug checks on (D_0023BB98 1) or D_0023BB94 set, it turns
   every bit of the script mask on, so every light shows.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Scenario_StartRenderWorkers(void) {
    s32 i;

    Room_StartTextureEffects();
    Room_StartColourEffects();
    for (i = 0; i < D_003639A0[0]; i++) {
        RoomLight_StartEffect(i);
    }
    if (D_0023BB98 == 1 || D_0023BB94 != 0) {
        gWorldState.scriptGlobalMask = -1;
    }
}

/* When a room loads: for each of its texture records (D_00363910) makes a worker that flips an animated texture's
   frames (Material_AnimateFrames; kind 0x80 and up), or asks for a movie texture (EffectMovie_Request) and hooks the
   first one to its material. Kind 0xFF is an empty record.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Room_StartTextureEffects(void) {
    s32 i;
    RoomFx *f;
    Obj250L *p;
    s32 done = 0;
    u16 tex;
    u8 *e;

    for (i = 0, f = D_00363910; i < D_0036399C[0]; i++, f++) {
        if (f->kind == 0xFF) {
            continue;
        }
        if (f->kind & 0x80) {
            if ((p = Effect_SpawnWithOwner(NULL, Material_AnimateFrames, 0, 1)) != NULL) {
                u8 *q = (u8 *)p;

                q[0x13B] = f->kind & 0x7F;
                q[0x13F] = q[0x13D] = f->unk1;
                q[0x13E] = f->unk2;
                q[0x13C] = f->unk3;
                p->timer2 = f->unk4;
            }
        } else {
            EffectMovie_Request(1);
            if (done == 0) {
                tex = *(u16 *)(D_00389750 + 0x502C + f->kind * 2);
                e = gMaterials[tex];
                *(s32 *)(e + 0x44) = rescache_lookup_current(0xFF0);
                done++;
            }
        }
    }
}

/* When a room loads: makes a hidden worker for each of the room's colour records (D_003632F0) that runs its colour
   program (ColorProg_TickGlobal), and gives it its group and start values.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Room_StartColourEffects(void) {
    s32 i;
    RoomFx2 *f;
    Obj250L *p;
    s32 k;

    for (i = 0, f = D_003632F0; i < D_003639A4[0]; i++, f++) {
        p = Effect_SpawnWithOwner(NULL, ColorProg_TickGlobal, 0, 1);
        if (p != NULL) {
            u8 *q = (u8 *)p;

            p->active = 1;
            p->visible = 0; /* not drawn */
            p->timer0 = 0;
            p->timer1 = 0;
            p->timer2 = 0;
            p->unk1FF = i;
            for (k = 0; k < 32; k++) {
                ((s16 *)(q + 0xF0))[k] = 0;
            }
            q[0x32] = f->unk2 + 1;
            p->unk1F4 = D_0036397C;
            *(f32 *)(q + 0x190) = f->unk4[0];
            *(f32 *)(q + 0x194) = f->unk4[1];
        }
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built at optimization level
   4 (5 of 288 words differ without it, checked with tools/try.py). */
#pragma push

#pragma optimization_level 4

/* Each frame of a room light's effect, from RoomLight_StartEffect. Step map: it shows only while its bit (the number of
   the room matrix it follows) of the script mask (gWorldState.scriptGlobalMask, which the room script's ops turn on and
   off) is set, or while an event scene plays (D_0048BF88). The first frame (state 0, step 0) puts it back at its
   offset, full size, no turn, full colour. Every frame it then plays its keyed channels (place, size, colour over
   time), scrolls its texture with the camera (flag 1), sits at the camera (flag 0x10), blinks (two counters stepping
   its texture, after a start delay in frames, 30 a second), and fades by the camera's distance (light flag 0x20; hidden
   when out of range).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void RoomLight_UpdateEffect(Obj250L *p0) {
    LightFx *p = (LightFx *)p0;
    s32 *dl;
    s32 i;
    LightDef *d = p->def;
    RoomLight *l;
    LightPart *e;
    f32 f;
    f32 a;
    f32 b;
    f32 v[3];
    f32 w[3];
    Mat44 m;

    if ((gWorldState.scriptGlobalMask & (1 << p->mtxId)) || D_0048BF88[0] != 0) {
        p->active = p->visible = 1;
    } else {
        p->active = p->visible = 0;
    }
    if (p->active == 0) {
        return;
    }
    /* The first frame: keep it hidden and read its program's length. */
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 0; /* not drawn */
        p->flags |= 0x8000;
        p->unk1F8 = p->def->unk18;
    case 1:
        break;
    default:
        goto end;
    }
    /* Reset it: at its offset, full size, no turn, full colour. */
    switch (p->step) {
    case 0:
        p->visible = 1; /* drawn */
        p->step++;
        p->pos[0] = p->ofs[0];
        p->pos[1] = p->ofs[1];
        p->pos[2] = p->ofs[2];
        p->scale[0] = 1.0f;
        p->scale[1] = 1.0f;
        p->scale[2] = 1.0f;
        p->rot[0] = 0;
        p->rot[1] = 0;
        p->rot[2] = 0;
        p->unk234 = 0;
        p->col[3] = 1.0f;
        p->col[0] = 1.0f;
        p->col[1] = 1.0f;
        p->col[2] = 1.0f;
        p->unk21C = 0.0f;
        p->unk218 = 0.0f;
        p->unk220 = 1.0f;
        p->unk224 = 1.0f;
        p->unkC0[0] = 0.0f;
        p->unkC0[1] = 0.0f;
        p->unkC0[2] = 0.0f;
        p->unk230 = 0.0f;
    case 1:
        break;
    default:
        goto end;
    }
    /* Play its channels (place, size, colour) for this frame. */
    if (p->group != 0) {
        for (i = 0; i < d->groups[p->group - 1].n; i++) {
            e = &d->parts[d->groups[p->group - 1].first + Identity_S32(i)];
            Effect_StepKeyedChannel(p, d, e->c, e->b, e->a);
        }
    }
    p->col[3] *= p->unk198;
    p->col[0] *= p->unk19C;
    p->col[1] *= p->unk19C;
    p->col[2] *= p->unk19C;
    /* Scroll its texture with the camera. */
    if (p->unk23A & 1) {
        v[2] = 0.0f;
        v[1] = 0.0f;
        v[0] = 0.0f;
        if (p->mtx != NULL) {
            flmatGetTrans(v, (f32 *)p->mtx);
        }
        v[0] += p->pos[0];
        v[1] += p->pos[1];
        v[2] += p->pos[2];
        Camera_GetScrollUV(p->unk23C / 16.0f, p->unk23E / 16.0f, v, &a, &b);
        p->unk228 = a;
        p->unk22C = b;
    }
    if (p->unk23A & 0x10) {
        p->pos[0] = 0.0f;
        p->pos[1] = 0.0f;
        p->pos[2] = 0.0f;
        flmatSetTrans((f32 *)&p->own, gCameraPos[0], gCameraPos[1], gCameraPos[2]);
    }
    /* Blink: wait out the start delay, then step the two blink counters each period. */
    if (p->blink != 0) {
        if (*(dl = &p->delay) != 0) {
            (*dl)--;
            goto end;
        }
        if (p->timer <= 0) {
            p->timer = p->period;
            if (++p->blinkA >= p->countA) {
                p->unk228 = 0.0f;
                p->blinkA = 0;
                if (++p->blinkB >= p->countB) {
                    p->unk22C = 0.0f;
                    p->blinkB = 0;
                } else {
                    p->unk22C += p->stepB;
                }
            } else {
                p->unk228 += p->stepA;
            }
        }
        p->timer--;
    }
    l = p->light;
    /* Fade by the camera's distance; hide it when the camera is out of range. */
    if (l->flags & 0x20) {
        if (p->mtx != NULL) {
            flmatCopy((f32 *)&m, (f32 *)p->mtx);
            add_matrix_translation_xyz(p->pos[0], p->pos[1], p->pos[2], (f32 *)&m);
            w[0] = m.m[3][0];
            w[1] = m.m[3][1];
            w[2] = m.m[3][2];
        } else {
            w[0] = p->pos[0];
            w[1] = p->pos[1];
            w[2] = p->pos[2];
        }
        f = camera_halfspace_ramp(l->range[0], l->range[1], w);
        if (!f) {
            p->visible = 0; /* not drawn */
            return;
        }
        p->visible = 1; /* drawn */
        p->col[3] *= f;
    }
end:
    Effect_ShowFromMask(p0);
}

#pragma pop

/* Each frame of a burst effect from Effect_SpawnBurst72To75: runs the step for its action number from the table
   jtbl_006D53C8.
   Games: Both games.
   Versions: Japanese. */
void func_00547F30(Thing *t) {
    jtbl_006D53C8[t->act[0]](t);
}

/* Each frame of a thing: runs the step for its action number from the table jtbl_006D5480. Nothing in our C names it.
   Games: Both games.
   Versions: Japanese. */
void func_005488B0(Thing *t) {
    jtbl_006D5480[t->act[0]](t);
}

/* Starts a small effect from an effect table: hidden, in action 1, its forward speed cut by a fifth for each step of
   its number unk5 (0.2 times unk5), a random value kept at 0x234, then its first wait step (Effect_WaitThenShow).
   Games: Both games.
   Versions: Japanese. */
void func_005488D0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->visible = 0; /* not drawn */
    t->forward[0] *= 1.0f - kPointTwo * (f32)(u32)t->unk5;
    FIELD(t, s32, 0x234) = random_number(1);
    Effect_WaitThenShow(t);
}

/* When an enemy grabs the player: sets the struggle count to 127 (the presses it takes to break free), sets status bit
   1, starts the shake timer at 2 seconds (60 frames) and puts the player in action 1, step 0xD7 (held). The game runs
   it from an action table.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Player_StartGrabbed(DrawObjFull *o) {
    o->unkCDD = 0x7F;
    set_status_bit_or_start_poison(o, 1);
    o->timer0 = 0x3C;
    ENTER_ACTION_ONE(o, 0xD7);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Every frame while an enemy holds the player: shakes the pad every 2 seconds (60 frames) and takes this frame's button
   presses off the struggle count; once a press lands it goes on to step 0xD8. Answers 0 (no other action started).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Player_GrabbedMash(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (o->timer0 != 0) {
        o->timer0--;
    } else {
        Player_StartVibration(o, 6);
        o->timer0 = 0x3C;
    }
    /* A press landed: on to the next part of the grab. */
    if (metric != Player_ReduceMashCount(o)) {
        ENTER_ACTION_ONE(o, 0xD8);
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    return 0;
}

/* Every frame of the grab's next part (step 0xD8): shakes the pad every 2 seconds (60 frames) and takes presses off the
   struggle count; when it reaches 0 and the animation reaches its marked frame (event flag 0x40), it clears player flag
   0xF and goes on to step 0xD9, the break free. Answers 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Player_GrabbedBreakFree(DrawObjFull *o) {
    if (o->timer0 != 0) {
        o->timer0--;
    } else {
        Player_StartVibration(o, 6);
        o->timer0 = 0x3C;
    }
    if (Player_ReduceMashCount(o) <= 0) {
        if (o->motionTracks[0].event & 0x40) {
            PlayerFlag_Put(0xF, 0, o->kind);
            ENTER_ACTION_ONE(o, 0xD9);
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    }
    return 0;
}

/* Does nothing and answers 0: an empty control check in an action table.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_0054E960(void) {
    return 0;
}

/* Does nothing and answers 0: an empty control check in an action table.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_0054E970(void) {
    return 0;
}

/* Does nothing and answers 0: an empty control check in an action table.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_0054E980(void) {
    return 0;
}

/* After a grab ends: the character plays its getting-up animation (D_006D54C0, blended in over 10 frames) while walls
   and hits do not touch it, then goes back to standing in action 1. Each act[2] step is commented below. The game runs
   it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_RecoverFromGrab(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D54C0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c. */
/* Each frame of a short effect stuck to a target's bone (Effect_SpawnAtTargetBone): the first frame places it at its
   offset and shows it; then it moves each part along its program and pulls each part shown 15 game units toward the
   camera, so it draws in front of the body. Its clock (timer1) drops by 2 a frame (60ths of a second); below 0 the
   effect is freed.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void update_camera_adjusted_effect(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    u8 r;
    s32 i;

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->visible = 1; /* drawn */
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
    /* Falls through from step 0. Run the clock; when it runs out, free the effect. */
    case 1:
        p->timer1 -= 2;
        if (p->timer1 < 0) {
            if (p->flags & 0x2000) {
                Effect_ReleaseParts(p);
            }
            Effect_Free(p);
            break;
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            part = table->parts[i];
            r = Effect_SamplePartPose(p, part, table->ids[i]);
            p->unkF4[i] = r;
            if (r != 0) {
                Effect_PushPartTowardCamera(p, part, 15.0f);
            }
        }
        p->timer2 += 2;
        break;
    case 2:
        break;
    }
}

/* Each frame of a melee weapon's swing object (Shot_Update): the first frame shows it; the second frame, when the swing
   touched something (touch 1 or 2 holds a type and index), marks the hit (contact flag 1, timer3 1) for the hit code;
   when it touched nothing it plays the weapon's swing sound (D_006E5946, 0x100 up in the sound bank).
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the byte store at +0x116 goes
   through an integer address (a repeated FIELD() makes an address register).
   Games: Both games.
   Versions: Japanese. */
void Weapon_StepShowAndHit(DrawObjFull *o) {
    s8 w = ItemSlot_GetWeapon(o->kind);

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1; /* drawn */
        break;
    case 1:
        o->act[0]++;
        if (o->touched != 0 && ((o->touch1Type != 0xFF && o->touch1Index != 0xFF) ||
                                           (o->touch2Type != 0xFF && o->touch2Index != 0xFF))) {
            *(u8 *)((s32)o + 0x116) = 0;
            o->contactFlags |= 1;
            o->timer3 = 1;
        } else {
            Sound_StartFromBank(o, D_006E5946[w].v + 0x100, 0);
        }
        break;
    }
}

/* Does nothing and answers 0 ("no other action"); nothing in our C names it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 actor_action_two_default_zero_stub(void) {
    return 0;
}

/* A control check for a character's action: answers 1 (another action started) when the player character steps into a
   zone or goes idle (Char_CheckZonesAndIdle), or when, after the animation's break-off frame (motionPassed 0x80), a
   button in mask 0xB3F (moving, running, the action button, using an item and two more) is held and
   Char_StepReadyWeapon starts a new action. Else 0. Char_CanBreakOffAction is the same code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_MayBreakOffAction(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* A control check for a character's action: answers 1 when the player character steps into a zone or goes idle, or when
   it holds a weapon and presses forward or back; then it starts action 2, step 1 (moving with the weapon ready).
   Otherwise lets Char_StepReadyWeapon look at the buttons and answers 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Char_StartAction2Step1OnControl(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if ((u16)o->weaponKind != 0 && (o->ctrl.cur & (CTRL_FORWARD | CTRL_BACK))) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    Char_StepReadyWeapon(o);
    return 0;
}

/* The same check as Char_MayBreakOffAction, kept as a second copy in the game: answers 1 when the player character
   steps into a zone or goes idle, or after the break-off frame a button in mask 0xB3F starts a new action.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CanBreakOffAction(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Answers 1 when the character carries the wrench (item 0x198, ITEM_WRENCH) in a live item slot. A wrench slot whose
   item has gone (not active) is taken out of the inventory and the rest tidied; then it answers 0. Called by
   Char_StartOwnSpecialStep.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Char_HasItem198(DrawObjFull *o) {
    u8 slot = Char_FindItemSlot(o, ITEM_WRENCH);

    if (slot == 0) {
        return 0;
    }
    if (gRoomItems[slot].active == 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    return 1;
}

/* Each frame of a thing: runs the step for its action number from the table jtbl_006D5BD8. Nothing in our C names it.
   Games: Both games.
   Versions: Japanese. */
void func_0055F560(Thing *t) {
    jtbl_006D5BD8[t->act[0]](t);
}

/* A job step (a job: a small task the game runs for a character, step by step): asks for the room item slot args[2] for
   o for 10 seconds (300 frames), so two players cannot use one thing at once, then waits for the answer. o got it: step
   3. Somebody else has it: step 2, with a message for our own player (not a computer character).
   Name: worked out from what it does.
   How the games differ: File 1 shows message args[4] only when args[0] is 10; File 2 shows message args[3] unless it is
   -1.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the claim slot is read into a
   local before the first test (the original loads it in the branch delay slot).
   Games: Both games.
   Versions: Japanese. */
void InteractionJob_ClaimItemSlot(Job *job, DrawObjFull *o) {
    s32 slot = job->args[2];

    if (*(s8 *)&job->unk5 == 0) {
        Claim_TakeOrRelease(slot, 1, 300, o->kind);
        (*(s8 *)&job->unk5)++;
        job->unk7[1] = 1;
        return;
    }
    switch (Claim_WhoHolds(slot, o->kind)) {
    case 0:
        job->step = 2;
        job->unk5 = 0;
#ifdef VERSION_F2
        if (o->isNpc == 0 && job->args[3] != -1) {
            TimedText_ShowMode0WithPriority(job->args[3], 0x3C, 0);
        }
#else
        if (o->isNpc == 0 && job->args[0] == 10) {
            TimedText_ShowMode0WithPriority(job->args[4], 0x3C, 0);
        }
#endif
        break;
    case 1:
        job->step = 3;
        job->count = 1;
        break;
    case 2:
        break;
    }
}

/* Answers 1 when the four digits entered on a code lock (bytes 0x14, 0x16, 0x18 and 0x1A of task) match the four of
   code, else 0. Player_IsBusy uses it. compare_four_task_digit_bytes_code is the same code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Job_DigitsMatchCode(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Shows message msg of the loaded message pack (gMsgPack) as up to two lines at the bottom of the screen (x 0x50, y
   0x17C and 0x198 pixels, size 0x18), in colour color and mode mode, then sets the script flags tied to the message
   (Room_ApplyScriptFlagRow). Used for prompts such as Prompt_ShowMessage and the dial lock.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode) {
    s32 *p;
    s32 n;

    if (((PackEntry *)(gMsgPack[0] + 4))->offset != 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: one pointer holds
           the entry and then its line offsets, and the entry's address is built in two steps; this gives the
           original's registers and operand order. */
        p = (s32 *)(msg * sizeof(PackEntry));
        p = (s32 *)((s32)p + (s32)(gMsgPack[0] + 4));
        n = ((PackEntry *)p)->count;
        p = (s32 *)(gMsgPack[0] + ((PackEntry *)p)->offset);
        if (n--) {
            create_text_message_unless_suppressed(mode, 0x50, 0x17C, color, 0x18, gMsgPack[0] + p[0]);
            if (n != 0) {
                create_text_message_unless_suppressed(mode, 0x50, 0x198, color, 0x18, gMsgPack[0] + p[1]);
            }
        }
        Room_ApplyScriptFlagRow(0, msg);
    }
}

/* Shows vol lines of the text table ch, for file frames, with priority 0.
   Both games. */
// src: MH1 0x001009B0
/* Shows vol lines of text table ch, item file (str_play_sub with pause 0). Nothing in our C calls it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void str_play_vol(int ch, int file, int vol) {
    str_play_sub(ch, file, vol, 0);
}

/* Each frame of a sliding room object (a moving wall or shelf): counts its wait (timer0, frames, 30 a second) down
   while it slides along x; when the wait runs out it goes to step 3 with contact flag 1 set (it has stopped).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Slider_StepMove(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the s16 temporary gives
       the original's sign re-extension of the decremented halfword. */
    s16 t = o->timer0 - 1;

    o->timer0 = t;
    if (t < 0) {
        o->act[1] = 3;
        o->act[2] = 0;
        o->unkF4[0x21] |= 1;
    } else {
        integrate_slider_velocity(o);
        Slider_MoveAlongX(o);
    }
}

/* Each frame of a sliding room object's pause: counts its wait down, then starts it sliding back along x at 5.75 game
   units a frame, plays sound 0x7A where it is, and gives it 16 seconds (480 frames) for the move.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void begin_positive_x_return_after_pause(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the s16 temporary gives
       the original's sign re-extension of the decremented halfword. */
    s16 t = o->timer0 - 1;

    o->timer0 = t;
    if (t < 0) {
        o->act[1]++;
        o->vel[0] = 5.75f;
        o->accel[0] = 0.0f;
        o->moveScale = 5.75f;
        o->pushLocal[0] = 0.0f;
        o->timer0 = 0x1E0;
        request_bank2_sound_remapped(o->pos, 0x7A);
    }
}

/* Each frame of a sliding room object's move back: slides it along x, and once x reaches its end (the float at 0x508)
   sets it exactly at its home spot (gSlidingModelHome) and ends the move (action 3).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void advance_positive_x_return_and_snap(DrawObjFull *o) {
    integrate_slider_velocity(o);
    Slider_MoveAlongX(o);
    if (!(o->pos[0] < FIELD(o, f32, 0x508))) {
        o->act[0] = 3;
        o->act[1] = 0;
        *(Vec3 *)o->pos = gSlidingModelHome;
    }
}

/* Sets byte 0x40 of an enemy set (a group of enemies the room places) to value. In an online game it also sends the
   change to the other players (message 0x39, 4 bytes), and leaves a scripted set alone. The route code calls it when it
   takes a set off its route.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void EnemySet_SetByte40AndSend(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x39;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = value;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->unk3B[5] = value;
}

/* Sets byte 0x39 of an enemy set the same way as EnemySet_SetByte40AndSend, with message 0x34. Nothing in our C calls
   it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void write_record39_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x34;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->unk39 = value;
}

/* Sets an enemy set's hidden step (byte 0x2A) the same way as EnemySet_SetByte40AndSend, with message 0x32.
   EnemySet_PlaceInRoom calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void write_record2a_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x32;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->hiddenStep = value;
}

/* Runs the actor's step for its type from one of two tables: one in offline play when the actor's flag at unkF4[0xC] is
   set, the other otherwise. The game runs it from an actor table.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: each game has its own two tables (File 1 D_006D6600/D_006D65A0, File 2 D_0074DEA0/D_0074DE40).
   Games: Both games.
   Versions: Japanese. */
void dispatch_guest_callback_category(DrawObjFull *o) {
    if (is_session_offline() == 1 && o->unkF4[0xC] != 0) {
#ifdef VERSION_F2
        D_0074DEA0[o->type](o);
#else
        D_006D6600[o->type](o);
#endif
    } else {
#ifdef VERSION_F2
        D_0074DE40[o->type](o);
#else
        D_006D65A0[o->type](o);
#endif
    }
}

/* Answers 1 when the four digits entered on a code lock match the four of code (the same code as Job_DigitsMatchCode).
   The code-entry menus call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 compare_four_task_digit_bytes_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* When the G-Mutant dies: sets our event flag 0x28, but only in scenario 0x23, room 0x20.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void set_flag28_only_for_scenario23(void) {
    if (gOptionsScenario[0] == 0x23) {
        if (gOptionsRoom[0] == 0x20) {
            EvFlag_PutAsOurs(0x28, 1);
        }
    }
}

/* A job: takes item 0x34C2 out of its player's inventory (used up), then ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void consume_inventory_content34C2(Job *j) {
    Char_ConsumeItemById(&gPlayers[j->player], 0x34C2);
    Job_Clear(j);
}

/* A job: clears player flag args[0] for its player, then ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ClearPlayerFlag(Job *j) {
    PlayerFlag_Put(j->args[0], 0, j->player);
    Job_Clear(j);
}

/* A job: sets player flag args[0] for its player, then ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_SetPlayerFlag(Job *j) {
    PlayerFlag_Put(j->args[0], 1, j->player);
    Job_Clear(j);
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_event_sets_f2.c. */
/* Every frame, for a character using motion set 3 (MotionEvents_Dispatch): plays the footsteps, sounds, attacks and
   effects tied to frames of the animation playing (unk212; 0x65 to 0x68 and others) and of the second one (unk1F2), as
   each frame passes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_Set3(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x6E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x130:
        MotEvent_Sound(0x16, o, 2, 3, speed);
        MotEvent_Attack(0x1E, o, 0, 0x7A, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x133:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        request_sound_on_frame_crossing(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0xC, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motion_set9_and_room_records_f2.c. */
/* Every frame, for a character using motion set 9: plays the footsteps, sounds and effects tied to frames of its
   animations, as MotionEvents_Set3 does for set 3.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_Set9(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0xB1, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x16, o, 1, speed);
        MotEvent_Footstep(0x30, o, 1, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* When an event scene starts a camera cut (Msg_RunCameraCuts): resets the cut's clock, then for each entry of the
   camera data gives the 12 channels (place, aim and the rest) their key lists: each entry's mask names its channel (bit
   5 + channel). The cut ends at channel 1's last key time.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void install_camera_chunk_channels(u8 *data) {
    CutEntry *entry;
    u32 mask;
    u32 keyCount;
    u32 size;
    CutKey *keys;
    u32 i;
    u32 channel;
    u32 count;
    u32 n;

    gMsgCut.time = 0.0f;
    gMsgCut.on = 1;
    count = ((CutChunk *)data)->entryCount;
    data += 0x24;
    for (i = 0; i < 12; i++) {
        gMsgCut.keys[i] = NULL;
    }
    for (n = 0; n < count; n++) {
        entry = (CutEntry *)data;
        mask = entry->mask;
        keys = entry->keys;
        keyCount = entry->keyCount;
        size = entry->size;
        for (channel = 0; channel < 12; channel++) {
            if (mask & (0x20 << channel)) {
                gMsgCut.keys[channel] = keys;
                if (channel == 1) {
                    gMsgCut.end = keys[keyCount - 1].time;
                }
                break;
            }
        }
        data += size & ~3;
    }
}

/* Does nothing: the step for collision helper type 10 in an actor table.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void collision_proxy_type_ten_empty_original(void) {
}

/* Step of a collision helper (an invisible box tied to an actor): when its actor is a player that this console
   controls, starts job 9 in slot 8 for that player and keeps the helper's byte 0x40 in D_00387F50.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void collision_proxy_request_class_zero_actor(DrawObjFull *proxy) {
    DrawObjFull *a = (DrawObjFull *)proxy->model;

    if (a->type == ACTOR_TYPE_PLAYER) {
        if (is_locally_controlled_actor(a)) {
            install_job(8, 9, D_006D67C4[0],
                                                                                              a->kind);
            D_00387F50[0] = FIELD(proxy, u8, 0x40);
        }
    }
}

/* Sets the three numbers at 4, 8 and 0xC of the material entry for o's model (used as a size for x, y and z). The model
   work code calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z) {
    u8 *e = gMaterials[FIELD(FIELD(o, void *, 0x34), u16, 0x8)];

    FIELD(e, f32, 0x4) = x;
    FIELD(e, f32, 0x8) = y;
    FIELD(e, f32, 0xC) = z;
}

/* Makes effect 1 at pos (a contact effect from Effect_SpawnContactByKind), with variant number variant, following a
   copy of basis when one is given, and starts its parts.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 copies the place in one move and reads the two definition pointers only when it starts
   the parts.
   Games: Both games.
   Versions: Japanese. */
void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant) {
    Obj250L *p;
    void *table[2];
    void *def;
    void *parts;

    if ((p = Effect_AllocForId(1)) != NULL) {
        Effect_SelectVariant(p, 1, -1);
        Effect_FindDefinition((s32)p, table, (u16)p->unk206);
#ifndef VERSION_F2
        def = table[0];
        parts = table[1];
#endif
        p->active = 1;
        p->update = Effect_UpdateStandard;
        p->unk4 = variant;
        p->draw = Effect_DrawQueuedPart;
#ifdef VERSION_F2
        *(Vec3 *)p->ofs = *(Vec3 *)pos;
#else
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
#endif
        p->mtx = NULL;
        if (basis != NULL) {
            flmatCopy((f32 *)&p->mtxCopy, (f32 *)basis);
            p->mtx = &p->mtxCopy;
        }
        p->flags = 0x1A193;
#ifdef VERSION_F2
        Effect_InitParts(p, table[0], table[1], -0xF);    /* File 2 reads the two pointers only here */
#else
        Effect_InitParts(p, def, parts, -0xF);
#endif
    }
}

/* When a player's shot or blow hits something: builds the direction the hit effect faces (kind 1: facing the hit
   surface; kind 2: facing back along the shot) and makes the hit effect. On a floor marked 0x81 (both bits) it makes
   the table hit with sound 1 game unit above pos instead. Only for an owner whose kind is 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm,
        f32 *vel, u8 floorKind) {
    f32 up[3];
    f32 eye[3];
    Mat44 m;

    if (h->owner != NULL && h->owner->kind == 0) {
        switch (h->basisKind) {
        case 1:
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            Mat_MakeBasisZAxisZY(&m, nrm, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                (Character *)h->owner, (f32 *)&m, &h->pos, h->effectKind);
            break;
        case 2:
            Vec3_Add(eye, pos, vel);
            up[0] = 0.0f;
            up[1] = 0.0f;
            up[2] = 1.0f;
            flmatMakeLookAt(&m, eye, pos, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            if ((floorKind & 0x81) == 0x81) {
                *(Vec3 *)up = *(Vec3 *)pos;
                up[1] += 1.0f;
                Effect_SpawnTableHitWithSound(
                    h->owner, 0, up, h->effectKind);
            } else {
                spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                    (Character *)h->owner, (f32 *)&m, (Vec3 *)pos, h->effectKind);
            }
            break;
        }
    }
}

/* Each frame of a falling particle's wait: when its wait (frames) runs out it shows it, moves it up to 7 game units at
   random each way, gives it a random spin and a y speed of 5 to 20 game units a frame, and starts its fall (step 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Eff_StepSpinShrinkFade(Obj250L *p) {
    SpinFadeEffect *e = (SpinFadeEffect *)p;

    if (--e->timer <= 0) {
        e->visible = 1; /* drawn */
        e->step = 1;
        e->pos.x = (e->base.x + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.y = (e->base.y + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.z = (e->base.z + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->base = e->pos;
        e->rot[0] = e->spinX = random_number(1);
        e->rot[1] = e->spinY = random_number(1);
        e->rot[2] = e->spinZ = random_number(1);
        build_matrix_from_rotation_and_position((Enemy *)e);
        e->vel[0] = 0.0f;
        e->vel[1] = 5.0f + (f32)(random_number(1) & 0xF);
        e->vel[2] = (f32)(random_number(1) & 0x7F) / 10.0f;
        e->seed = random_number(1);
        e->acc[0] = 0.0f;
        e->acc[1] = D_00239D20;
        e->acc[2] = 0.0f;
        e->timer = 3;
        e->fade = D_00239D24;
    }
}

/* Moves the character's chest bones (24 and 26) up or down for breathing during an event scene: phase 0 eases from the
   first key to the second over breathTimer frames, 1 holds the second, 2 eases back. Only the normal form during an
   event scene (D_0048BF88).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_LerpBreathNodes(Character *o, s32 step,
        u8 phase) {
    BreathKey *k;
    BreathJointMat **joints;
    u32 dur;

    if (o->form == 0 && D_0048BF88[0] != 0) {
        if ((u8)o->motionGroup != 0) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        joints = ((BreathModelView *)o->model)->joints;
        switch (phase) {
        case 0:
            dur = o->breathTimer;
            joints[24]->y = k[0].val + ((k[1].val - k[0].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        case 1:
            joints[24]->y = k[1].val;
            break;
        case 2:
            dur = o->breathTimer;
            joints[24]->y = k[1].val + ((k[0].val - k[1].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        }
        joints[26]->y = joints[24]->y;
    }
}

/* Makes effect resId at the spot of slot slot on a room item (the offset D_006D7DB0[slot], turned with the item).
   Item_SpawnSlotEffects calls it.
   Name: worked out from what it does.
   How the games differ: in File 2 the effect also follows the player the slot's id names (1 to 4), if any, and uses its
   own step.
   Games: Both games.
   Versions: Japanese. */
void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId) {
    f32 world[3];
    Obj250L *e;

    if ((e = Effect_AllocForId(resId)) != NULL) {
        Effect_SelectVariant(e, resId, 0);
        e->active = 1;
        e->visible = 0; /* not drawn */
#ifdef VERSION_F2
        e->update = func_00563720;
#else
        e->update = func_0055F870;
#endif
        e->draw = Actor_DrawByKind;
        e->kind = 0x1B;
        e->unk4 = slot;
        e->unk30 = 0;
        flmatInit(&e->mtxCopy);
        flmatCopy33(&e->mtxCopy, item->mat);
        flmatGetTrans(&e->unkC0[0x18], item->mat);
        flvecApplyMat33(world, &D_006D7DB0[slot].x, item->mat);
        Vec3_Add((f32 *)&e->unkC0[0x18], (f32 *)&e->unkC0[0x18], world);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
        e->unk1F4 = D_00363950;
#ifdef VERSION_F2
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the slot's id read as a
           halfword. */
        e->unk5 = *(u16 *)D_003967F8[item->index];
        if (e->unk5 > 0 && e->unk5 < 5) {
            e->unk_28 = &gPlayers[e->unk5 - 1];
        } else {
            e->unk_28 = NULL;
        }
#endif
    }
}

#ifndef VERSION_F2

/* A job step, once: for args[0] 0x30, 0x31, 0x33 or 0x34 gives the character one of four fixed spots to walk to (place
   in game units, heading where 0x10000 is a full turn, and how near counts as there: 200 or 210 game units) and queues
   reaction 0x18.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_InitFourTargetPoses(Job *j, Character *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        if (j->args[0] == 0x30) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10720;
            o->standHeading = 0x8000;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x31) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10500;
            o->standHeading = 0;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x33) {
            o->standPos[0] = 9416;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9469;
            o->standHeading = 0xB798;
            o->walkOn = 210.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x34) {
            o->standPos[0] = 9228;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9432;
            o->standHeading = 0x391C;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
    }
}
#endif
