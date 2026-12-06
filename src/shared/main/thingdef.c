/* A thing's entry in its type's table. */
#include "common.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"

/* The room's sounds (up to 4, from the room data) and its reverb. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    u16 unk2;           /* 0x02: 0x8000 loops */
    u16 unk4;           /* 0x04: & 0xF its kind */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x1C - 0x14];
} RoomSoundDef;         /* 0x1C */

typedef struct {
    s8 active;          /* 0x00 */
    s8 loop;            /* 0x01 */
    s8 unk2;            /* 0x02 */
    s8 kind;            /* 0x03 */
    s8 unk4[4];         /* 0x04 */
    u8 unk8[0x24 - 8];
    RoomSoundDef *def;  /* 0x24 */
    void *fn;           /* 0x28: per kind */
    f32 pos[3];         /* 0x2C */
    s16 unk38;          /* 0x38 */
    u8 unk3A[2];
} RoomSound;            /* 0x3C */

extern RoomSound D_003938F0[4];

/* The sound work (pools.c's Work3941A0): the room's sound defs at 0xD00. */
typedef struct {
    u8 unk0[0xD00];
    RoomSoundDef amb[4];    /* 0xD00 */
} SoundWork;

extern SoundWork D_003941A0;
extern void *D_002170D0[];
extern s32 D_00394F14[];    /* [0]: reverb depth (0: 0x300) */
extern u8 D_00394F13[];     /* [0]: reverb delay */
extern u8 D_00394F18[];     /* [0]: reverb feedback */
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback);
void attenuate_spatial_sound_then_request_or_change_candidate(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
s32 copy_sound_source_position_by_runtime_object_class_candidate(void *obj, f32 *pos);

s32 test_actor_resource_record_byte_six_nonzero_candidate(Thing *t) {
    return D_00357500[t->kind].defs[t->def].unk6 != 0;
}

s8 read_actor_resource_record_signed_byte_seven_candidate(Thing *t) {
    return D_00357500[t->kind].defs[t->def].variant;
}

s32 initialize_four_room_sound_records_and_enqueue_room_cue_candidate(void) {
    RoomSound *s;
    RoomSoundDef *d;
    s32 depth;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &D_003938F0[i];
        d = &D_003941A0.amb[i];
        s->active = 0;
        s->unk4[3] = 0;
        s->unk4[2] = 0;
        s->unk4[1] = 0;
        s->unk4[0] = 0;
        if (d->used != 0) {
            s->active = 1;
            s->loop = (d->unk2 & 0x8000) != 0;
            s->unk2 = d->unk2;
            s->kind = d->unk4 & 0xF;
            s->def = d;
            s->fn = D_002170D0[s->kind];
            s->unk38 = d->unk1;
            *(Vec3 *)s->pos = *(Vec3 *)d->pos;
            if (s->fn == NULL) {
                for (;;) {
                }
            }
        }
    }
    depth = D_00394F14[0];
    if (depth == 0) {
        depth = 0x300;
    }
    flSndSetRev(1, 4, depth, D_00394F13[0], D_00394F18[0]);
    return 0;
}

/* Once a frame: the room's sounds. */
void service_each_active_room_sound_record_callback_candidate(void) {
    RoomSound *s;
    s32 i;

    for (s = D_003938F0, i = 0; i < 4; i++, s++) {
        if (s->active != 0) {
            ((void (*)(RoomSound *))s->fn)(s);
        }
    }
}

void clear_one_room_sound_work_record_candidate(void *p) {
    memset(p, 0, 0x3C);
}

/* Leaving the room: the sounds that don't loop play their end, then all are cleared. */
void request_room_sound_final_variants_then_clear_work_pool_candidate(void) {
    f32 pos[4];
    s32 i;
    RoomSound *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &D_003938F0[i];
        if (s->active != 0 && s->loop == 0) {
            k = s->kind;
            if (k == 0) {
                if (s->def != NULL) {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, s->def->pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                if (copy_sound_source_position_by_runtime_object_class_candidate(s->def, pos) != 0) {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, NULL, 1, 0, 0);
                }
            }
        }
    }
    memset(D_003938F0, 0, sizeof(D_003938F0));
}

/* Where an object is, by its type: the position of types 0-3 and 9, type 5's at 0x70; 0 (and zeros) for the rest. */
s32 copy_sound_source_position_by_runtime_object_class_candidate(void *obj, f32 *pos) {
    DrawObjFull *o = obj;
    s32 found = 1;

    switch (o->type) {
    case 0:
        *(Vec3 *)pos = *(Vec3 *)o->unk38;
        break;
    case 1:
        *(Vec3 *)pos = *(Vec3 *)o->unk38;
        break;
    case 2:
    case 3:
        *(Vec3 *)pos = *(Vec3 *)o->unk38;
        break;
    case 5:
        *(Vec3 *)pos = *(Vec3 *)((u8 *)o + 0x70);
        break;
    case 9:
        *(Vec3 *)pos = *(Vec3 *)o->unk38;
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    default:
        pos[2] = 0.0f;
        pos[1] = 0.0f;
        pos[0] = 0.0f;
        found = 0;
        break;
    }
    return found;
}
