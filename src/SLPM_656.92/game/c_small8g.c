/* GAME.BIN (File 2): per-frame tasks that watch an effect and play a sound as it passes a height. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

/* A callback task that follows an effect. */
typedef struct {
    u8 pad0[4];
    u8 id;              /* 0x04: which effect to follow */
    u8 sound;           /* 0x05: the first of two sounds */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x24 - 9];
    Obj250L *owner;     /* 0x24 */
    u8 pad28[0x70 - 0x28];
    f32 level;          /* 0x70: the height it watches for */
    f32 prevY;          /* 0x74: the effect's height last frame */
} FollowTask;

Obj250L *func_005ABAA0(u8 id);
void flmatGetTrans(f32 *out, const f32 *m);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 id);
u16 func_001ADEF0(s32 a);

/* Follows effect `id`; when the effect's height first drops to the watched level, plays one of two sounds at its position. */
void func_005AB090(FollowTask *t) {
    Obj250L *fx;
    Vec3 at;

    switch (t->state) {
    case 0:
        fx = func_005ABAA0(t->id);
        t->owner = fx;
        t->prevY = fx->pos.y;
        t->state++;
    case 1:
        fx = t->owner;
        flmatGetTrans((f32 *)&at, (f32 *)fx->mtx);
        at.x += fx->pos.x;
        at.y += fx->pos.y;
        at.z += fx->pos.z;
        if (fx->pos.y <= t->level && t->prevY > t->level) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)&at, t->sound + (func_001ADEF0(1) & 1));
        }
        t->prevY = fx->pos.y;
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Follows effect `id`; when the effect's frame counter (member 0xF6) reaches the watched number, plays one of two sounds. */
void func_005AB650(FollowTask *t) {
    Vec3 at;

    switch (t->state) {
    case 0:
        t->owner = func_005ABAA0(t->id);
        t->state++;
    case 1:
        if (FIELD(t->owner, s16, 0xF6) == (u32)t->level) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)&at, t->sound + (func_001ADEF0(1) & 1));
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}
