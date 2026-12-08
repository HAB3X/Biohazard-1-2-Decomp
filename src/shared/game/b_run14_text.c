/* GAME.BIN: queueing and removing the lines of a text bank entry, and the task that shows a spoken line (both games). */

#include "common.h"
#include "ver.h"

extern u8 *D_0030660C[];
extern u8 *D_00306608[];
extern u8 D_0048BF9A[];
extern u8 D_0048BF7E[];

/* A text bank entry: where its table of line offsets is and how many lines it has. */
typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

/* What the draw call needs: the bank mode, the entry, where the first line goes and the gap between lines. */
typedef struct {
    s32 mode;
    s32 n;
    s32 x;
    s32 y;
    s32 color;
    s32 size;
    s32 dy;
} TextDraw;

/* The spoken line task: its state, delay, timer and where the line goes. */
typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 pad6[2];
    u8 state;
    u8 pad9[3];
    s16 timer;
    s16 unkE;
    s16 delay;
    s16 unk12;
    u8 pad14[0x70 - 0x14];
    f32 x;
    f32 y;
} SpkTask;

char *get_interaction_prompt_string(s32 id);
void deactivate_queued_messages_by_text(u8 *buf);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_005436F0(void *p);

/* Removes the queued messages of every line of entry n of text bank 0 or 1, or (mode 2) of the one line the id
   resolves to. */
void remove_text_bank_messages(s32 mode, s32 n) {
    u8 *pack;
    PackEntry *table;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (mode) {
    case 0:
        pack = D_0030660C[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = D_00306608[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        deactivate_queued_messages_by_text((u8 *)get_interaction_prompt_string(n));
        return;
    }
    table += n;
    offsets = (s32 *)(pack + table->offset);
    count = table->count;
    for (i = 0; i < count; i++) {
        deactivate_queued_messages_by_text(pack + offsets[i]);
    }
}

/* Queues every line of entry d->n of text bank 0 or 1, one gap below the last, or (mode 2) the one line the id
   resolves to; returns the entry's table of line offsets. */
s32 *draw_text_bank_entries(TextDraw *d, s32 layer) {
    u8 *pack;
    PackEntry *table;
    PackEntry *e;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (d->mode) {
    case 0:
        pack = D_0030660C[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = D_00306608[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        create_text_message_unless_suppressed(layer, d->x, d->y, d->color, d->size, get_interaction_prompt_string(d->n));
        return 0;
    }
    e = table + d->n;
    offsets = (s32 *)(pack + e->offset);
    count = e->count;
    for (i = 0; i < count; i++) {
        create_text_message_unless_suppressed(layer, d->x, d->y + i * d->dy, d->color, d->size, (char *)(pack + offsets[i]));
    }
    return offsets;
}

/* Task for a spoken line: waits its delay, shows the line and holds it for its time; ends early when the speaker
   display is switched off. */
void tick_spk_text_task(SpkTask *t) {
    if (D_0048BF9A[0] == 0 || D_0048BF7E[0] != 0) {
        remove_text_bank_messages(VER(0, t->unkE), t->unk12);
        D_0048BF9A[0] = 0;
        t->state = 2;
    }
    switch (t->state) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(t->unkE, t->unk12, (s32)t->x, (s32)t->y, t->timer, t->unk5);
        t->state++;
    case 1:
        if (--t->timer <= 0) {
            t->state++;
            D_0048BF9A[0] = 0;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
