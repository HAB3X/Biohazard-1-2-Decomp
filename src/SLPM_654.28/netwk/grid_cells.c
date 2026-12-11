/* NETWK.BIN, File 1: what a scene's fifty-unit grid holds at a position. */
#include "common.h"
#include "mh1/types.h"

/* A scene's grid header (load_scene_grid_header_and_fixed_bitmap): the origin, the size in cells and one bit per
   cell, 96 columns of 3 words. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 w;
    s16 h;
    u32 blocked[96][3];             /* 0x10 */
} NetGridMap;

s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g);

/* The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position. */
s8 classify_grid_position(s32 *cell, f32 *pos, NetGridMap *g) {
    s8 r = 0;

    if (cell == 0 || pos == 0) {
        return -1;
    }
    if ((s8)xz_to_grid_coords(cell, pos, g) != 0) {
        if (g->blocked[cell[0]][cell[1] >> 5] & (1 << (cell[1] & 0x1F))) {
            r = 1;
        }
    } else {
        r = 2;
    }
    return r;
}

typedef struct {
    s32 type;
    s32 count;
    s32 offset;
} NetSceneFogHead;

typedef struct {
    s32 pad0;
    f32 color[4];       /* 0x4 */
    f32 pad14[8];
    f32 dir[3];         /* 0x34 */
    f32 pad40[11];
} NetFogState;

extern Vec3 D_005DE368;
extern char D_005F2800[];
extern char D_005F2808[];
extern NetSceneFogHead *D_003065DC[];

s32 sprintf(char *buf, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flSetRenderState(s32 cmd, void *arg);

/* Loads a scene's fog file and applies its first record to the render state. */
void load_scene_fog_and_apply_first_record(s32 scene);
#ifdef NON_MATCHING   /* 3 words more than the original: the original tests the record count with it loaded into a1 in the delay slot of the type test, then bnez/nop/b for the early return; here a single beqz to the exit */
void load_scene_fog_and_apply_first_record(s32 scene) {
    Vec3 axis = D_005DE368;
    char name[64];
    NetSceneFogHead *head = D_003065DC[0];
    f32 mat[16];
    NetFogState fog;
    u8 *rec;

    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        if (head->type == 2) {
            if (head->count == 0) {
                return;
            }
            rec = (u8 *)D_003065DC[0] + head->offset;
            memset(&fog, 0, 0x68);
            rec += 0x24;
            memcpy(fog.color, rec, 0x10);
            func_00340310(*(s32 *)(rec + 0x30), *(s32 *)(rec + 0x34), 0, mat);
            flvecApplyMat33(fog.dir, &axis.x, mat);
            flSetRenderState(0x5A, &fog);
        }
    }
}
#endif

/* The avatar scene's step state: the step at 0x11 and the delay counter at 0x16. */
typedef struct {
    u8 pad0[0x11];
    s8 step;
    u8 pad12[4];
    s16 delay;
} AvatarSceneStep;

void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void clear_overlay_callback_pool(void);
void func_34AAE0(void);
void release_audio_channel_zero_adapter(void);
void ui_sound_play_a(s32 a, s32 b);
void ui_sound_play_b(s32 a, s32 b);
void draw_status_sprite_three_passes(void);
void load_eight_avatar_models_and_motion_tables_once_candidate(void);

/* One step of the avatar scene start-up: audio ramp, short delays, sprites and models; 1 once the last step ran. */
s32 prepare_avatar_scene_with_audio_and_short_update_delays(AvatarSceneStep *s);
#ifdef NON_MATCHING   /* 6 extra words and other registers: the step is held in a0 with the case numbers in v1, the original holds the step in v1 and the numbers in v0, and shares one exit that returns 0 */
s32 prepare_avatar_scene_with_audio_and_short_update_delays(AvatarSceneStep *s) {
    switch (s->step) {
    case 0:
        if (*(s8 *)0x8B90A3 == 0) {
            s->delay = 10;
            s->step++;
            configure_stream_channel_level_ramp(0, 0, 10);
            return 0;
        }
        break;
    case 1:
        if (--s->delay < 0) {
            clear_overlay_callback_pool();
            s->step++;
            func_34AAE0();
            release_audio_channel_zero_adapter();
            s->delay = 0;
            s->delay = 10;
        }
        return 0;
    case 2:
        if (--s->delay < 0) {
            ui_sound_play_a(0, 1);
            s->step++;
        }
        return 0;
    case 3:
        draw_status_sprite_three_passes();
        s->step++;
        return 0;
    case 4:
        load_eight_avatar_models_and_motion_tables_once_candidate();
        ui_sound_play_b(0, 1);
        return 1;
    default:
        return 0;
    }
}
#endif

typedef struct {
    u8 unk_0x0[0xE];
    s8 unk_0xE;
    s8 step;
    u8 unk_0x10[6];
    s16 timer;                      /* 0x16 */
    u8 unk_0x18[0x4BF0 - 0x18];
    u8 request;                     /* 0x4BF0 */
    u8 unk_0x4BF1[3];
    char message[1];                /* 0x4BF4 */
} NetSessionTextWork;

extern char D_005F28A0[];
extern u8 jtbl_005F2930[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_0054E750(void);
void cnLBS_Read_TopInformation(void *);
void cnLBS_Get_TopInformation(void *);
s32 can_enter_room_for_mode(u8);
void clear_overlay_callback_pool(void);
void enable_special_black_overlay_pass(void);
void ui_sound_play_a(s32, s32);
void ui_sound_play_b(s32, s32);
s32 ui_sound_is_idle(void);
void create_modal_for_tagged_text(s32, char *);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);

/* Steps the session text screen: reads the top information, shows the message and waits for button 0x20. */
void request_session_text_and_display_when_priority_admitted(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        timeout_counter_reset();
        cnLBS_Read_TopInformation(func_0054E750);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->step++;
        cnLBS_Get_TopInformation(&w->request);
        break;
    case 3:
        if (can_enter_room_for_mode(w->request)) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            ui_sound_play_a(0, 0xA);
        } else {
            w->step = 7;
        }
        break;
    case 4:
        if (ui_sound_is_idle()) {
            w->step++;
            w->timer = 0x4C;
            create_modal_for_tagged_text(0x14, w->message);
        }
        break;
    case 5:
        if (w->timer != 0) {
            w->timer--;
            if ((s8)w->timer < 0) {
                w->timer = 0;
            }
        } else {
            if (input_pressed(0x20)) {
                w->step++;
                request_bank12_sound_by_event(1);
                ui_sound_play_b(0, 0xA);
            }
            ui_draw_set_color(4);
            func_00542BF0(0xD2, 0x160, 2, D_005F28A0);
        }
        break;
    case 6:
        if (ui_sound_is_idle()) {
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            w->unk_0xE = 7;
            w->step = 0;
        }
        break;
    case 7:
        break;
    }
}
extern s32 D_003065F4[];

/* The lobby avatar record for a slot: the buffer base plus 0x10E0 bytes per slot. */
s32 resolve_lobby_avatar_slot_without_bounds_check(s32 slot);
#ifdef NON_MATCHING   /* 4 words: the compiler loads the buffer pointer after the multiply, the original loads it first and uses another temp register */
s32 resolve_lobby_avatar_slot_without_bounds_check(s32 slot) {
    return D_003065F4[0] + slot * 0x10E0;
}
#endif
typedef struct {
    f32 a[4];           /* 0x0 */
    f32 b[4];           /* 0x10 */
    f32 c[3];           /* 0x20 */
    f32 d;              /* 0x2C */
    f32 e;              /* 0x30 */
} NetSceneLightRec;

typedef struct {
    s32 type;
    s32 count;
    s32 offset;
    u8 pad[0x68];
    NetSceneLightRec recs[1];   /* 0x74 */
} NetSceneLightHead;

extern s8 D_0023C044;
void *func_00549BA0(void *src, u8 a, u8 b, void *pool);

/* Loads a scene's light file and adds each of its records to the pool of eight. */
void load_scene_lights_and_populate_eight_record_pool(void *pool, s32 scene);
#ifdef NON_MATCHING   /* 2 words more: the original loads the record count into a1 in the delay slot of the type test, then bnez/nop/b for the early return; here a single beqz to the exit, and base/src land in swapped saved registers */
void load_scene_lights_and_populate_eight_record_pool(void *pool, s32 scene) {
    NetSceneLightHead *head;
    char name[64];
    NetSceneLightRec rec;
    f32 *pb;
    f32 *pc;
    f32 *pd;
    f32 *pe;
    NetSceneLightHead *base;
    NetSceneLightRec *src;
    u32 i;

    memset(pool, 0, 0x1C0);
    head = (NetSceneLightHead *)D_003065DC[0];
    D_0023C044 = 0;
    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        if (head->type == 4) {
            if (head->count == 0) {
                return;
            }
            base = (NetSceneLightHead *)((u8 *)D_003065DC[0] + head->offset);
            i = 0;
            pb = rec.b;
            pd = &rec.d;
            pe = &rec.e;
            pc = rec.c;
            for (; i < base->count; i++) {
                src = &base->recs[i];
                memcpy(rec.a, src->a, 0x10);
                memcpy(pb, src->b, 0x10);
                memcpy(pc, src->c, 0xC);
                *pd = src->d;
                *pe = src->e;
                func_00549BA0(&rec, 0, 1, pool);
            }
        }
    }
}
#endif
