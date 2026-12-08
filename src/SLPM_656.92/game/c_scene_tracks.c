// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): the scene tracks: keyed values (frames and keys in the scene data) sampled per frame. */

#include "common.h"
#include "object.h"
#include "effect.h"

/* One channel of a scene track group: its keys (an offset into the scene data), their frame count and its kind. */
typedef struct {
    s32 keys;           /* 0x0 */
    s16 count;          /* 0x4 */
    s16 kind;           /* 0x6: 9 the u offset, 10 the v offset */
} TrackChannel;

typedef struct {
    s32 first;          /* 0x0: the group's first channel (offset into the scene data) */
    u8 unk4[3];
    u8 count;           /* 0x7 */
} TrackGroup;

typedef struct {
    u8 unk0[8];
    s32 groups;         /* 0x8: offset into the scene data */
    u8 unkC[8];
} SceneTrackSet;        /* 0x14 */

typedef struct {
    u8 unk0[0x1C];
    u8 *data;           /* 0x1C */
} SceneDef;

typedef struct {
    u8 unk0[0x1C];
    f32 texOfs[2];      /* 0x1C */
} TexWork;

f32 Key_Interpolate(void *keys, s32 frame, s32 n);
f32 fractional_part_discarding_integer_component(f32 x);

/* Reads a scene track group's optional texture offsets: each is the interpolated key value over 4096, kept to its fractional
   part (channel kind 9 is the u offset, 10 the v offset). */
void sample_texture_offsets(Obj250L *e, TexWork *out, u16 set, s32 group) {
    u8 *data = ((SceneDef *)e->unk1F4)->data;
    TrackGroup *g = (TrackGroup *)(data + ((SceneTrackSet *)data)[set].groups);
    TrackChannel *c;
    s32 i;

    g += group;
    c = (TrackChannel *)(data + g->first);

    for (i = 0; i < g->count; i++, c++) {
        u8 *keys = data + c->keys;

        switch (c->kind) {
        case 9:
            out->texOfs[0] = fractional_part_discarding_integer_component(Key_Interpolate(keys, e->unk10, c->count) / 4096.0f);
            break;
        case 10:
            out->texOfs[1] = fractional_part_discarding_integer_component(Key_Interpolate(keys, e->unk10, c->count) / 4096.0f);
            break;
        }
    }
}
