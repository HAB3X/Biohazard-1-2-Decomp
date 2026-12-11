/* NETWK.BIN, File 1: small functions of the work at D_0068C5F0 (File 2 keeps the same work behind a pointer, in its cnf_work.c). */
#include "mh1/types.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"

typedef struct {
    u8 pad0;
    u8 unk1;                        /* 0x1: the step of one page */
    u8 unk2;                        /* 0x2: the step of another */
    u8 pad3;
    s16 unk4;                       /* 0x4 */
    s16 unk6;                       /* 0x6 */
} F1CnfWork;

extern F1CnfWork D_0068C5F0[];
extern s8 D_0031F86F[];
void func_001BA7A0(s32);
void empty_stub_f1a0(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void func_0058D750(void);
void func_0058DE80(void);
void func_0058DEC0(u8);
void ui_menu_item_add_a(s32);
s32 func_0058D530(void);
s32 input_bit200_check_act_v2(void);
void redraw_flags_hide_transition(s32);
void Ncm_spr_kill_all_ex_BG(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_err_mssage_disp_req(u8);

s32 func_00597570(void) {
    s32 r = 0;

    switch (D_0068C5F0[0].unk1) {
    case 0:
        func_001BA7A0(0xA);
        D_0068C5F0[0].unk1++;
        empty_stub_f1a0();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        D_0068C5F0[0].unk6 = 0xA;
        func_0058D750();
        break;
    case 1:
        if (D_0068C5F0[0].unk6 > 0) {
            D_0068C5F0[0].unk6--;
            if (D_0068C5F0[0].unk6 == 0) {
                func_0058DE80();
            }
        } else {
            func_0058DEC0(0x35);
            func_0058DEC0(1);
            ui_menu_item_add_a(3);
            if (func_0058D530() != 0) {
                D_0068C5F0[0].unk1 = 3;
                redraw_flags_hide_transition(0x10000);
                func_0058D750();
                D_0068C5F0[0].unk4 = 0xF;
            } else if (input_bit200_check_act_v2() != 0) {
                redraw_flags_hide_transition(0x10000);
                D_0068C5F0[0].unk4 = 1;
                D_0068C5F0[0].unk1 = 0xA;
            }
        }
        break;
    case 3:
        func_0058DEC0(0x35);
        if (D_0068C5F0[0].unk4 > 0) {
            D_0068C5F0[0].unk4--;
        }
        D_0068C5F0[0].unk1++;
    case 4:
        r = 1;
        break;
    case 10:
        D_0068C5F0[0].unk1++;
    case 11:
        r = -1;
        break;
    }
    return r;
}

s32 func_00598B80(void) {
    s32 r = 0;

    switch (D_0068C5F0[0].unk2) {
    case 0:
        (D_0068C5F0[0].unk2)++;
        D_0068C5F0[0].unk4 = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--D_0068C5F0[0].unk4 <= 0) {
            D_0068C5F0[0].unk2++;
            D_0068C5F0[0].unk4 = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        switch (D_0031F86F[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--D_0068C5F0[0].unk4 <= 0) {
            D_0068C5F0[0].unk2++;
        } else if (D_0068C5F0[0].unk4 <= 0x1E0 && func_0058D530() != 0) {
            D_0068C5F0[0].unk2++;
        }
        break;
    case 3:
        (D_0068C5F0[0].unk2)++;
    case 4:
        r = 1;
        break;
    }
    return r;
}

typedef struct {
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
    s16 colHi;
    u16 colLo;
} F1SprDef;                         /* 0x14 */

typedef struct {
    s16 x, y, w, h;
    s32 color;
    s16 u0, v0, u1, v1;
} F1SprDesc;

s32 emit_textured_sprite_from_desc(F1SprDesc *);

/* Draws count sprite definitions, shifting each down by dy and trimming one pixel off the right texture edge. */
void func_00591AE0(F1SprDef *def, s32 count, long dy);
#ifdef NON_MATCHING   /* the original keeps the addresses of the descriptor fields in saved registers and writes through them (72 words against 56); this plain struct version does not */
void func_00591AE0(F1SprDef *def, s32 count, long dy) {
    F1SprDesc d;
    s32 i;

    for (i = 0; i < count; i++) {
        d.x = def->x;
        d.y = def->y;
        d.y += (s16)dy;
        d.w = def->w;
        d.h = def->h;
        d.u0 = def->u0;
        d.v0 = def->v0;
        d.u1 = def->u1;
        d.u1 -= 1;
        d.v1 = def->v1;
        d.color = (def->colHi << 16) | def->colLo;
        def++;
        emit_textured_sprite_from_desc(&d);
    }
}
#endif
extern char *D_0023B628;
extern s16 D_0068C5F6[];
void set_second_font_clut(s32, char *);
void set_second_font_color(u32);
void set_font_glyph_sizes(s32, s32);
void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_formatted_default_font_text(char *);
int strlen();

/* Draws the countdown (seconds left, two digits at most) centred on the lower screen. */
void func_00595320(void) {
    char buf[8];
    char *p;
    char *d;
    s32 sec;
    s32 tens;
    s32 ones;
    s16 len;

    if (D_0068C5F6[0] > 0) {
        D_0068C5F6[0]--;
    }
    sec = D_0068C5F6[0] / 30;
    tens = sec / 10;
    ones = sec % 10;
    p = buf;
    if (tens > 0) {
        d = D_0023B628 + tens * 2;
        p[0] = d[0];
        p[1] = d[1];
        p += 2;
    }
    d = D_0023B628 + ones * 2;
    p[0] = d[0];
    p[1] = d[1];
    p[2] = 0;
    set_second_font_clut(0, p);
    set_second_font_color(0x80808080);
    set_font_glyph_sizes(0x16, 0x14);
    set_active_font_draw_order_second_entry(-0x12);
    len = strlen(buf);
    set_active_font_cursor_xy_second_entry((0x280 - len * 0xB) / 2, 0x160);
    draw_formatted_default_font_text(buf);
    set_active_font_draw_order_second_entry(-2);
}

void copy_quadwords_forward_nonzero_count(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
extern u32 D_005E6B70[];        /* textured sprite packet */
/* A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's
   width. */
void emit_scaled_browser_textured_sprite_packet_with_caller_depth(F1SprDesc *s, s32 z) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        copy_quadwords_forward_nonzero_count((u128 *)D_005E6B70, (u128 *)PS2_SPR(0x70000000), 3);
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
