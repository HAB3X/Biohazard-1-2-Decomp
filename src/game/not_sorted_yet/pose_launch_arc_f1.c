// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > pose_launch_arc_f1.c */
/* File 1's thing thrown in an arc at a target (a shot step). File 2's matched code, with File 1's offsets and
   numbers.
   Games: File 1 only.
   Versions: Japanese. */
#include "effect.h"
#include "thing.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "g_mutant_actions.h"
#include "game_not_sorted_yet_f1_decls.h"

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
void Sound_StartFromBank(Thing *t, s32 id, u8 flag);
void Effect_SpawnThrownLiquid();
void request_spatial_actor_sound_bank12(DrawObjFull *owner, s32 a, s32 b);
void Actor_AddRotatedVelocity(Obj250L *t);
void Shot_HideAndFree(void *w);

/* The giant spider's spit in File 1 (shot kind 12, which GiantSpider_SpitStep fires): you see a blob thrown at you in
   an arc that splashes where it lands. Runs every frame as the shot's step (Shot_Update). Step 0, on its first frame:
   it faces the place stored in D_00476E08 (where the spit is aimed) and starts moving 15 game units a frame up and 9 a
   frame forward; each frame after, it falls 1.4 a frame faster (D_00239D5C) and its forward speed drops by 0.01
   (D_00239CCC) until it stops. Step 1: it moves along that arc until it reaches the floor; there it plays the spider's
   landing sound, leaves four still shots of kind 7 (the splash: they do nothing each frame but live out their time) and
   ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Pose_LaunchArc(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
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
        /* The throwing sound (sound 0x1B of sound table 1), and two extra parts the shot carries (numbers 0 and 1,
           added by Effect_SpawnThrownLiquid, still in assembly). */
        Sound_StartFromBank((Thing *)e, 0x1B, 1);
        Effect_SpawnThrownLiquid(e->owner, e, 0, 0, 0);
        Effect_SpawnThrownLiquid(e->owner, e, 1, 0, 0);
        break;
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
                Shot_Create(e->target, e->mtx, e->pos, e->rot, 7, (u8)i);
            }
            e->flags |= 1;
            Shot_HideAndFree(e);
        }
        break;
    }
}
