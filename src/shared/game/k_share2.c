/* GAME.BIN: small game functions both versions build from one source (text lines, sphere push-out, saved-target tests). */

#include "common.h"
#include "ver.h"
#include "savedtarget.h"
#include "gamedecl.h"

/* Where a text request takes its lines from and how it lays them out. */
typedef struct {
    s32 bank;               /* 0: the message pack, 1: the item message pack, 2: one resident prompt string */
    s32 entry;              /* the entry (or the prompt's number) */
    s32 x;
    s32 y;
    s32 color;
    s32 size;
    s32 lineStep;           /* how far down each further line goes */
} TextRequest;

/* A message pack entry: where its line offsets start and how many lines it has. */
typedef struct {
    s32 offset;
    s32 count;
} TextPackEntry;

extern u8 *D_0030660C[];
extern u8 *D_00306608[];
u8 *get_interaction_prompt_string(s32 n);
void deactivate_queued_messages_by_text(u8 *text);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);


void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 *out, const f32 *v, f32 scale);
f32 flvecCalcDistance(const f32 *a, const f32 *b);

#ifndef VERSION_F2 /* File 2 has its own copy of this function */
/* Tests two spheres (radii `ra` and `rb`, centres `ca` and `cb`) for overlap; when they overlap, `push` gets the
   vector that moves the first out of the second (zero when the centres coincide). Returns 1 on overlap. */
u8 resolve_sphere_overlap(f32 ra, f32 rb, f32 *ca, f32 *cb, f32 *push) {
    f32 away[3];
    f32 dist = flvecCalcDistance(ca, cb);
    f32 reach = ra + rb;

    if (dist <= reach) {
        if (dist > D_00239E88) {
            func_00340560(away, ca, cb);
            func_003405D0(push, away, (reach - dist) / dist);
        } else {
            push[2] = 0.0f;
            push[1] = 0.0f;
            push[0] = 0.0f;
        }
        return 1;
    }
    return 0;
}
#endif


void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcLength(const f32 *v);


