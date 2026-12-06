/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"

extern f32 D_0024B098;
extern f32 D_0024B09C;
extern s32 D_00568710[];
s32 flSetRenderState(s32, s32);
s32 tail_alias_texture_palette_residency_list_admission_candidate(s32, s32 *);
s32 initialize_render_state_if_flag_clear_candidate();
s32 publish_combined_render_mode_from_two_lookup_tables(s32, s32);
s32 func_0054E6B0(f32, s32 *);
s32 rescache_lookup_current(s32);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
} PageWork;

extern u8 *D_0023BE40;          /* the demo screen's work (lists.c) */

void func_005442B0(void);

void func_005442B0(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(9);
    if (sp1C != 0) {
        initialize_render_state_if_flag_clear_candidate();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &sp1C);
        flSetRenderState(4, sp1C);
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        func_0054E6B0(D_0024B098, D_00568710);
        func_0054E6B0(D_0024B09C, D_00568710);
    }
}

/* The same as func_005442B0, not on page 5 steps 2 and 3. */
void func_00564340(void) {
    s32 sp1C;

    if (((PageWork *)D_0023BE40)->unk1 == 5) {
        if (((PageWork *)D_0023BE40)->unk4 == 2 || ((PageWork *)D_0023BE40)->unk4 == 3) {
            return;
        }
    }
    sp1C = rescache_lookup_current(9);
    if (sp1C != 0) {
        initialize_render_state_if_flag_clear_candidate();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &sp1C);
        flSetRenderState(4, sp1C);
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        func_0054E6B0(D_0024B098, D_00568710);
        func_0054E6B0(D_0024B09C, D_00568710);
    }
}

void copy_quadwords_forward_nonzero_count(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_packed_color_components_to_guest_half_intensity_range_candidate(u32 c, s32 alphaOnly);
extern u32 D_005688C0[];        /* the filled rectangle's packet */

/* A filled rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's
   width; as func_00548EB0 without a texture. */
void func_0054E4B0(Rect2D *r, s32 z) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x0 = 16.0f * (r->x0 * sx);
        y0 = r->y0 * 16;
        x1 = 16.0f * (r->x1 * sx);
        y1 = r->y1 * 16;
        if (flPs2State.field == 0) {
            y0 >>= 1;
            y1 >>= 1;
        }
        x0 += ox;
        x1 += ox;
        y0 += oy;
        y1 += oy;
        copy_quadwords_forward_nonzero_count((u128 *)D_005688C0, (u128 *)PS2_SPR(0x70000000), 3);
        c = convert_packed_color_components_to_guest_half_intensity_range_candidate(r->color, 1);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
