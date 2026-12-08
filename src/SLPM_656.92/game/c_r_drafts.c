/* File 2 near-miss drafts for the PC port's hooked functions (game C run 4). Each one compiles and has the right
   structure but is not byte-exact: the note above it says how far off it is. Build with -DNON_MATCHING to compile them. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

#ifdef NON_MATCHING

/* func_00633950 (File 2 0x633950): adds or removes virus gauge (type/mode switch). 5 words longer than the original (124 against 119): the original keeps only o and amount in saved registers; mine keeps more. */
static inline u32 U16Val(s32 v) {
    return (u16)v;
}
extern f32 D_249248;
extern u32 D_006E6C70[];
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
u32 actor_gauge_threshold(DrawObjFull *o, f32 pct);
f32 Player_GetVirusPercent(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
s32 func_00633950(DrawObjFull *o, s32 amount, s8 mode) {
    u32 cap;

    switch (o->type) {
    case 0:
        if (o->kind != (*(u8 *)0x4912BD)) {
            return 0;
        }
    default:
        switch (mode) {
        case 0:
            if (o->unkBB6 == 0) {
                if (o->unkBB8 != 0 || o->unkBBA != 0) {
                    return 0;
                }
                if (o->unkBA4 & 0x1000) {
                    return 0;
                }
                if (o->unkBA0 & 0x10000000) {
                    return 0;
                }
                notify_progression_gauge_threshold_crossings_candidate(o, o->unkBAC, o->unkBAC + U16Val(amount));
                o->unkBAC = o->unkBAC + U16Val(amount);
                if (!(Player_GetVirusPercent() < D_249248)) {
                    o->unkBAC = actor_gauge_threshold(o, 100.0f);
                }
                cap = D_006E6C70[o->unkB98];
                if (o->unkBAC >= cap) {
                    o->unkBAC = cap;
                    if (is_locally_controlled_actor(o) == 1) {
                        if (!(o->unkBA4 & 0x10000000)) {
                            o->unkBA4 |= 0x10000000;
                            func_0034B7D0(0x24, 0, 0);
                        }
                    }
                    return 1;
                }
                return 0;
            }
            return 0;
        case 1:
            if ((s32)(o->unkBAC - U16Val(amount)) <= 0) {
                o->unkBAC = 0;
            } else {
                o->unkBAC = o->unkBAC - U16Val(amount);
            }
            return 0;
        }
        break;
    case 1:
        return 0;
    }
}


/* apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate, File 2 version (0x615A40): about 57 words differ; the original loads the four bytes at 0x148..0x14B for func_00615CB0 one by one, mine shares the address. */
extern u8 D_0071A030[];
void func_00615CB0(void *rec, s32 a, u8 b, u8 c, u8 d, u8 e);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, s32 p, s16 lim) {
    s16 hp = t->hp;
    s32 r = 0;
    u8 v;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (t->hp <= 0) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
                FIELD(t, u32, 0xCB0) |= 0x4000;
                func_00615CB0(D_0071A030 + FIELD(t, u8, 0xBB0) * 0x60, 1, FIELD(t, u8, 0x148), FIELD(t, u8, 0x149), FIELD(t, u8, 0x14A), FIELD(t, u8, 0x14B));
                v = FIELD(t, u8, 0x14A);
                if (v == 0xFF) {
                    v = FIELD(t, u8, 0x148);
                }
                if (v == 0) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 4);
                }
                Player_CountHit(p);
                r = 1;
                t->hp = -1;
            } else {
                t->hp = 1;
            }
        }
    } else if (hp <= 0) {
        r = 1;
    }
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
        if (t->hp > 0) {
            accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(t);
            if (FIELD(t, s16, 0xC4C) >= lim) {
                r = 2;
            }
        }
    }
    return r;
}


#endif

/* Sets up the two image packet buffers (the File 2 twin of File 1 0x6A5CB0): stores the buffer settings, halves the alpha bytes of the set-up image in mode 2, then writes one GS packet (a GIF tag and its register settings) per buffer and returns the end of them, aligned to 64 bytes. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
    s32 unk20[2];
    s32 unk28[2];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} GsBuf;

extern GsBuf D_00767110;
extern s32 D_00767128[];
extern s32 D_00767114[];
extern s32 D_0076711C[];
extern s32 D_00767120[];
extern s32 D_00767124[];
extern s32 D_0076712C[];
extern s32 D_00767154[];
extern s32 D_0076A6EC[];
extern u8 D_0048C00C[];
s32 func_006B8780(GsBuf *g, s32 a, void *b);
s32 setup_image_packet_buffers(s32 unused0, u8 *base, s32 unused2, s32 clutBase) {
    s32 i;
    s32 step;
    GsBuf *g = &D_00767110;
    u8 c;
    u8 *p;
    s32 *slot;
    u8 mode;
    u8 *q;

    D_00767114[0] = 0x30;
    D_0076711C[0] = 0x81;
    D_00767120[0] = 0x900;
    D_00767124[0] = 2;
    D_00767154[0] = 0x28;
    mode = D_0048C00C[0];
    D_00767128[0] = D_0076A6EC[0];
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    if (mode == 2) {
        p = g->unk1C;
        p += 3;
        for (i = 0; i < (g->unk14 << 8); i++, p += 4) {
            c = *p;
            if (c != 0) {
                if (c == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = c >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
    step = (g->unk14 * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    q = base;
    g->unk38 = clutBase;
    g->unk3C = clutBase + 0x20;
    for (i = 0; i < 2; i++) {
        u8 *e = q;

        slot = (s32 *)g + i;
        slot[8] = (s32)q;
        q += step;
        *(s32 *)(e + 0) = 0x10000004;
        *(s32 *)(e + 4) = 0;
        *(s32 *)(e + 8) = 0;
        *(s32 *)(e + 12) = 0x51000004;
        *(s64 *)(e + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(e + 0x18) = 0xE;
        *(s64 *)(e + 0x20) = 0x3000F;
        *(s64 *)(e + 0x28) = 0x47;
        *(s64 *)(e + 0x30) = 0x44;
        *(s64 *)(e + 0x38) = 0x42;
        *(s64 *)(e + 0x40) = 5;
        *(s64 *)(e + 0x48) = 8;
        slot[10] = func_006B8780(g, (s32)(e + 0x50), e);
    }
    g->unk30 = 0;
    g->unk34 = g->unk28[0];
    g->unk40 = (s32)q - g->unk18;
    g->unk50 = g->unk4;
    g->unk58 = 0;
    g->unk5C = 0;
    g->unk60 = -2;
    g->unk64 = 0;
    g->unk68 = 0x80808080;
    return ((s32)q + 0x3F) & ~0x3F;
}

#ifdef NON_MATCHING


/* resolve_and_decode_item_name_for_obtained_notification_candidate, File 2 version (0x6BC4B0): 19 words differ (register and load order in the second search loop). */
typedef struct {
    u16 base;
    u16 count;
} NameRange;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern u8 *D_24B230;
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string(u8 *src, s8 *dst);
s8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 id) {
    s32 v = id & 0xFFFF;
    s8 *buf = D_00723FA2;
    u8 *src = NULL;
    u8 *rec;
    u8 *tbl;
    u8 *p;
    s32 i;
    s32 key;
    u32 start;
    u32 end;
    u32 base;

    D_00723FA2[0] = 0;
    if (v >= 0x2710) {
        rec = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3137BA));
        if (rec != NULL) {
            key = (u16)id - D_00723EC4[0];
            p = rec + 4;
            for (i = 0; i < 0x20; i++, p += 4) {
                if (key == p[3]) {
                    break;
                }
            }
            if (i <= (s32)rec[3]) {
                src = rec + (i << 6) + 0x84;
            }
        }
    } else {
        tbl = D_24B230;
        if (tbl != NULL) {
            i = 0;
            while (i < 9) {
                if (v < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                    break;
                }
                i++;
            }
            if (!(i < 9)) {
                i = 8;
            }
            base = D_006FE4E0[i].base;
            start = D_006FE508[i];
            i = D_006FE509[i];
            key = v - base;
            p = tbl + 4 + start * 4;
            while ((s32)start <= i) {
                if (key == p[3]) {
                    break;
                }
                start++;
                p += 4;
            }
            if ((s32)start <= i) {
                src = tbl + (start << 6) + 0x204;
            }
        }
    }
    if (src == NULL) {
        return buf;
    }
    decode_ff_xor_message_string(src, buf);
    return D_00723FA2;
}


#endif
