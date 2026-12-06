/* The boot logos: full-screen pictures from demo_com.tex (texture ids 1-3). */
#include "common.h"
#include "sprite2d.h"

s32 rescache_lookup_current(s32 n);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
extern u8 D_002168A0[];

extern Sprite2D D_00217340[2];  /* 512 wide (logo 1) and 640 wide (logos 2, 3) */

s32 rescache_lookup_current(s32 id);
void initialize_render_state_if_flag_clear_candidate(void);
void flSetRenderState(s32 cmd, u32 arg);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
s32 tail_alias_texture_palette_residency_list_admission_candidate(s32 n, s32 *handles);
s32 emit_textured_sprite_from_signed_halfword_descriptor_candidate(Sprite2D *s);

#ifdef VERSION_F2
#define D_00216880 f2_D_0021BFA0
s32 flPS2DmaWait(void);
#endif
extern Sprite2D D_00216880;
void func_001B9140(s32 a);

void draw_transition_panel_from_status_texture_handle_candidate(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
    if (tex != 0) {
        initialize_render_state_if_flag_clear_candidate();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        emit_textured_sprite_from_signed_halfword_descriptor_candidate(&D_00217340[wide]);
    }
}

/* The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames. */
void draw_status_sprite_three_passes_after_frame_drain_candidate(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        for (i = 0; i < 3; i++) {
            func_001B9140(1);
            publish_combined_render_mode_from_two_lookup_tables(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
            flSetRenderState(4, tex);
            emit_textured_sprite_from_signed_halfword_descriptor_candidate(&D_00216880);
        }
    }
}

/* Draws the picture of D_002168A0 with the texture loaded for the current slot. */
void draw_status_sprite_with_current_render_context_candidate(void) {
    s32 tex = rescache_lookup_current(0);

    if (tex != 0) {
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
        flSetRenderState(4, tex);
        emit_textured_sprite_from_signed_halfword_descriptor_candidate((Sprite2D *)D_002168A0);
    }
}
