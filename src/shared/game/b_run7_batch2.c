/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    s32 active;       /* 0x00 */
    u8 pad04[0x1C];
    u32 tagA[2];      /* 0x20 */
    u32 *bufA[2];     /* 0x28 */
    s32 sideA;        /* 0x30 */
    u32 *curA;        /* 0x34 */
    u8 pad38[0x10];
    s32 pendingA;     /* 0x48 */
    s32 prevPendingA; /* 0x4C */
    u8 pad50[0x5C];
    u32 tagB[2];      /* 0xAC */
    u32 *bufB[2];     /* 0xB4 */
    s32 sideB;        /* 0xBC */
    u32 *curB;        /* 0xC0 */
    u8 padC4[0xC];
    s32 pendingB;     /* 0xD0 */
} MapDraw;

extern MapDraw D_00720AA0;
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
void flSetRenderState(s32 id, s32 value);

/* Sends the buffered file icon packet to the drawing hardware and swaps the packet buffers. */
void enqueue_file_icon_packet(void) {
    MapDraw *d = &D_00720AA0;
    u32 *p;

    if (*(u8 *)VER(0x3065D5, 0x3137F5) != 1) {
        D_00720AA0.active = 0;
    } else if (d->pendingB != 0) {
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        p = d->curB;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue(d->tagB[d->sideB] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
    }
    d->pendingB = 0;
    d->sideB ^= 1;
    d->curB = d->bufB[d->sideB];
}

/* Sends the buffered item icon map packet to the drawing hardware and swaps the packet buffers. */
void enqueue_item_icon_map_packets(void) {
    MapDraw *d = &D_00720AA0;
    u32 *p;

    if (*(u8 *)VER(0x3065D5, 0x3137F5) != 1) {
        D_00720AA0.active = 0;
    } else if (d->active != 0 && d->pendingA != 0) {
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        p = d->curA;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue(d->tagA[d->sideA] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
    }
    d->sideA ^= 1;
    d->curA = d->bufA[d->sideA];
    d->prevPendingA = d->pendingA;
    d->pendingA = 0;
}

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;

extern I60 D_0071A040[];
extern I60 D_0071A048[];
extern Vec3 D_006E5548;
extern f32 D_00239E18;
void flvecRotY(f32 angle, f32 *v);
void activate_actor_animation_track_banks(Thing *t);

/* Moves the actor along its offset while its motion plays and, at frame 18, starts the next motion at its saved
   position. */
void step_roster_approach(Thing *t) {
    Vec3 v;

    t->unk32 = 0xFF;
    t->pos[0] = t->pos[0] + t->unkCC;
    t->pos[2] = t->pos[2] + FIELD(t, f32, 0xD4);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].unk0 < 18.0f)) {
        t->act[2]++;
        FIELD(t, s8, VER(0xB1E, 0xB36)) = 0;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x6B, 0x3A), 0);
        activate_actor_animation_track_banks(t);
        v = D_006E5548;
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &v.x);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
    }
}

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

typedef struct {
    f32 v[4];
} Quad;
extern Quad *D_0023B028;
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start, f32 blend);

#ifdef VERSION_F2
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
#endif
/* Shows the actor, sets its start values and starts idle motion 0x64. */
void initialize_actor_parity_idle_motion64(Thing *t) {
    Quad *p;

    t->act[0]++;
    t->visible = 1;
    FIELD(t, s8, VER(0x553, 0x54F)) = 0;
    t->unkF0 = 1.0f;
    FIELD(t, s8, VER(0xC80, 0xC9C)) = 0;
    p = D_0023B028;
    FIELD(t, Quad, VER(0xC70, 0xC8C)) = *p;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, VER(0xC70, 0xC8C));
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
#else
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x64, 0.0f, 0.0f);
#endif
    activate_actor_animation_track_banks(t);
}

void func_006C5950(Thing *t, void *rec, s32 kind);
void place_actor_from_last_matching_category_one_scene_record_candidate(Thing *t, void *rec);
void place_actor_from_category_six_record_selected_by_id_and_side_bit_candidate(Thing *t, void *rec);
void refresh_single_actor_active_room_transition_candidate(Thing *t, s32 a);

/* When the room matches, places the actor from the scene record of the given kind. */
void initialize_actor_room_and_dispatch_matching_scene_placement_candidate(Thing *t, s16 id, void *rec, s32 kind) {
    if (*(u16 *)VER(0x3065AC, 0x3137BC) == (u16)id) {
        switch ((u8)kind) {
        case 1:
        case 5:
            func_006C5950(t, rec, kind);
            break;
        case 2:
            place_actor_from_last_matching_category_one_scene_record_candidate(t, rec);
            break;
        case 4:
            place_actor_from_category_six_record_selected_by_id_and_side_bit_candidate(t, rec);
            break;
        case 6:
            place_actor_from_last_matching_category_one_scene_record_candidate(t, rec);
            break;
        }
    }
    FIELD(t, s16, 0x1E2) = id;
    refresh_single_actor_active_room_transition_candidate(t, 1);
}


/* An item icon: its texture size, GS addresses and the placement values of its sprite. */
typedef struct {
    u8 pad00[4];
    s32 texW;           /* 0x04 */
    u8 pad08[0x30];
    u32 tbp;            /* 0x38 */
    u32 cbp;            /* 0x3C */
    u8 pad40[0x10];
    s32 sprW;           /* 0x50 */
    u8 pad54[4];
    s32 sprX;           /* 0x58 */
    s32 sprY;           /* 0x5C */
    u32 depth;          /* 0x60 */
    s32 clutIndex;      /* 0x64 */
    u32 color;          /* 0x68 */
} ItemIcon;

extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_00281DB4[];
u32 *append_gs_image_upload_dma_packet();

/* Queues an item icon's texture upload, then draws it as one textured sprite; shift scales the sprite width. */
u32 *append_item_icon_texture_upload_and_textured_sprite_packet_candidate(ItemIcon *icon, u32 *p, u32 src, s32 shift);
#ifdef NON_MATCHING   /* 194 vs 192 instructions: the height lives in t3 and the sprite x offset in a2 where the original has a2 and a3; the sprite and texture packet words are identical */
u32 *append_item_icon_texture_upload_and_textured_sprite_packet_candidate(ItemIcon *icon, u32 *p, u32 src, s32 shift) {
    s32 i;
    s32 offY;
    u32 height;
    s32 offX;
    s32 x;
    s32 y;
    u32 width;
    u32 texW;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 cbp;
    f32 scale;

    p = append_gs_image_upload_dma_packet(p, src, icon->tbp, 1, 0x13, 0, 0, icon->texW, icon->texW);
    offY = icon->sprY << 4;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = icon->sprW << 4;
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (s32)((f32)(icon->sprX << 4) * scale);
    width = (u32)((f32)(height >> shift) * scale);
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
    cbp = icon->cbp;
    texW = icon->texW << 4;
    for (i = 0; i < icon->clutIndex; i++, cbp += 4) {
    }
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0x9930 << 16) | 0x4000) | ((u64)5 << 32))) | ((u64)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = icon->color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)icon->depth << 32);
    ((u64 *)p)[16] = (u64)(texW >> shift) - 8 | ((u64)(texW - 8) << 16);
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)icon->depth << 32);
    return p + 36;
}
#endif
