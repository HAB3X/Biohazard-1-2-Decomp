/* More of File 2's own functions (no File 1 twin), drafted from the asm. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
char *strcpy();
void attenuate_spatial_sound_then_request_or_change_candidate(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s32 copy_sound_source_position_by_runtime_object_class_candidate(s32 obj, f32 *pos);

extern u8 *D_003065DC[];
extern char D_002478B0[];
extern char D_00247810[];

#ifdef NON_MATCHING /* about 25 differ: the constant 0x100000 is built by lui v0,0x10 in the original, and the locals sit in other slots */
/* Loads the pictures of the init.tex bundle into the resource cache: at most four, the last one under the id 0xA. */
void func_001D9040(void) {
    char path[0x100];
    u8 *buf = D_003065DC[0];
    u8 *out = buf + 0x100000;
    s32 *p;
    s32 n;
    s32 i;
    s32 next;

    strcpy(path, D_002478B0);
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        next = 1;
        p = (s32 *)(buf + 8);
        if (n >= 5) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            lz_decompress_halfwords(buf + *p, out);
            p += 2;
            if (i == n - 1) {
                next = 0xA;
            }
            rescache_alloc_load_variantA(next++, out);
        }
    }
}
#endif

#ifdef NON_MATCHING /* 30 differ: as func_001D9040 */
/* The same bundle read for the ids 1 up: each picture's cache entry is stored in the array given. */
void func_001D9170(s32 *entries) {
    char path[0x100];
    u8 *buf = D_003065DC[0];
    u8 *out = buf + 0x100000;
    s32 *p;
    s32 n;
    s32 i;
    s32 id;

    strcpy(path, D_00247810);
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        p = (s32 *)(buf + 8);
        id = 1;
        for (i = 0; i < n - 1; i++) {
            lz_decompress_halfwords(buf + *p, out);
            p += 2;
            rescache_alloc_load_variantA(id, out);
            *entries = rescache_lookup_current(id);
            id++;
            entries += 4;
        }
    }
}
#endif

#ifdef NON_MATCHING /* 19 differ */

s32 decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate(void *buf);

/* Decodes a profile container in place: each halfword after the 16-byte header is xored with a running key (the key
   starts at the halfword at 2 and steps by x * 0xB0 mod 65363), and their sum has to equal the halfword at 4. 0 when
   it does, -2 when it doesn't. Mode 5 is a fixed-length container with a decoder of its own. */
s32 func_001C7230(u8 *buf, s32 len, s32 mode) {
    u16 *p;
    u16 key;
    s32 sum;
    s32 i;
    s32 n;

    if (mode == 5) {
        return decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate(buf);
    }
    key = *(u16 *)(buf + 2);
    p = (u16 *)(buf + 0x10);
    sum = 0;
    n = (len - 0x10) / 2;
    for (i = 0; i < n; i++) {
        *p ^= key;
        sum = (sum + *p) & 0xFFFF;
        p++;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
    if (*(u16 *)(buf + 4) != sum) {
        return -2;
    }
    return 0;
}
#endif

s32 is_idle(void);
void func_543780(void *p);

extern u32 D_0023BE14;
extern u8 D_4747E0[];
extern u8 D_47BD25[];
extern u8 D_47BD30[];

void f2_func_001AFC60(void) {
    u32 i;
    u8 cur;

    if (is_idle() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (D_4747E0[i + 0x7545] != 0) {
                func_543780(D_47BD30 + i * 0x1100);
                D_4747E0[i + 0x7545] = 0;
            }
        }
        return;
    }
    cur = *(u8 *)0x4912BD;
    if (D_47BD25[cur] != 0) {
        func_543780(D_47BD30 + cur * 0x1100);
        D_47BD25[*(u8 *)0x4912BD] = 0;
    }
}


extern s32 D_00217080[];
extern s8 D_00249429;
void change_linked_sound_descriptor_events_candidate(s32 a, u8 b, s32 c, s32 d, s32 e, s32 f);
s32 func_001B7B50(f32 *pos, s32 a, s32 *out1, s32 *out2);

/* match: pos is f32[3] (8-aligned in the frame), the countdown is re-extended from a local (s16)t, and `default:` shares case 2's return. */
void func_001B96E0(u8 *o) {
    f32 pos[3];
    s32 out1;
    s32 out2;
    s32 found;
    s32 t;
    s32 sel = D_00249429;

    found = copy_sound_source_position_by_runtime_object_class_candidate(*(s32 *)(o + 0x24), pos);
    switch (*(s8 *)(o + 4)) {
    case 0:
        *(s8 *)(o + 4) += 1;
        if (found != 0) {
            attenuate_spatial_sound_then_request_or_change_candidate(2, o[2], 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_then_request_or_change_candidate(2, o[2], 0, NULL, 1, 0, 0);
            *(s8 *)(o + 4) = 2;
        }
        *(s16 *)(o + 8) = 4;
        /* fallthrough */
    case 1:
        t = *(s16 *)(o + 8) - 1;
        *(s16 *)(o + 8) = t;
        if ((s16)t < 0) {
            *(s16 *)(o + 8) = 4;
            if (func_001B7B50(pos, D_00217080[sel], &out1, &out2) != 0) {
                change_linked_sound_descriptor_events_candidate(2, o[2], 0, out1, out2, 0x2000);
            }
        }
        /* fallthrough */
    case 2:
    default:
        return;
    }
}

#ifdef NON_MATCHING /* 38 differ: the original reads D_003065AA once and lays the two branches out differently (permuter best: 6 words) */
extern u16 D_003065AA[];
extern s16 D_47C270[];
extern s16 D_47C272[];
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate();

/* Asks for a sound effect from bank 0: 0x50 or 0x51 in three of the game's modes, else 0 or 1, plus 2 when the
   player's first counter is under 40 percent of the second. flag picks the variant of each pair. */
void func_001B82A0(s32 flag, s32 unused, u8 who) {
    s32 snd;
    s32 off;
    s32 mode;

    if ((*(s32 *)0x48FE70 & 0x40000) && ((mode = D_003065AA[0]) == 0x1B || mode == 0x1D || mode == 0x1E)) {
        snd = 0x51;
        if (flag == 0) {
            snd = 0x50;
        }
    } else {
        snd = 1;
        if (flag == 0) {
            snd = 0;
        }
        who = *(u8 *)0x4912BD;
        off = who * 0x1100;
        if (100.0f * ((f32) * (s16 *)((u8 *)D_47C270 + off) / (f32) * (s16 *)((u8 *)D_47C272 + off)) < 40.0f) {
            snd += 2;
        }
    }
    request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, snd, who);
}

#endif

extern s8 D_00247710[];
extern char D_00247720[];
extern u8 D_004948D0[];
s32 sprintf();
s32 decode_roster_into_grid20();

/* Loads the motion table of the character with this id (one of the ids listed in D_00247710, ended by -1) into
   the roster grid, from the file named after the id and its place in the list. */
void load_npc_motion_table_if_allowed(u8 id) {
    char name[0x80];
    s8 *list;
    u8 *buf;
    s32 i;

    for (i = 0, list = D_00247710; list[i] != -1; i++) {
        if (id == list[i]) {
            break;
        }
    }
    if (D_00247710[i] != -1) {
        buf = D_003065DC[0];
        sprintf(name, D_00247720, id, i);
        decode_roster_into_grid20(buf, D_004948D0, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
    }
}

#ifdef NON_MATCHING /* 35 differ: the original keeps the character count in s2, the text pointer in s1 and the tag pointer in s0 (here s0, s2, s1), and its tag copy loop is laid out differently */
extern char D_00231CB8[];
extern char D_00231CC0[];
s32 strcmp();

/* Counts the character cells of a text: a lead byte of a two-byte character counts 2 with its trail byte, a line
   feed none, and the three-character tags <p> and <c> (the two strings at D_00231CB8 and D_00231CC0) none; every
   other byte counts 1. */
s32 func_001B6220(u8 *text) {
    char tag[8];
    char *mid = &tag[2];
    s32 n;
    s32 i;
    u8 c;

    n = 0;
    for (;;) {
        c = *text++;
        if (c == 0) {
            break;
        }
        if (c == 0xA) {
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            if (*text++ == 0) {
                break;
            }
            n += 2;
            continue;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (text[i - 1] == 0) {
                    break;
                }
                tag[i] = text[i - 1];
            }
            tag[i] = 0;
            if (*mid != 0) {
                *mid = ' ';
            }
            if (strcmp(tag, D_00231CB8) == 0) {
                text += 3;
                continue;
            }
            if (strcmp(tag, D_00231CC0) == 0) {
                text += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}
#endif

typedef struct F2SoundSlot {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
    char pad4[0x20];
    s32 unk24;
    char pad28[4];
    f32 pos[4];
} F2SoundSlot;

extern F2SoundSlot D_003938F0[];
void *memset();

/* Starts the position sound of each of the four active slots (a fixed place, the slot's own position or the
   position of the object it follows) and then clears the table. */
void func_001B90E0(void) {
    f32 pos[4];
    s32 i;
    F2SoundSlot *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &D_003938F0[i];
        if (s->unk0 != 0 && s->unk1 == 0) {
            k = s->unk3;
            if (k == 0) {
                if (s->unk24 != 0) {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, (f32 *)(s->unk24 + 8), 1, 0,
                                                                          0);
                } else {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                if (copy_sound_source_position_by_runtime_object_class_candidate(s->unk24, pos) != 0) {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_then_request_or_change_candidate(2, s->unk2 + 1, 0, 0, 1, 0, 0);
                }
            }
        }
    }
    memset(D_003938F0, 0, 0xF0);
}

s32 func_001ADEF0();
void encode_fixed_length_save_payload_with_rng_seed_and_halfword_checksum_candidate();

#ifdef NON_MATCHING /* 33 differ: the original keeps buf in s1 and len in s0, here the other way round */
/* Encodes a profile container in place (the decoder is func_001C7230): 16 random bytes, the header halfwords, then each
   halfword of the rest is added to the checksum at 4 and xored with a running key (the key at 2). Mode 5 has an encoder
   of its own. */
void func_001C7050(u8 *buf, s32 len, s32 mode) {
    u8 *p = buf;
    u16 *w;
    u16 *sum;
    u16 key;
    s32 k;
    s32 i;
    s32 n;

    if (mode == 5) {
        encode_fixed_length_save_payload_with_rng_seed_and_halfword_checksum_candidate();
        return;
    }
    for (k = 0; k < 0x10; k++) {
        *p++ = (u16)func_001ADEF0(1);
        len--;
    }
    *(u16 *)buf = 0x9012;
    sum = (u16 *)(buf + 4);
    *sum = 0;
    key = *(u16 *)(buf + 2);
    n = len / 2;
    w = (u16 *)p;
    for (i = 0; i < n; i++) {
        *sum += *w;
        *w ^= key;
        w++;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
}
#endif

extern s32 D_0021C954[];
extern u8 D_48C001[];
extern s16 D_47BF12[];
s32 func_001B7B50();
s32 query_stream_channel_status_level_or_control_field_candidate();
s32 request_stream_identifier_or_begin_prior_stream_transition_candidate();
void set_stream_channel_scaled_level_and_cancel_ramp_candidate();

/* Starts the stream with this id on channel ch + 1 for the object o, from the stream slot the object names (4 when its
   byte 2 is set), and sets the channel's level from the object's distance, a third of it when the object's id at 0x1E2
   is not the player's. -1 when the slot is off, the id is negative or the channel is busy. */
s32 func_001B98F0(u8 *o, s32 ch, s32 id) {
    s32 level;
    s32 pan;
    s32 st;
    s32 slot;

    if (id < 0) {
        return -1;
    }
    slot = 4;
    if (o[2] == 0) {
        slot = o[3];
    }
    if (D_48C001[slot] == 0) {
        return -1;
    }
    if (id > 0xC7) {
        id = 0;
    }
    st = query_stream_channel_status_level_or_control_field_candidate(ch + 1, 0);
    if (st == 1 || st == 2) {
        return -1;
    }
    if (request_stream_identifier_or_begin_prior_stream_transition_candidate(ch + 1, id, slot + 5) == 0) {
        if (func_001B7B50(o + 0x38, D_0021C954[0], &level, &pan) == 0) {
            set_stream_channel_scaled_level_and_cancel_ramp_candidate(ch + 1, 0);
        } else {
            if (*(u16 *)(o + 0x1E2) != *(u16 *)((u8 *)D_47BF12 + *(u8 *)0x4912BD * 0x1100)) {
                level = level / 3;
            }
            set_stream_channel_scaled_level_and_cancel_ramp_candidate(ch + 1, level);
        }
    }
    return 0;
}

typedef struct F2BundleEntry {
    s32 offset;
    s32 size;
} F2BundleEntry;

extern char D_002474D0[];
extern char D_00247500[];
extern s32 D_00313868[];
extern s32 D_0031386C[];
void *memcpy();
s32 sprintf();

#ifdef NON_MATCHING /* about 40 differ: the saved registers of dst, the total and the entry pointer are allocated differently */
/* Loads the last picture of one archive and the fourth of the language's own archive into the memory at dst
   (the second one 0x40-aligned after the first); the total size. */
s32 func_001D6FE0(s32 dst) {
    char name[0x100];
    u8 *buf = D_003065DC[0];
    F2BundleEntry *e;
    s32 total = 0;
    s32 n;
    s32 i;

    D_0031386C[0] = dst;
    if (gfx_decode_image_dispatch(D_002474D0, buf, 1, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < *(s32 *)(buf + 4) - 1; i++) {
            e++;
        }
        n = e->size;
        total = n;
        memcpy((void *)dst, buf + e->offset, n);
        dst = (n + dst + 0x3F) & ~0x3F;
    }
    D_00313868[0] = dst;
    sprintf(name, D_00247500, D_003065AA[0]);
    if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < 3; i++) {
            e++;
        }
        n = e->size;
        total += n;
        memcpy((void *)dst, buf + e->offset, n);
    }
    return total;
}
#endif
