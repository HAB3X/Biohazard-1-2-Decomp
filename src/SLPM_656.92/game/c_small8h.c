/* GAME.BIN (File 2): starting a motion on every layer of a character from its kind's motion table. */

#include "common.h"
#include "object.h"
#include "thing.h"

/* A motion bank of a thing: its second byte is how many layers it drives. */
typedef struct {
    u8 pad0;
    u8 layers;          /* 0x01 */
} MotBank;

/* One entry of a character kind's motion table, with the start frames of its layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame0;         /* 0x08 */
    s16 frame1;         /* 0x0A */
} MotEntry12;

/* The same for the short table (8 bytes an entry). */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[3];
    s16 frame0;         /* 0x04 */
    s16 frame1;         /* 0x06 */
} MotEntry8;

extern MotEntry12 *D_006F4B70[];
void configure_actor_animation_track_candidate(Thing *t, MotBank *ms, s32 frame, u16 layer, f32 start, f32 blend);

/* Starts motion id of the thing's kind on each layer of its bank, each at its start frame (layers past two use the
   first). */
void func_0057CB50(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry12 *table = D_006F4B70[t->kind];
    MotEntry12 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->unk520 = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            frame = i < 2 ? frames[i] : frames[0];
            configure_actor_animation_track_candidate(t, bank, frame, i, start, blend);
            *(s16 *)((u8 *)t + (i << 5) + 0x1F2) = frame;
        }
    }
}

/* Starts motion id of the thing's kind on each layer of its bank that is not marked (byte 0x1FF of the layer), each at
   its start frame; a marked layer is only unmarked. */
void func_0057CC60(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry8 *table = (MotEntry8 *)D_006F4B70[t->kind];
    MotEntry8 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;
    u8 *layer;
    u8 *mark;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->unk520 = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            layer = (u8 *)t + (i << 5);
            mark = layer + 0x1FF;
            if (*mark == 0) {
                frame = i < 2 ? frames[i] : frames[0];
                configure_actor_animation_track_candidate(t, bank, frame, i, start, blend);
                *(s16 *)(layer + 0x1F2) = frame;
            } else {
                *mark = 0;
            }
        }
    }
}
