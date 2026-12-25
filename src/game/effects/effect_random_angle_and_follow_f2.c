/* FILE 2 ONLY | game > effects > effect_random_angle_and_follow_f2.c */
/* Effects (File 2): three every-frame updates: a part turned at random, an effect that waits before it shows, and a
   sound effect that sticks to a character.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "enums/actor_type.h"
void Effect_PushPartTowardCamera(f32 dist, RenderWork *rw, RenderChild *part);
void Effect_UpdateWithSound(RenderWork *rw);
s32 Effect_Free();
void Effect_ReleaseParts();
s32 Effect_SamplePartPose();

/* The every-frame update of an effect with one part turned at random: on its first frame it picks one of 16 angles
   (a sixteenth of a full turn, 0x10000, each) for part 0, or for part 1 when it is effect number 50 (0x32; what that
   effect looks like is not known yet). Each frame it places its parts from their tracks and gives that part the
   angle; it ends when its time (60ths of a second, 2 off each frame) runs out. No code calls it by name: the code
   that starts an effect stores it as that effect's every-frame update.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateWithRandomPartAngle(RenderWork *rw) {
    s16 left;
    u8 sampled;
    RenderChild **list;
    RenderChild *child;
    s32 i;

    if (rw->state == 0) {
        rw->state = 1;
        rw->visible = 1; /* drawn */
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unk9C = (random_number(1) & 0xF) << 12;
        rw->unkC = rw->unk204 == 0x32;
    }
    left = rw->unkE - 2;
    rw->unkE = left;
    list = rw->list;
    if (left < 0) {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = Effect_SamplePartPose(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0 && rw->unkC == i) {
            child->unk34 = rw->unk9C;
        }
    }
    rw->unk10 += 2;
}

/* The every-frame update of an effect that waits before it shows: hidden for its delay (frames, 30 a second), then
   each frame it places its parts from their tracks and moves each placed part toward the camera by a distance the
   effect keeps (in game units; it draws the part in front of what is behind it). It ends when its time (60ths of a
   second, 2 off each frame) runs out. Glints and falling ceiling dust use it (Effect_SpawnGlint,
   Effect_SpawnCeilingDebris).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateDelayed(RenderWork *rw) {
    RenderChild **list;
    RenderChild *child;
    u8 sampled;
    s32 i;

    if (rw->state == 0) {
        if (--rw->unkC > 0) {
            rw->visible = 0; /* not drawn */
            return;
        }
        rw->state++;
        rw->visible = 1; /* drawn */
    }
    rw->unkE -= 2;
    list = rw->list;
    if (rw->unkE < 0) {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = Effect_SamplePartPose(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0) {
            Effect_PushPartTowardCamera(rw->unkF0, rw, child);
        }
    }
    rw->unk10 += 2;
}

/* The every-frame update of a sound effect that sticks to a character (an animation event starts it,
   MotEvent_Effect): on its first frame it picks its sound by whether the character is a player, or ends at once when
   it has no character. A player gets sound 4 played at the character (variant 1); any other character gets sound 7
   from sound bank 13 (variant 3; a bank is one of the game's numbered sets of sounds). The sound waits 24 frames (0.8
   of a second at 30 a second). Each frame it moves to the character's follow point (a place the character's record
   keeps for effects to stick to) and runs Effect_UpdateWithSound.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_FollowParentAndPlaySound(RenderWork *rw) {
    ActorD *owner = rw->unk28;

    if (rw->unkB == 0) {
        if (owner != NULL) {
            rw->unkB = 1;
            if (rw->unk24->type == ACTOR_TYPE_PLAYER) {
                rw->unk4 = 1;
                rw->unk23C = 4;
            } else {
                rw->unk4 = 3;
                rw->unk23C = 7;
            }
            /* The sound waits 24 frames. The first frame also counts as time run: 2 sixtieths off the time left,
               2 onto the time so far, on top of Effect_UpdateWithSound's own step. */
            rw->unk12 = 0x18;
            rw->unkE -= 2;
            rw->unk10 += 2;
        } else {
            Effect_ReleaseParts(rw);
            Effect_Free(rw);
            return;
        }
    }
    *(Vec3 *)rw->ofs = *(Vec3 *)((u8 *)owner + 0x1F0);
    Effect_UpdateWithSound(rw);
}
