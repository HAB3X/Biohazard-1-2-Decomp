// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): drafts that behave like the original but do not match yet. Each carries the reason, the words still
   different, and the next idea; they are compiled only with NON_MATCHING. */

#ifdef NON_MATCHING

#include "common.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "options.h"

/* A camera cut as the curve chunk fills it: 12 channels of keys. */
typedef struct {
    f32 val;
    f32 time;
    f32 in;
    f32 out;
} CutKey;
typedef struct {
    s8 on;
    u8 unk1[3];
    f32 time;
    f32 end;
    CutKey *keys[12];
    f32 val[12];
} CutWork;
extern CutWork D_0035FF60;
extern f32 D_00361778[];


/* REG-ONLY, 17 words, 14 attempts: the key-table base lands in other registers; next: a pointer local for the walk. */
/* Starts a camera cut from a curve chunk: each record names, by its first mask bit, the channel its keys drive. */
void install_camera_curve_chunk_channels_by_first_mask_bit_candidate(u8 *chunk) {
    u32 n;
    u32 count;
    u32 ch;
    u8 *data;
    u32 len;
    s32 rows;
    u32 mask;

    D_0035FF60.time = 0;
    D_0035FF60.on = 1;
    count = *(u32 *)(chunk + 0x1C);
    chunk += 0x24;
    for (ch = 0; ch < 12; ch++) {
        D_0035FF60.keys[ch] = 0;
    }
    for (n = 0; n < count; n++) {
        mask = *(u32 *)(chunk + 4);
        data = chunk + 0x10;
        rows = *(s32 *)(chunk + 8);
        len = *(u32 *)(chunk + 0xC);
        for (ch = 0; ch < 12; ch++) {
            if (mask & (0x20 << ch)) {
                D_0035FF60.keys[ch] = (CutKey *)data;
                if (ch == 1) {
                    D_00361778[0] = ((CutKey *)data)[rows - 1].time;
                }
                break;
            }
        }
        chunk += len & ~3;
    }
}

extern DrawObjFull D_00476DD0[];

/* DELAY-SLOT/REG-ONLY, 6 words, 9 attempts: the byte load shares the result register in the original; next: one combined condition. */
/* Whether the online start byte allows the local player: any value in the byte, or the player's flag 0x8000000. */
s32 func_0058EBD0(void) {
    s32 r = 1;

    if (D_0048BF60.unk1E[0] == 0) {
        r = 0;
        if (D_00476DD0[D_0048BF60.unk1D].unkBA4 & 0x08000000) {
            r = 1;
        }
    }
    return r;
}

/* DELAY-SLOT, 3 words, 6 attempts: the original leaves the delay slot after the call empty. */
/* Whether the local player is flagged 0x4000000 or the helper above says so. */
s32 func_0058EB60(void) {
    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x04000000) {
        return 1;
    }
    if (func_0058EBD0() == 0) {
        return 0;
    }
    return 1;
}

/* The cache view and candidate that func_0057E600 reads (File 2 offsets). */
typedef struct {
    u8 pad0[0x24];
    void *target;       /* 0x024 */
    u8 pad28[0xB35 - 0x28];
    u8 unkB35;          /* 0xB35 */
    u8 unkB36;          /* 0xB36 */
    u8 padB37[0xB3C - 0xB37];
    u8 *cached;         /* 0xB3C */
    u8 padB40[0xC42 - 0xB40];
    s8 targetClass;     /* 0xC42 */
    u8 targetKind;      /* 0xC43 */
} CacheView;

/* REG-ONLY, 12 words, 8 attempts: the constant 1 shares the found register in the original. */
/* Takes the cached candidate as the target when it is a player or an enemy (class 0 or 1), else clears byte 0xB36. */
void func_0057E600(CacheView *o) {
    u8 *c = o->cached;
    s32 found = 0;

    if (c != NULL && (c[2] == 0 || c[2] == 1)) {
        if (c[2] == 1) {
            o->targetClass = 1;
        } else {
            o->targetClass = 0;
        }
        found = 1;
    }
    if (found != 0) {
        o->targetKind = o->unkB35;
        o->target = c;
        return;
    }
    o->unkB36 = 0;
}

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x44 - 0x38];
    u8 id;              /* 0x44 */
    u8 value;           /* 0x45 */
} Touch;

typedef struct {
    u8 pad0[0xC84];
    u8 unkC84;          /* 0xC84 */
    u8 unkC85;          /* 0xC85 */
    u8 unkC86;          /* 0xC86 */
    u8 padC87[0xCC0 - 0xC87];
    u8 unkCC0;          /* 0xCC0 */
} TouchedView;

s8 func_0068ABA0(u8 id, f32 *pos, u8 kind);

/* REG-ONLY, 13 words, 9 attempts: z and who swap saved registers (s0/s1). */
/* Marks the character on a touch zone with the zone's id and value, unless it already holds this id with flag 0x1000000. */
void func_0059BF30(Touch *z) {
    DrawObjFull *who = z->who;

    if (func_0068ABA0(z->id, who->unk38, who->kind) != 0) {
        if (!(who->unkBA0 & 0x01000000) || ((TouchedView *)who)->unkCC0 != z->id) {
            ((TouchedView *)who)->unkC84 = 1;
            ((TouchedView *)who)->unkC85 = 1;
            ((TouchedView *)who)->unkC86 = z->value;
            ((TouchedView *)who)->unkCC0 = z->id;
        }
    }
}

/* REG-ONLY, 5 words, 6 attempts: the original reads the room number into a1 (the callees may take a hidden argument). */
/* Runs the room-specific setup: room 0xF routes the actor event record, rooms 0x1B, 0x1D and 0x1E run the second helper. */
void route_matching_actor_event_record_to_request_completion_candidate_005906B0(void);
void func_00590760(void);

void func_00590640(void) {
    switch (D_00306590.unk1A) {
    case 0xF:
        route_matching_actor_event_record_to_request_completion_candidate_005906B0();
        break;
    case 0x1B:
    case 0x1D:
    case 0x1E:
        func_00590760();
        break;
    }
}

typedef struct PairView {
    u8 pad0[0x28];
    struct PairView *pair;  /* 0x28 */
    u8 pad2C[0x116 - 0x2C];
    u8 serial;          /* 0x116 */
    u8 id[4];           /* 0x117 */
} PairView;

typedef struct {
    u8 pad0[8];
    PairView *owner;    /* 0x08 */
    u8 pad0C[0x1B - 0x0C];
    u8 serial;          /* 0x1B */
} PacketView;


/* REG-ONLY, 21 words, 5 attempts: the second block rematerialises the 0xFF constant; next: separate u8 locals for the fills. */
/* Copies the packet's serial into the owner (or its pair) and clears its four contact ids, then does the same for the other of the pair. */
void restore_packet_response_serial_and_clear_primary_related_contact_identity_pairs_candidate(PacketView *p) {
    PairView *a = p->owner;
    PairView *b = NULL;

    if (a->pair != NULL) {
        b = a;
        a = a->pair;
    }
    a->serial = p->serial;
    a->id[0] = 0xFF;
    a->id[1] = 0xFF;
    a->id[2] = 0xFF;
    a->id[3] = 0xFF;
    if (b != NULL) {
        b->serial = a->serial;
        b->id[0] = 0xFF;
        b->id[1] = 0xFF;
        b->id[2] = 0xFF;
        b->id[3] = 0xFF;
    }
}

extern u16 D_003967D6[];
void configure_resource_instance_use_vectors_and_flags_candidate(s32 i);

/* REG-ONLY, 6 words, 6 attempts: the original keeps the masked index in a3; next: a u8 copy of the index. */
/* Uses one of the item in slot i: 0 when the slot is empty, 2 while some is left (or the start byte has bit 0), 1 when it is used up. */
s32 func_00588440(s32 i) {
    ItemSlot *e = &D_003967D0[i & 0xFF];

    if (e->active == 0) {
        return 0;
    }
    if (D_0048BF60.unkC6 & 1) {
        configure_resource_instance_use_vectors_and_flags_candidate(i);
        return 2;
    }
    e->unk24--;
    configure_resource_instance_use_vectors_and_flags_candidate(i);
    if (e->unk24 > 0) {
        return 2;
    }
    return 1;
}

#endif
