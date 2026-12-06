/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/hddwork.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "mcjob.h"
void func_001B43C0(char *s);
void func_001B7130(char *s);
/* Text with <tags>: "<Cn>" sets colour n. */
s32 classify_next_font_character_byte_span_and_full_width_flag_candidate(char *s);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(char *s);

char *copy_angle_tag_contents_and_return_after_closing_bracket_candidate(char *s, char *tag);
char *copy_font_character_run_until_single_byte_angle_opener_candidate(char *s, char *out);
void apply_uppercase_C_digit_tag_palette_with_fixed_alpha_candidate(u8 *tag);

/* Draws a line of tagged text at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0. */
s32 func_001C2250(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_cursor_xy_candidate(x, y);
    while (*s != 0) {
        if ((p = copy_angle_tag_contents_and_return_after_closing_bracket_candidate(s, text)) == NULL) {
            s = copy_font_character_run_until_single_byte_angle_opener_candidate(s, text);
            if (max == 0) {
                func_001B7130(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_next_font_character_byte_span_and_full_width_flag_candidate(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    func_001B7130(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            apply_uppercase_C_digit_tag_palette_with_fixed_alpha_candidate((u8 *)text);
            s = p;
        }
    }
    return 0;
}
