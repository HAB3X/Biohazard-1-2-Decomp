/* BOTH GAMES | game > effects > effect_sampled_updates.c */
/* Effect updates that wait out a delay and then read their parts' poses every frame, the tumbling fragment, and the
   poison cloud under a character.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "effect_pool.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_effects_pool_decls.h"
#include "game_effects_decls.h"
#include "game_effects_shared_types.h"

/* The member of a sampled effect that effect.h does not name yet: the scale of its parts. */
typedef struct {
    u8 pad0[0xCC];
    f32 childScale;         /* 0xCC */
} SampleView;


/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    ChildPlace *parts[16];
} EffectSampledEffectPartTab;

/* The member of a fading effect that effect.h does not name yet: the fade level at 0x214. */
typedef struct {
    u8 pad0[0x214];
    f32 fade;
} FadeEffectView;

/* The members of a spinning effect that effect.h does not name yet: its angles and spins, its velocity and
   acceleration, and its fade level. */
typedef struct {
    u8 pad0[0x90];
    s16 rot[3];
    u8 pad96[0x98 - 0x96];
    s16 spin[3];
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];
    f32 acc[3];
    u8 padD8[0x214 - 0xD8];
    f32 fade;
} SpinView;

void Effect_AdjustPartFade(Obj250L *e, f32 delta);
void Effect_PushPartTowardCamera(f32 range, Obj250L *e, void *part);
void build_matrix_from_rotation_and_position(Obj250L *e);
f32 func_3400C0(s32 angle);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
typedef struct ChildTrackPart ChildTrackPart;
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);

extern f32 D_00239CCC;

#ifdef VERSION_F1
/* Runs one frame of the standard effect, the update most effects use: hidden for its delay, then shown at its
   offset, and each frame its parts' poses are read from their tracks.
   At the end of its time it starts again, holds, or frees itself, as its end mode says (1 free, 2 hold, else start
   again). The end mode is set when the effect is made: Effect_Spawn gives 1, and some effect starters change it. Its
   parts' records are freed with it only when the effect's switch 0x2000 is on.
   Timers: timer0 counts frames; timer1 and timer2 count in 60ths of a second, 2 a frame. File 1's standard effects
   use it: the ones Effect_SpawnStandard starts (for items, characters and floors), Effect_SpawnInZone's and others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateStandard(Obj250L *e) {
    EffectSampledEffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        /* First frame: hidden, switch 0x8000 on (what the drawing code does with it is not known yet), and keep where
           its animation data starts. */
        e->act[0]++;
        e->visible = 0; /* not drawn */
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1; /* drawn */
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            e->timer1 -= 2;
            tab = (EffectSampledEffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->unk1FF == 2) {
                    e->act[1]++;
                } else {
                    e->act[0] = 0;
                    e->act[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            Effect_ReleaseParts(e);
                        }
                        Effect_Free(e);
                    } else {
                        e->timer1 = e->unk240;
                        e->timer2 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose(e, tab->parts[i], tab->ids[i]);
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* Runs one frame of an effect like Effect_UpdateStandard whose second part gets a random roll (one of 16 steps of
   0x1000, 0x10000 a full turn) when it appears. What it looks like in the game is not known yet. No code calls it by
   name: the code that starts an effect stores it as that effect's every-frame update.
   At the end of its time it starts again, holds, or frees itself, as its end mode says (1 free, 2 hold, else start
   again; set when the effect is made).
   Timers: timer0 counts frames; timer1 and timer2 count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateWithRandomPartRoll(Obj250L *e) {
    ChildPlace *part;
    EffectSampledEffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0; /* not drawn */
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1; /* drawn */
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
        case 1:
            e->timer1 -= 2;
            tab = (EffectSampledEffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->unk1FF == 2) {
                    e->act[1]++;
                } else {
                    e->act[0] = 0;
                    e->act[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            Effect_ReleaseParts(e);
                        }
                        Effect_Free(e);
                    } else {
                        e->timer1 = e->unk240;
                        e->timer2 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (Effect_SamplePartPose(e, part, tab->ids[i]) != 0) {
                    if (i == 1) {
                        part->rot[2] = e->unk9C;
                    }
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* Runs one frame of a contact effect (Effect_SpawnContactByKind): like Effect_UpdateStandard, but all its parts get
   one random size when it appears and are moved 45 game units toward the camera; it frees itself when its time runs
   out. The size is half the sine (Angle_Sin16, func_3400C0) of a random one of 16 angles, so it lies between -0.5
   and 0.5.
   Timers: timer0 counts frames; timer1 and timer2 count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateWithRandomScale(Obj250L *e) {
    SampleView *v = (SampleView *)e;
    ChildPlace *part;
    EffectSampledEffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0; /* not drawn */
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1; /* drawn */
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
            v->childScale = func_3400C0((s16)((random_number(1) & 0xF) << 12)) / 2.0f;
        case 1:
            e->timer1 -= 2;
            tab = (EffectSampledEffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->flags & 0x2000) {
                    Effect_ReleaseParts(e);
                }
                Effect_Free(e);
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (Effect_SamplePartPose(e, part, tab->ids[i]) != 0) {
                    part->scale[0] = part->scale[1] = part->scale[2] = v->childScale;
                    Effect_PushPartTowardCamera(45.0f, e, part);
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

#endif

/* Runs one frame of an effect that shows, waits, then fades: after its delay its parts' poses are read until its
   time runs out; then it waits a number of frames its starter gives (its third timer) and fades out by a step its
   starter gives (its see-through level drops by that much each frame, from 1 solid to 0 gone) before it frees itself.
   Bursts, glints and the poison cloud under a character use it.
   Timers: timer0 counts frames; timer1 and timer2 count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   How the games differ: File 2 does not switch on the effect's switch 0x8000 when it starts (what the drawing code
   does with that switch is not known yet), and always frees its parts at the end.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateThenFadeOut(Obj250L *e) {
    FadeEffectView *v = (FadeEffectView *)e;
    EffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        if (--e->timer0 >= 0) {
            break;
        }
        e->act[0]++;
        e->visible = 1; /* drawn */
#ifndef VERSION_F2
        e->flags |= 0x8000; /* File 2 sets no flag here */
#endif
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
#ifdef VERSION_F2
        e->pos = *(Vec3 *)e->ofs; /* File 2 copies it whole */
#else
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
#endif
        if (e->unk23E & 0x80) {
            e->unk92 = random_number(1);
            e->unk23E |= 2;
        }
    case 1:
        tab = (EffectPartTab *)e->partIds;
        if (e->timer1 < 0) {
            e->act[0] = 2;
            break;
        }
        for (i = 0; i < e->nparts; i++) {
            e->unkF4[i] = Eff_SampleChildTrack(e, tab->parts[i], tab->ids[i],
                e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
        break;
    case 2:
        if (--e->timer3 < 0) {
            e->act[0] = 3;
        }
        break;
    case 3:
        v->fade -= e->unkF0;
        if (v->fade < 0.0f) {
#ifdef VERSION_F2
            Effect_ReleaseParts(e); /* File 2 always lets its parts go */
#else
            if (e->flags & 0x2000) {
                Effect_ReleaseParts(e);
            }
#endif
            Effect_Free(e);
            break;
        }
        Effect_AdjustPartFade(e, -e->unkF0);
        break;
    }
}

/* Runs one frame of a tumbling fragment (ceiling debris and the like): after its delay it starts in a random
   direction with three random spins, then moves, and each frame its speed changes by a fixed amount (its
   acceleration, set by its starter). After a number of frames its starter gives (its third timer) it fades out by
   its fade step each frame, and it ends when it has faded away (or 1000 frames, about 33 seconds, later).
   Timers: timer0 counts frames; timer1 and timer2 count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   How the games differ: File 2 does not free the fragment's parts when it ends.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateTumblingFragment(Obj250L *e) {
    SpinView *v = (SpinView *)e;
    f32 m[16];

    if (e->act[0] == 0) {
        if (--e->timer0 < 0) {
            e->visible = 1; /* drawn */
            e->act[0] = 1;
            Mtx_SetAngles(0, random_number(1) & 0xFFFF, 0, (Mat44 *)m);
            flvecApplyMat33_2(v->vel, m);
            flvecApplyMat33_2(v->acc, m);
            v->rot[0] = v->spin[1] = random_number(1);
            v->rot[1] = v->spin[2] = random_number(1);
            v->rot[2] = v->spin[0] = random_number(1);
            build_matrix_from_rotation_and_position(e);
            return;
        }
        e->visible = 0; /* not drawn */
        return;
    }
    v->rot[0] += v->spin[0];
    v->rot[1] += v->spin[1];
    v->rot[2] += v->spin[2];
    e->pos.x += v->vel[0];
    e->pos.y += v->vel[1];
    e->pos.z += v->vel[2];
    v->vel[0] += v->acc[0];
    v->vel[1] += v->acc[1];
    v->vel[2] += v->acc[2];
    build_matrix_from_rotation_and_position(e);
    if (--e->timer3 < 0) {
        v->fade -= e->unkF0;
        if (v->fade < 0.0f || e->timer3 < -1000) {
#ifndef VERSION_F2
            Effect_ReleaseParts(e);
#endif
            Effect_Free(e);
        }
    }
}

#ifdef VERSION_F1
/* Runs one frame of the poison cloud a poisoned character gives off (Effect_NewPoisonEffect): while its owner has
   poisoned mark (bit 2 of its status) and is in our room, and while the poison works this frame
   (Char_PoisonGivesOffEffect: it does only while the character walks, runs or is in some other motions), it drops a
   cloud effect (effect 7) 5 game units above the floor under the owner every 30 to 37 frames (1 to 1.2 seconds) and
   plays the owner's sound 22 (0x16). The cloud stays 90 frames (3 seconds) and then fades by 0.01 a frame (about 3
   more seconds). It frees itself when the owner is gone or no longer poisoned.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnUnderOwnerPeriodically(Obj250L *e) {
    DrawObjFull *owner = e->target;
    Obj250L *child;
    f32 pos[3];
    s32 frames;

    if (owner != NULL && (owner->status & 2)) {
        if ((Char_PoisonGivesOffEffect(owner) & 0xFF) &&
            owner->room == gOptions.room) {
            frames = e->timer0 - 1;
            e->timer0 = frames;
            if ((s16)frames < 0) {
                pos[0] = owner->pos[0];
                pos[2] = owner->pos[2];
                pos[1] = 5.0f + owner->floorY;
                child = Effect_Spawn(
                    NULL, pos, 0xFFFF, 7, -1, 0x1A193, Effect_UpdateThenFadeOut);
                /* The cloud waits 90 frames (3 seconds), then fades by 0.01 a frame (the word D_00239CCC). */
                if (child != NULL) {
                    child->timer3 = 0x5A;
                    child->unkF0 = D_00239CCC;
                }
                e->timer0 = (random_number(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        Effect_ReleaseParts(e);
        Effect_Free(e);
    }
}
#endif
