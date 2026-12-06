/* The memory card: the save-data screens (HddWork, one step a frame), their messages in tagged text,
   and the card job (McJob over libmc2) that checks the card and reads or writes the save. */
#ifdef VERSION_F2   /* File 2's name */
#define draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate func_001B7130
#endif
#include "common.h"
#include "options.h"
#include "cri.h"
#include "mcjob.h"

extern u32 D_48C020[];
extern u8 D_00306658[];
extern u8 D_00324580[], D_00334580[];

s32 queue_card_command_three_for_selected_handle_and_poll_candidate(McJob *mc);
s32 queue_card_command_four_for_selected_handle_and_poll_candidate(McJob *mc);
s32 Card_DeleteDir(McJob *mc);
void mc_act_return(McJob *mc);

void sceMc2End(void);
s32 sceMc2DeleteSocket(s32 socket);
void func_001B9410(void);

extern u8 D_00306390[];

extern u8 D_00301D60[];

typedef struct {
    u8 unk0;
    s8 state;           /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03: step within a screen's step */
    u8 unk4[4];
    s16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    s16 trigger;        /* 0x0C */
    u8 unkE[2];
    s32 unk10;
    s32 unk14;
    u8 unk18[4];
    s32 kind;           /* 0x1C */
    s32 mode;           /* 0x20 */
    s32 unk24;
    s32 unk28;
    s32 msg;            /* 0x2C: message shown */
    s32 yesNo;          /* 0x30: a yes/no choice is shown */
    s32 error;          /* 0x34 */
    s32 cursor;         /* 0x38: 1 yes, 0 no */
    s32 unk3C;
    s32 loaded;         /* 0x40 */
    u8 unk44[0xD4 - 0x44];
    s32 x;              /* 0xD4 */
    s32 y;              /* 0xD8 */
    s32 wide;           /* 0xDC */
    s32 unkE0;
    s32 buf0;           /* 0xE4: 0x100 bytes */
    s32 buf1;           /* 0xE8: 0x40000 bytes */
    s32 buf2;           /* 0xEC: 0x40000 bytes */
    s32 buf3;           /* 0xF0 */
} HddWork;

extern HddWork *D_0023BBE0;
extern s32 D_003065DC[];        /* (Options) work memory */

void *memset(void *dst, s32 c, u32 n);
extern u32 *D_00218050[];

extern s32 bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate(s32 *pack);
typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

typedef struct {
    u8 weekday;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} SaveTime;

s32 sceCdReadClock(sceCdCLOCK *clock);
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);
extern sceCdCLOCK D_0023BBD0;
void pack_bcd_clock_into_card_timestamp_and_weekday_candidate(SaveTime *t);
void func_001C34C0(u8 *a);
void func_001C3510(u8 *b);
void func_001C3550(u8 *a, u8 *b);
void capture_8000_and_40_byte_tail_snapshot_sections_candidate(u8 *b);
void encode_fixed_length_save_payload_with_rng_seed_and_halfword_checksum_candidate(u16 *s);

extern u8 D_00306658[];
extern u8 D_002FAD60[];
extern u8 D_002F88B0[];
extern s32 D_003063E0[];
extern s32 D_003063E8[];
extern s32 D_003063F8[];
extern u8 D_00306646[];
s32 McActResult(void);
void McActMain(void);
extern char D_00234A88[], D_00234A90[], D_00234A98[], D_00234AA0[], D_00234AA8[];
void copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(const char *src, char *dst);
void set_active_font_palette_index_word_candidate(s32 clut);
void set_active_font_packed_rgba_candidate(u32 color);
void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
char *strstr(const char *s, const char *find);
char *strcat(char *dst, const char *src);
s32 func_001C0FD0(HddWork *w);
s32 func_001C1400(HddWork *w);
s32 func_001C1840(HddWork *w);
s32 func_001C1BF0(HddWork *w);
s32 func_001C1F00(HddWork *w);
s32 func_001C25F0(HddWork *w);
s32 func_001C2BC0(HddWork *w);
s32 func_001C2EE0(HddWork *w);
s32 func_001C3020(HddWork *w);

/* Memory card job: one step of the current operation per frame. */
typedef void (*McStep)(McJob *mc);

extern McStep D_00217570[];
void MWSFD_GetCcirFx(void);
void MWSFD_CnvFrmUpHalfARGB8888(void);
extern s32 ps2_v_counter;
void McActSave0Set(s32 a, s32 buf, s32 c);
void McActLoadSet(s32 a, s32 buf);
void McActNewClr(void);
void func_001C3150(HddWork *w);
void func_001C33F0(HddWork *w);
s32 func_001C37F0(HddWork *w);
void request_card_confirmation_sound_event_zero_bank_zero_candidate(void);
void PlComebackCameraRequest(void);
extern u8 D_002F88D2[];
s32 sprintf(char *buf, const char *fmt, ...);
extern char D_00232370[];   /* "%s/%s" */
extern char D_00232368[];   /* the pattern: "%s", a slash and a star */

/* Save-data screen messages: lines of text, NULL-terminated. */
extern char **D_00217E40[];

void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
void set_active_font_packed_rgba_candidate(u32 color);
void func_001B43C0(char *s);
s32 draw_uppercase_color_tagged_text_with_optional_character_limit_candidate(s32 x, s32 y, char *s, s32 max);
s32 draw_direct_uppercase_tagged_text_at_depth_minus_two_candidate(s32 x, s32 y, char *s, s32 max);
void copy_three_low_decimal_digits_as_two_byte_glyphs_without_terminator_candidate(char *buf, s32 n);
char *strstr(const char *s, const char *find);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
s32 classify_next_font_character_byte_span_and_full_width_flag_candidate(char *s);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void set_active_font_draw_order_word78_candidate(s32 z);
void draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(char *s);
extern u32 D_00218480[];    /* text colours */
extern char D_00217E20[];   /* "０１２...９" */
char *strncpy(char *dst, const char *src, u32 n);
extern McInfo D_00308C28;
extern McDirEntry D_00308BF0;
extern char D_00308C40[];       /* a file name being deleted */
extern char D_00232378[];       /* "%s" */
extern char D_002323A0[];       /* "%s%s" */
extern u8 D_002175A0[], D_002175D0[], D_00217600[];             /* icon.sys lights, layout 0 */
extern u8 D_00217610[], D_00217650[], D_00217680[], D_002176B0[]; /* background and lights, layout 1 */
u32 strlen(const char *s);
void populate_card_icon_sys_titles_filenames_lighting_and_colors_candidate(McJob *mc);

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

extern u8 *D_0030660C[];        /* a message pack: {u32, then {offset, count} entries} */
extern char D_00234B68[];       /* the save pack's name */
extern s32 D_00239FF0[2];
extern u8 D_0030665C[];
s32 McActNewChk(s32 port);
s32 McActConChk(s32 port);
void McActCheckSet(void);
void McActFormatSet(s32 port);
void McActSaveSet(s32 port, s32 buf);
void capture_timestamp_settings_sections_and_encode_save_container_candidate(HddWork *w);
void func_001C3860(HddWork *w);
s32 func_001C1EB0(HddWork *w);
void load_network_card_icon_asset_and_prepare_manifest_candidate(void *buf);
u16 func_001ADEF0(s32 which);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 c, s32 d, void *s);
s32 decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate(u16 *s);
void restore_snapshot_settings_notify_and_three_profile_flags_candidate(u8 *a);
void restore_first_4234_byte_live_snapshot_section_candidate(u8 *b);
void func_001C3720(u8 *b);
void func_001C3790(u8 *b);

// src: MH1 0x0027FDF0
/* Binary-coded decimal to a number. */
static inline s32 BcdToDec(u8 x) {
    return (x >> 4 & 0xF) * 10 + (x & 0xF);
}

/* The console's clock (BCD) as a save stamp: weekday, second, minute, hour, day, month, year.
   @bug: the weekday formula needs January and February counted as months 13 and 14 of the year before; they
   aren't, so their weekdays come out wrong. */
void pack_bcd_clock_into_card_timestamp_and_weekday_candidate(SaveTime *t) {
    sceCdCLOCK clk;

    if (sceCdReadClock(&clk) == 0) {
        memcpy(&clk, &D_0023BBD0, 8);
    }
    sceScfGetLocalTimefromRTC(&clk);
    t->year = BcdToDec(clk.year) + 2000;
    t->month = BcdToDec(clk.month);
    t->day = BcdToDec(clk.day);
    t->hour = BcdToDec(clk.hour);
    t->minute = BcdToDec(clk.minute);
    t->second = BcdToDec(clk.second);
    t->weekday = (t->day + (t->year + t->year / 4 - t->year / 100 + t->year / 400 + (t->month * 13 + 8) / 5)) % 7;
}

/* Deletes each port's sceMc2 socket and ends the library. */
void func_001BF860(void) {
    McJob *mc = &MemcardWork;
    s32 i;

    for (i = 0; i < mc->ports; i++) {
        sceMc2DeleteSocket(D_0023BBD8[i]);
    }
    sceMc2End();
}

#ifdef VERSION_F2
/* File 2 also keeps the layout's fifth file's name (the directory it works in). */
void McActInit(s32 layout) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
    MemcardWork.layout = layout;
    MemcardWork.unkA4 = 0;
    strcpy((char *)MemcardWork.f2_unk50, mc_file_tbl[layout]->files[4].name);
}
#else
void McActInit(s32 layout) {
    MemcardWork.layout = layout;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
}
#endif

#ifdef VERSION_F2
#define SAVE_KB 0x480
#else
#define SAVE_KB 0x400
#endif

/* Draws the lines of a message at x, y, replacing "%a" with the number SAVE_KB (in the full-width digits of
   language 0) and cutting each line at "%r". */
void draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(char **line, s32 x, s32 y) {
    char digits[0x10];
    char out[0x50];
    char src[0x50];
    char num[0x30];
    char *q;
    char *p;
    Options *opt = &D_00306590;
    char *s;

    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    set_active_font_palette_index_word_candidate(0);
    set_active_font_packed_rgba_candidate(0x80808080);
    while ((s = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, s);
        for (;;) {
            if ((q = strstr(p, D_00234A88)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, D_00234A90);
                p = q + 2;
                if (opt->unk3 == 0) {
                    sprintf(num, D_00234A98, SAVE_KB);
                    copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(num, digits);
                } else {
                    sprintf(digits, D_00234A98, SAVE_KB);
                }
                strcat(out, digits);
                strcat(out, D_00234AA0);
            } else if ((q = strstr(p, D_00234AA8)) != NULL) {
                *q = 0;
            } else {
                break;
            }
        }
        strcat(out, p);
        draw_uppercase_color_tagged_text_with_optional_character_limit_candidate(x, y, out, 0);
        y += 0x14;
    }
}

void func_001C0940(s32 mode, s32 kind) {
    if (D_00306590.unk0) {
        D_0023BBE0 = (HddWork *)(D_003065DC[0] + 0xA0000);
    } else {
        D_0023BBE0 = (HddWork *)(D_003065DC[0] + 0x2BF000);
    }
    memset(D_0023BBE0, 0, sizeof(HddWork));
    D_0023BBE0->buf0 = (s32)D_0023BBE0;
    D_0023BBE0->buf1 = D_0023BBE0->buf0 + 0x100;
    D_0023BBE0->buf2 = D_0023BBE0->buf1 + 0x40000;
    D_0023BBE0->buf3 = D_0023BBE0->buf2 + 0x40000;
    D_0023BBE0->mode = mode;
    D_0023BBE0->kind = kind;
    McActInit(0);
    switch (D_0023BBE0->mode) {
    case 0:
        switch (D_0023BBE0->kind) {
        case 0:
            D_0023BBE0->x = 0x30;
            D_0023BBE0->y = 0x120;
            break;
        case 1:
        case 2:
            D_0023BBE0->wide = 1;
            D_0023BBE0->x = 0x68;
            D_0023BBE0->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (D_0023BBE0->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
            D_0023BBE0->wide = 1;
            D_0023BBE0->x = 0x68;
            D_0023BBE0->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (D_0023BBE0->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            D_0023BBE0->wide = 1;
            D_0023BBE0->x = 0x68;
            D_0023BBE0->y = 0x8C;
            break;
        }
        break;
    case 3:
        switch (D_0023BBE0->kind) {
        case 0:
        case 3:
            break;
        case 1:
        case 2:
        case 4:
            D_0023BBE0->x = 0x68;
            D_0023BBE0->y = 0x8C;
            break;
        }
        break;
    case 4:
        switch (D_0023BBE0->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            D_0023BBE0->wide = 1;
            D_0023BBE0->x = 0x68;
            D_0023BBE0->y = 0x8C;
            break;
        }
        break;
    }
}

/* For modes 0 and 1, clears the HDD caches (D_002FAD60, D_002F88B0). */
void func_001C3860(HddWork *w) {
    switch (w->mode) {
    case 0:
    case 1:
        D_00306658[0] = 0;
        memset(D_002FAD60, 0, 0x7000);
        memset(D_002F88B0, 0, 0x30);
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}

void func_001C3510(u8 *b) {
    memset(b, 0, 0x10000);
    memcpy(b, D_00301D60, 0x4234);
}

/* Fills the header's 16 bytes from D_00306390 and the flag from D_00306646. */
void func_001C34C0(u8 *p) {
    memcpy(p + 8, D_00306390, 0x10);
    p[0x18] = D_00306646[0];
    p[0x19] = 0;
}

/* Shuts down what buf1 holds: its two parts (at 8 and 0x108), then the whole. */
void capture_timestamp_settings_sections_and_encode_save_container_candidate(HddWork *hdd) {
    u8 *w = (u8 *)hdd->buf1;
    u8 *a = w + 8;
    u8 *b = w + 0x108;

    pack_bcd_clock_into_card_timestamp_and_weekday_candidate((SaveTime *)a);
    func_001C34C0(a);
    func_001C3510(b);
    func_001C3550(a, b);
    capture_8000_and_40_byte_tail_snapshot_sections_candidate(b);
    encode_fixed_length_save_payload_with_rng_seed_and_halfword_checksum_candidate((u16 *)w);
}

/* Loads file name into buf through ADXF, waiting for it, then takes the save's files from it. */
void read_card_icon_asset_with_unbounded_cri_poll_and_prepare_manifest_candidate(HddWork *w, s32 buf, char *name) {
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), (void *)buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    w->loaded = 1;
    w->unk28 = bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate((s32 *)buf);
}

/* Boot-time save-data screens: one step per frame, returns 0 when finished. */
s32 func_001C0C20(void) {
    HddWork *w = D_0023BBE0;

    w->held = D_003063E8[0];
    w->pressed = D_003063E0[0];
    w->trigger = D_003063F8[0] | w->pressed;
    switch (w->state) {
    case 0:
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                if (D_00306646[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            case 3:
                w->state = 5;
                break;
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                if (D_00306646[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                if (D_00306646[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 6;
                break;
            case 4:
                w->state = 7;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                if (D_00306646[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        }
        {
            char *name = "MCICON.BIN";
            w->unk10 = 0;
            w->unk14 = 0;
            w->unk24 = 0;
            read_card_icon_asset_with_unbounded_cri_poll_and_prepare_manifest_candidate(w, w->buf3, name);
        }
        break;
    case 1:
        if (func_001C0FD0(w) == 0) {
            return 0;
        }
        break;
    case 2:
        if (func_001C1F00(w) == 0) {
        save_end:
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->unkE0 == 0) {
                return 0;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        if (func_001C1400(w) == 0) {
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->unkE0 == 0) {
                return 0;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        if (func_001C2BC0(w) == 0) {
            goto save_end;
        }
        break;
    case 5:
        if (func_001C25F0(w) == 0) {
            return 0;
        }
        break;
    case 6:
        if (func_001C1BF0(w) == 0) {
            return 0;
        }
        break;
    case 7:
        if (func_001C1840(w) == 0) {
            return 0;
        }
        break;
    case 8:
        if (func_001C2EE0(w) == 0) {
            return 0;
        }
        break;
    case 9:
        if (func_001C3020(w) == 0) {
            return 0;
        }
        break;
    }
    McActMain();
    return 1;
}

// src: MH1-SYM 0x00280CF0
s32 McActResult(void) {
    return MemcardWork.result;
}

/* Takes the file offsets/sizes from a packed file (count, then {offset, size} pairs) into the
   current layout's files 1-4 and returns the save's size in clusters. */
s32 bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate(s32 *pack) {
    s32 blocks;
    s32 j;
    s32 base;
    s32 i;
    s32 n;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    if (pack != NULL) {
        n = pack[1];
        base = (s32)pack;
        pack += 2;
#ifdef VERSION_F2
        for (i = 0; i < 4; i++) {
#else
        for (i = 1; i <= 4; i++) {
#endif
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
    }
    n = 0;
    blocks = 0;
    for (i = 0; i < SAVE_FILES; i++) {
        if (d->files[i].used) {
            blocks += (d->files[i].size + 0x3FF) / 0x400;
            n++;
        }
    }
    blocks += (n + 1) / 2;
    return d->blocks = blocks + 2;
}

void McActMain(void) {
    MWSFD_GetCcirFx();
    D_00217570[MemcardWork.job](&MemcardWork);
    MWSFD_CnvFrmUpHalfARGB8888();
}

/* Job 0: idle. */
// src: MH1-SYM 0x0027FEC0
void mc_act_stop(McJob *mc) {
}

/* Save-data screen, mode 0 (boot): check the memory card in slot 1. */
s32 func_001C0FD0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = 8;
        McActSave0Set(w->unk24, w->buf1, 0);
    case 1:
        switch (r = McActResult()) {
        case -0xFD:
        case -0xFE:
            w->msg = 0;
            w->step = 4;
            w->unk10 = 1;
            break;
        case -0x100:
            w->msg = 0x36;
            w->step = 3;
            w->unk10 = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
            McActLoadSet(w->unk24, w->buf2);
            w->step = 2;
            w->msg = 3;
            break;
        case -0xFB:
            w->msg = 0x36;
            w->step = 3;
            w->unk10 = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case -1:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x1C;
                w->unk10 = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case 2:
                w->msg = 0;
                w->step = 4;
                w->unk10 = 1;
                break;
            case 4:
                w->msg = 0x1D;
                w->unk10 = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case 3:
                w->msg = 0;
                w->step = 4;
                w->unk10 = 1;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (func_001C37F0(w) == 0) {
                w->msg = 0x1A;
                McActNewClr();
                w->step = 4;
                w->error = 0;
                w->unk10 = 0x3C;
            } else {
                D_00306646[0] = 0;
                w->msg = 0x39;
                w->step = 3;
                w->unk10 = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
            break;
        case -0x100:
            w->step = 3;
            w->msg = 0x39;
            w->unk10 = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case -1:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x1C;
                w->unk10 = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case 2:
            case 3:
                w->msg = 0;
                w->step = 4;
                w->unk10 = 1;
                break;
            case 4:
                w->msg = 0x1D;
                w->unk10 = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            }
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 3:
        if (w->pressed & 0x20) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            w->yesNo = 0;
            if (w->cursor == 1) {
                w->step = 0;
            } else {
                w->msg = 0;
                w->step = 4;
                w->unk10 = 1;
            }
        } else if (w->unk10 != 0) {
            w->unk10--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->unk10 = 5;
        }
        break;
    case 4:
        if (--w->unk10 == 0) {
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Starts job 3: read the save into buf. */
// src: MH1-SYM 0x00280180
#ifdef VERSION_F2
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, D_00232370, (char *)MemcardWork.f2_unk50, (char *)MemcardWork.f2_unk50);
    MemcardWork.size = d->files[4].size;
    memset((void *)MemcardWork.buf, 0, MemcardWork.size);
}
#else
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, D_00232370, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}
#endif

/* Starts job 1 (check the card in port 0). */
void McActCheckSet(void) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 1;
    MemcardWork.result = -1;
    MemcardWork.port = 0;
}

/* Starts job 2. */
void McActLoadSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 2;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, D_00232370, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}

/* Starts job 4: write the save from buf. */
#ifdef VERSION_F2
/* Starts job 4: write the save from buf, which holds files 4-6 one after another.
   match: the loop and the last store go through a pointer, the first stores through the name. */
void McActSaveSet(s32 port, s32 buf) {
    s32 i;
    McJob *mc = &MemcardWork;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.result = -1;
    MemcardWork.port = port;
    MemcardWork.job = 4;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.unk8 = 0;
    MemcardWork.f2_unkE4 = 0;
    for (i = 4; i < SAVE_FILES; i++) {
        d->files[i].data = buf;
        buf += d->files[i].size;
        if (i != 4) {
            mc->f2_unkE4 |= 1 << i;
        }
    }
    mc->unkA8 = 1;
}
#else
void McActSaveSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 4;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.unk8 = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, D_00232370, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
    MemcardWork.unkA8 = 1;
}
#endif

/* Starts job 5: format the card in port. */
void McActFormatSet(s32 port) {
    MemcardWork.port = port;
    MemcardWork.step = 0;
    MemcardWork.job = 5;
    MemcardWork.result = -1;
    MemcardWork.unkA8 = 1;
    MemcardWork.sub = 0;
}

/* Makes the save directory (an existing one is fine), then sets its attributes when unk94 is set. */
s32 create_card_profile_directory_and_optionally_set_attributes_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2MkdirAsync(D_0023BBD8[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        if ((u16)mc->mcResult == 0x11) {
            mc->mcResult = 0;
        ok:
            mc->sub = 0;
            return 0;
        }
        if (mc->mcResult < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        if (mc->unk94 == 0) {
            goto ok;
        }
        if (sceMc2ChmodAsync(D_0023BBD8[mc->port], mc->path, 0xF) < 0) {
            goto fail;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Creates the file mc->path: 0 done, 1 failed, -1 while busy. */
s32 create_card_profile_file_with_fixed_attributes_and_poll_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2CreateFileAsync(D_0023BBD8[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Writes mc->size bytes at mc->buf to the file mc->path. */
s32 write_card_profile_file_from_context_buffer_and_poll_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2WriteFileAsync(D_0023BBD8[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Deletes the file mc->path. */
s32 delete_card_profile_path_and_poll_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2DeleteAsync(D_0023BBD8[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Formats the card: 0 done, 1 failed, -1 while busy. The other one-command jobs below answer the same way. */
s32 queue_card_command_three_for_selected_handle_and_poll_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2FormatAsync(D_0023BBD8[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Unformats the card. */
s32 queue_card_command_four_for_selected_handle_and_poll_candidate(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2UnformatAsync(D_0023BBD8[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Deletes the save directory: its files one at a time (while unk8C is set), then the directory. */
s32 Card_DeleteDir(McJob *mc) {
    /* match: the gotos are the blocks the original's cases share */
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->unk8C == 0) {
            goto dir;
        }
    list:
        sprintf(D_00308C40, D_00232368, mc->path);
        mc->sub++;
    case 1:
        if (sceMc2GetDirAsync(D_0023BBD8[mc->port], D_00308C40, 0, 1, &D_00308BF0, &mc->count) < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        if (mc->count > 0) {
            sprintf(D_00308C40, D_00232370, mc->path, D_00308BF0.name);
            mc->flags = 0;
        } else {
        dir:
            sprintf(D_00308C40, D_00232378, mc->path);
            mc->flags = 1;
        }
        if (sceMc2DeleteAsync(D_0023BBD8[mc->port], D_00308C40) < 0) {
            goto fail;
        }
        mc->sub = 3;
        break;
    case 3:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        mc->sub = 0;
        if (mc->flags == 0) {
            goto list;
        }
        return 0;
    }
    return -1;
}

/* Lists the directory mc->path into mc->buf: 0 done, 1 the call or the command failed, -1 while busy. */
s32 func_001BE600(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        *&mc->count = 0;
        if (sceMc2GetDirAsync(D_0023BBD8[mc->port], mc->path, 0, 0x100, (McDirEntry *)mc->buf, &mc->count) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Job: checks that the save file is there with the right size and reads it. */
void service_primary_profile_read_with_slot_metadata_and_size_checks_candidate(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (Card_GetInfo(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (Card_GetDirEntry(mc)) {
        case 0:
            if (D_00308BF0.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            } else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job: writes the save: the directory, then each of the layout's files (replacing one of the wrong size). */
void service_profile_directory_and_five_manifest_file_save_candidate(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        switch (Card_GetInfo(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            populate_card_icon_sys_titles_filenames_lighting_and_colors_candidate(mc);
            sprintf(mc->path, D_00232378, d->files[0].name);
#ifndef VERSION_F2
            mc->unk94 = d->unk8;
#endif
            break;
        }
        break;
    case 1:
        switch (create_card_profile_directory_and_optionally_set_attributes_candidate(mc)) {
        case 0:
            mc->step++;
            mc->unk8 = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
    file:
        if ((mc->used = d->files[mc->unk8].used) == 0) {
            goto next;
        }
        sprintf(mc->path, D_00232370, d->files[0].name, d->files[mc->unk8].name);
        if (mc->unk8 > 0) {
            mc->buf = d->files[mc->unk8].data;
        }
        mc->size = d->files[mc->unk8].size;
        mc->step++;
    case 3:
        switch (Card_GetDirEntry(mc)) {
        case 0:
            if (D_00308BF0.size != mc->size) {
                mc->step++;
            } else {
                if (mc->used == 1) {
                    goto next;
                }
                mc->step += 3;
            }
            break;
        case 1:
            mc->step += 2;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 4:
        switch (delete_card_profile_path_and_poll_candidate(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 5:
        switch (create_card_profile_file_with_fixed_attributes_and_poll_candidate(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 6:
        switch (write_card_profile_file_from_context_buffer_and_poll_candidate(mc)) {
        case 0:
        next:
            if (++mc->unk8 < 5) {
                mc->step = 2;
                goto file;
            } else {
                mc->step = 0;
                mc->result = 0;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Runs the job's step while step is 0 and takes its answer as the result, then returns. */
void service_card_command_three_task_and_publish_terminal_status_candidate(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (queue_card_command_three_for_selected_handle_and_poll_candidate(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = -0x100;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* The same for the other two operations (queue_card_command_four_for_selected_handle_and_poll_candidate, Card_DeleteDir). */
void service_card_command_four_task_and_publish_terminal_status_candidate(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (queue_card_command_four_for_selected_handle_and_poll_candidate(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = -0x100;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

void service_profile_directory_removal_without_preflight_candidate(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (Card_DeleteDir(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = -0x100;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job step: lists the directory once the card is there; the result is the number of entries. */
void service_card_directory_listing_and_map_backend_error_codes_candidate(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (Card_GetInfo(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (func_001BE600(mc)) {
        case 0:
            mc->step = 0;
            mc->result = *&mc->count;
            break;
        case 1:
            mc->step = 0;
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            case 2:
                mc->result = MC_NO_SAVE;
                break;
            case 0x9002:
                mc->result = MC_BAD_SAVE;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Fills in the save's icon.sys (the layout's last file): title, icon file names, background and lights. */
void populate_card_icon_sys_titles_filenames_lighting_and_colors_candidate(McJob *mc) {
    McIconSys *icon;
    SaveDesc *d = mc_file_tbl[mc->layout];

    if (d->files[4].used != 0) {
#ifdef VERSION_F2
        icon = (McIconSys *)d->files[0].data;
#else
        icon = (McIconSys *)d->files[4].data;
#endif
        icon->nlOffset = strlen(d->title);
        sprintf(icon->title, D_002323A0, d->title, d->unk4);
        strcpy(icon->view, d->files[1].name);
        strcpy(icon->copy, d->files[2].name);
        strcpy(icon->del, d->files[3].name);
        switch (mc->layout) {
        case 0:
            memcpy(icon->lightDir, D_002175A0, sizeof(icon->lightDir));
            memcpy(icon->lightColor, D_002175D0, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, D_00217600, sizeof(icon->lightAmbient));
            break;
        case 1:
            icon->trans = 0x40;
            memcpy(icon->bgColor, D_00217610, sizeof(icon->bgColor));
            memcpy(icon->lightDir, D_00217650, sizeof(icon->lightDir));
            memcpy(icon->lightColor, D_00217680, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, D_002176B0, sizeof(icon->lightAmbient));
            break;
        }
    }
}

/* Starts job 9: list the directory dir of the card in port into buf. */
void McActListSet(s32 port, char *dir, s32 buf) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.job = 9;
    MemcardWork.result = -1;
    sprintf(MemcardWork.path, D_00232368, dir);
    MemcardWork.buf = buf;
}

// src: MH1-SYM 0x00280D20
void McActNewClr(void) {
    MemcardWork.newCards = 0;
}

char **get_memory_card_message_pointer_group_unchecked_candidate(s32 id) {
    return D_00217E40[id];
}

#ifdef VERSION_F2
extern u8 D_003065CD[];         /* (Options) the language */
extern u32 **D_0021EC80[];      /* per language */

u32 *get_hdd_status_message_pointer_group_unchecked_candidate(s32 id) {
    return D_0021EC80[D_003065CD[0]][id];
}
#else
u32 *get_hdd_status_message_pointer_group_unchecked_candidate(s32 id) {
    return D_00218050[id];
}
#endif

/* Draws the current message. "%s" becomes slot 1, "%a" the save's size in clusters, and "%r"
   ends the line with a "press a button" line after the message. */
/* Screen 3: loading: reads the save, asks, loads it and takes it in. */
s32 func_001C1400(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = 8;
        McActSave0Set(w->unk24, w->buf1, 1);
    case 1:
        switch (r = McActResult()) {
        case -0xFD:
            w->msg = 7;
            w->step = 4;
            w->error = 1;
            break;
        case -0x100:
            w->msg = 9;
            w->step = 4;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 7;
            w->step = 4;
            w->error = 1;
            break;
        case 0:
            w->msg = 0x22;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            w->step++;
            w->unk3 = 0;
            break;
        case -0xFB:
            w->msg = 9;
            w->step = 4;
            w->error = 1;
            break;
        case -1:
            break;
        default:
            w->step = 4;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 4:
            case 3:
                w->msg = 7;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (w->unk3) {
        case 0:
            McActCheckSet();
            w->unkE0 = 0;
            w->unk3++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 4;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & 0x20) {
                request_card_confirmation_sound_event_zero_bank_zero_candidate();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    McActLoadSet(w->unk24, w->buf2);
                    w->step++;
                    w->msg = 3;
                    break;
                }
                return 0;
            }
            if (w->unk10 != 0) {
                w->unk10--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->unk10 = 5;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            if (func_001C37F0(w) == 0) {
                w->msg = 0x20;
                McActNewClr();
                w->error = 0;
                w->step = 5;
            } else {
                w->msg = 4;
                w->error = 5;
                w->error = 1;
                w->unkE0 = 1;
                w->step = 4;
            }
            break;
        case -0x100:
            w->step = 4;
            w->error = 1;
            w->msg = 4;
            break;
        case -1:
            break;
        default:
            w->step = 4;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
                w->msg = 7;
                break;
            case 4:
                w->msg = 0x17;
                break;
            }
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 4:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 7: reads the save, loads it, and writes it back when its options ask for it. */
s32 func_001C1840(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = 8;
        D_002F88D2[0] = 0;
        McActSave0Set(w->unk24, w->buf1, 1);
        w->unk10 = 0x3C;
    case 1:
        switch (r = McActResult()) {
        case -0xFD:
        case -0xFE:
            w->msg = 7;
            w->step = 0x63;
            w->error = 1;
            break;
        case -0x100:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case -0xFB:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->unk24, w->buf2);
            w->step++;
            w->msg = 0x26;
            McActNewClr();
            break;
        case -1:
            break;
        default:
            w->error = (u8)r;
            w->step = 0x63;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
            case 4:
            case 3:
                w->msg = 7;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (func_001C37F0(w) == 0) {
                if (D_002F88D2[0] == 0) {
                    return 0;
                }
                w->msg = 0x23;
                D_00306658[0] = 0;
                capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                McActSaveSet(w->unk24, w->buf1);
                w->error = 0;
                w->step++;
            } else {
                D_00306646[0] = 0;
                w->msg = 0x34;
                w->error = 5;
                w->error = 1;
                w->step = 0x63;
            }
            break;
        case -0x100:
            w->msg = 0x34;
            w->error = 1;
            w->step = 0x63;
            break;
        case -1:
            break;
        default:
        fail:
            w->step = 0x63;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
                w->msg = 7;
                break;
            case 4:
                w->msg = 0x17;
                break;
            }
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x24;
            w->error = 0;
            return 0;
        case -0x100:
            w->msg = 0x16;
            w->step = 0x63;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 6;
            w->step = 0x63;
            w->error = 1;
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 6: loads the save from the select screen. */
s32 func_001C1BF0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = 8;
        D_002F88D2[0] = 0;
        McActSave0Set(w->unk24, w->buf1, 1);
        w->unk10 = 0x3C;
    case 1:
        switch (r = McActResult()) {
        case -0xFD:
        case -0xFE:
            w->msg = 7;
            return 0;
        case -0x100:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case -0xFB:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->unk24, w->buf2);
            w->step++;
            w->msg = 0x26;
            McActNewClr();
            break;
        case -1:
            break;
        default:
            w->error = (u8)r;
            switch (w->error) {
            case 1:
            case 2:
            case 4:
            case 3:
                return 0;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (func_001C37F0(w) == 0) {
                w->msg = 0x1A;
                return 0;
            }
            D_00306646[0] = 0;
            w->msg = 0x34;
            w->error = 5;
            w->error = 1;
            w->step = 0x63;
            break;
        case -0x100:
            w->msg = 0x34;
            w->error = 1;
            w->step = 0x63;
            break;
        case -1:
            break;
        default:
            w->step = 0x63;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
                w->msg = 7;
                break;
            case 4:
                w->msg = 0x17;
                break;
            }
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 2: saving: checks for a save to replace, asks, formats or deletes as needed, and writes. */
s32 func_001C1F00(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->step = 1;
        w->msg = 8;
        McActSave0Set(w->unk24, w->buf1, 0);
    case 1:
        switch (r = McActResult()) {
        case -0xFD:
            w->msg = 0xA;
            w->step = 2;
            w->unk3 = 1;
            w->unk3C = 0;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case -0x100:
            w->msg = 9;
            w->step = 6;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 0xE;
            w->step = 2;
            w->unk3 = 1;
            w->unk3C = 1;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case -0xFB:
        case 0:
            if (w->mode == 3) {
                w->step = 5;
                w->msg = 0x14;
                capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                McActSaveSet(w->unk24, w->buf1);
            } else {
                w->msg = 0x13;
                w->step = 2;
                w->unk3 = 1;
                w->unk3C = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->unk10 = 5;
                McActCheckSet();
                w->unkE0 = 0;
            }
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        break;
    case 2:
        switch (w->unk3) {
        case 0:
            McActCheckSet();
            w->unkE0 = 0;
            w->unk3++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (func_001C1EB0(w)) {
                request_card_confirmation_sound_event_zero_bank_zero_candidate();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->unk3C) {
                    case 0:
                        w->step = 5;
                        w->msg = 0x14;
                        func_001C3860(w);
                        capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                        McActSaveSet(w->unk24, w->buf1);
                        break;
                    case 1:
                        w->step = 4;
                        w->msg = 0xF;
                        McActFormatSet(w->unk24);
                        break;
                    case 2:
                        w->step = 5;
                        w->msg = 0x14;
                        capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                        McActSaveSet(w->unk24, w->buf1);
                        break;
                    }
                    w->unk10 = w->unk14 = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->unk10 != 0) {
                w->unk10--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->unk10 = 5;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case -0xFD:
            w->step = 5;
            w->msg = 0x14;
            capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
            McActSaveSet(w->unk24, w->buf1);
            break;
        case -0x100:
            w->msg = 0x16;
            w->step = 6;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 0xE;
            w->step = 2;
            w->unk3 = 1;
            w->unk3C = 1;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case 0:
            if (w->mode == 3) {
                w->step = 5;
                w->msg = 0x14;
                capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                McActSaveSet(w->unk24, w->buf1);
            } else {
                w->msg = 0x13;
                w->step = 2;
                w->unk3 = 1;
                w->unk3C = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->unk10 = 5;
                McActCheckSet();
                w->unkE0 = 0;
            }
            break;
        case -1:
            break;
        default:
        fail:
            w->step = 0x63;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
                w->msg = 7;
                break;
            case 4:
                w->msg = 0x17;
                break;
            }
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = 0x14;
            func_001C3860(w);
            capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
            McActSaveSet(w->unk24, w->buf1);
            break;
        case -0x100:
            w->msg = 0x10;
            w->step = 6;
            w->error = 1;
            break;
        case -1:
            break;
        default:
            w->step = 0x63;
            w->error = (u8)r;
            break;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 5:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step++;
            w->error = 0;
            McActNewClr();
            D_0030665C[0] = 0;
            break;
        case -0x100:
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 0xE;
            w->step = 2;
            w->unk3C = 1;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 6:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 5: saving with the player's confirmation: checks the card, asks (unk3C: which question), then formats
   and writes. A failure toggles the automatic save back. */
s32 func_001C25F0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->unk3C = 0;
        w->msg = 8;
        McActSave0Set(w->unk24, w->buf1, 1);
        w->step = 2;
        break;
    case 1:
        switch (w->unk3) {
        case 0:
            McActCheckSet();
            w->unkE0 = 0;
            w->unk3++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->unkE0 = 1;
                D_00306646[0] ^= 1;
                w->msg = 5;
                w->step = 5;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & 0x20) {
                request_card_confirmation_sound_event_zero_bank_zero_candidate();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->unk3C) {
                    case 0:
                        w->step = 4;
                        w->msg = 0x14;
                        func_001C3860(w);
                        capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                        McActSaveSet(w->unk24, w->buf1);
                        break;
                    case 1:
                        w->step = 3;
                        w->msg = 0xF;
                        McActFormatSet(w->unk24);
                        break;
                    case 2:
                        w->step = 4;
                        w->msg = 0x14;
                        capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                        McActSaveSet(w->unk24, w->buf1);
                        break;
                    }
                    w->unk10 = w->unk14 = ps2_v_counter;
                    break;
                }
                D_00306646[0] ^= 1;
                return 0;
            }
            if (w->unk10 != 0) {
                w->unk10--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->unk10 = 5;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case -0xFD:
            w->msg = 0xA;
            w->step = 1;
            w->unk3 = 1;
            w->unk3C = 0;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case -0x100:
            D_00306646[0] ^= 1;
            w->msg = 0x16;
            w->step = 5;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 0xE;
            w->step = 1;
            w->unk3 = 1;
            w->unk3C = 1;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case -0xFB:
        case 0:
            w->msg = 0x13;
            w->step = 1;
            w->unk3 = 1;
            w->unk3C = 2;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            McActCheckSet();
            w->unkE0 = 0;
            break;
        case -1:
            break;
        default:
        fail:
            D_00306646[0] ^= 1;
            w->step = 0x63;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
                w->msg = 7;
                break;
            case 4:
                w->msg = 0x17;
                break;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->step = 4;
            w->msg = 0x14;
            func_001C3860(w);
            capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
            McActSaveSet(w->unk24, w->buf1);
            break;
        case -0x100:
            D_00306646[0] ^= 1;
            w->msg = 0x10;
            w->step = 5;
            w->error = 1;
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step++;
            w->error = 0;
            McActNewClr();
            D_0030665C[0] = 0;
            break;
        case -0x100:
            D_00306646[0] ^= 1;
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case -0xFE:
            w->msg = 0xE;
            w->step = 1;
            w->unk3 = 0;
            w->unk3C = 1;
            w->yesNo = 1;
            w->cursor = 1;
            w->unk10 = 5;
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 4: the automatic save: reads the save first, then writes it back; failures turn it off. */
s32 func_001C2BC0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (D_00306646[0] == 0) {
            return 0;
        }
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->unk3C = 0;
        w->msg = 8;
        McActSave0Set(w->unk24, w->buf1, 1);
        w->step++;
        break;
    case 1:
        switch (r = McActResult()) {
        case -0xFB:
        case 0:
            if (McActNewChk(0)) {
                w->msg = 0x2F;
                w->error = 0;
                w->unkE0 = 1;
                D_00306646[0] = 0;
                w->step = 0x63;
                w->unk10 = 0x3C;
            } else {
                w->msg = 0x23;
                w->error = 0;
                capture_timestamp_settings_sections_and_encode_save_container_candidate(w);
                McActSaveSet(w->unk24, w->buf1);
                w->step++;
            }
            break;
        case -0xFD:
            w->msg = 0x2F;
            w->error = 0;
            goto fail;
        case -0x100:
            w->msg = 0x30;
            w->error = 0;
            goto fail;
        case -0xFE:
            w->msg = 0x2F;
            w->error = 0;
        default:
        fail:
            D_00306646[0] = 0;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = (u8)r;
            switch (w->error) {
            case 1:
                w->msg = 0x2C;
                break;
            case 2:
                w->msg = 0x2F;
                break;
            case 3:
                w->msg = 0x2F;
                break;
            case 4:
                w->msg = 0x2F;
                break;
            }
            break;
        case -1:
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x24;
            w->error = 0;
            w->step = 0x62;
            w->unk10 = 0x3C;
            D_0030665C[0] = 0;
            break;
        case -0x100:
            D_00306646[0] = 0;
            w->msg = 0x25;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = 1;
            break;
        case -0xFE:
            D_00306646[0] = 0;
            w->msg = 0x2E;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = 1;
            break;
        case -1:
            break;
        default:
            goto fail;
        }
        w->unk14 = ps2_v_counter;
        break;
    case 0x62:
        if (--w->unk10 == 0) {
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            return 0;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 8: asks whether to try again (message by the first option), then job kind 1 on yes. */
s32 func_001C2EE0(HddWork *w) {
    switch (w->step) {
    case 0:
        if (D_00306590.unk0 == 0) {
            w->msg = 0x37;
        } else {
            w->msg = 0x35;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->unk10 = 5;
        w->step++;
    case 1:
        if (w->pressed & 0x20) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C0940(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->unk10 != 0) {
            w->unk10--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->unk10 = 5;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

/* Screen 9: the same with message 0x38 and job kind 2. */
s32 func_001C3020(HddWork *w) {
    switch (w->step) {
    case 0:
        w->msg = 0x38;
        w->yesNo = 1;
        w->cursor = 1;
        w->unk10 = 5;
        w->step++;
    case 1:
        if (w->pressed & 0x20) {
            request_card_confirmation_sound_event_zero_bank_zero_candidate();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C0940(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->unk10 != 0) {
            w->unk10--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->unk10 = 5;
        }
        break;
    }
    func_001C3150(w);
    func_001C33F0(w);
    return 1;
}

#ifdef NON_MATCHING   /* the original keeps &num[2] in a register across the loop */
void func_001C3150(HddWork *w) {
    char num[0x10];
    char out[0x50];
    char src[0x50];
    char **line;
    char *p;
    char *q;
    s32 x, y;
    s32 more;
    Options *opt = &D_00306590;

    if (w->msg == 0) {
        return;
    }
    line = get_memory_card_message_pointer_group_unchecked_candidate(w->msg);
    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    set_active_font_packed_rgba_candidate(0x80808080);
    y = w->y;
    more = 0;
    x = w->x;
    for (; *line != NULL; line++) {
        p = src;
        out[0] = 0;
        strcpy(p, *line);
        for (;;) {
            if ((q = strstr(p, "%s")) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, "<C2>");
                p = q + 2;
                if (opt->unk3 == 0) {
                    strcpy(num, "\x82\x50");
                    num[2] = 0;
                } else {
                    num[0] = '1';
                    num[1] = 0;
                }
                strcat(out, num);
                strcat(out, "<C7>");
            } else if ((q = strstr(p, "%a")) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, "<C2>");
                p = q + 2;
                if (opt->unk3 == 0) {
                    copy_three_low_decimal_digits_as_two_byte_glyphs_without_terminator_candidate(num, w->unk28);
                    num[6] = 0;
                } else {
                    sprintf(num, "%d", w->unk28);
                }
                strcat(out, num);
                strcat(out, "<C7>");
            } else if ((q = strstr(p, "%r")) != NULL) {
                *q = 0;
                more = 1;
            } else {
                break;
            }
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_direct_uppercase_tagged_text_at_depth_minus_two_candidate(x, y, out, 0);
        } else {
            draw_uppercase_color_tagged_text_with_optional_character_limit_candidate(x, y, out, 0);
        }
        y += 0x16;
    }
    if (more) {
        line = get_memory_card_message_pointer_group_unchecked_candidate(0x1F);
        if (w->mode == 4) {
            draw_direct_uppercase_tagged_text_at_depth_minus_two_candidate(x, y, line[0], 0);
        } else {
            draw_uppercase_color_tagged_text_with_optional_character_limit_candidate(x, y, line[0], 0);
        }
    }
}
#endif

/* 1 when the decide button (0x20) is pressed: the menu buttons in mode 3, otherwise the work's own. */
s32 func_001C1EB0(HddWork *w) {
    switch (w->mode) {
    case 3:
        if (D_48C020[0] & 0x20) {
            return 1;
        }
        break;
    default:
        if (w->pressed & 0x20) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Draws the yes/no choice, the chosen one in red. */
void func_001C33F0(HddWork *w) {
    char **m;

    if (w->yesNo == 0) {
        return;
    }
    m = get_memory_card_message_pointer_group_unchecked_candidate(1);
    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    func_001B43C0("\x81\x40");
    if (w->cursor == 0) {
        set_active_font_packed_rgba_candidate(0x80000080);
    } else {
        set_active_font_packed_rgba_candidate(0x80808080);
    }
    func_001B43C0(m[4]);
    set_active_font_packed_rgba_candidate(0x80808080);
    func_001B43C0(m[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba_candidate(0x80000080);
    } else {
        set_active_font_packed_rgba_candidate(0x80808080);
    }
    func_001B43C0(m[5]);
}

/* Draws the lines of entry id of the message pack D_0030660C; returns its table of lines. */
s32 *create_all_indexed_resource_message_lines_at_fixed_spacing_candidate(s32 id) {
    u8 *pack = D_0030660C[0];
    /* match: integer arithmetic; (PackEntry *)(pack + 4) + id folds the 4 into the loads */
    PackEntry *e = (PackEntry *)((s32)(pack + 4) + id * 8);
    s32 *lines = (s32 *)(pack + e->offset);
    s32 i = 0;
    s32 n = e->count;

    for (; i < n; i++) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x50, 0x17C + i * 28, 1, 0x18, pack + lines[i]);
    }
    return lines;
}

/* An entry of the two-entry table D_00239FF0. */
s32 get_item_use_rejection_text_unchecked_candidate(s32 i) {
    return D_00239FF0[i];
}

/* Text with <tags> ("<Cn>" sets colour n). If s starts with a tag, copies its name to tag and returns what follows it. */
char *copy_angle_tag_contents_and_return_after_closing_bracket_candidate(char *s, char *tag) {
    u8 c;

    if (*s != '<') {
        return NULL;
    }
    s++;
    for (;;) {
        c = *s++;
        if (c == 0) {
            return NULL;
        }
        if (c == '>') {
            break;
        }
        *tag++ = c;
    }
    *tag = 0;
    return s;
}

/* Copies text up to the next tag (whole characters) and returns where it stopped. */
char *copy_font_character_run_until_single_byte_angle_opener_candidate(char *s, char *out) {
    s32 n, i;
    u8 c;

    while (*s != 0) {
        c = *s;
        n = classify_next_font_character_byte_span_and_full_width_flag_candidate(s) & 3;
        if (n == 1 && c == '<') {
            break;
        }
        for (i = 0; i < n; i++) {
            *out++ = *s++;
        }
    }
    *out = 0;
    return s;
}

void apply_uppercase_C_digit_tag_palette_with_fixed_alpha_candidate(u8 *tag) {
    s32 i;

    switch (*tag++) {
    case 'C':
        if (*tag != 0) {
            i = (u8)(*tag - '0');
            if (i < 8) {
                set_active_font_packed_rgba_candidate(D_00218480[i] | 0x80000000);
            }
        }
        break;
    }
}

/* Writes n (0-999) as three full-width digits. */
void copy_three_low_decimal_digits_as_two_byte_glyphs_without_terminator_candidate(char *buf, s32 n) {
    s32 i;
    s32 div;

    i = 0;
    div = 1000;
    do {
        n %= div;
        div /= 10;
        strncpy(buf, &D_00217E20[(n / div) * 2], 2);
        i++;
        buf += 2;
    } while (i < 3);
}

/* Draws a line of tagged text at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0. */
s32 draw_uppercase_color_tagged_text_with_optional_character_limit_candidate(s32 x, s32 y, char *s, s32 max) {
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
                func_001B43C0(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_next_font_character_byte_span_and_full_width_flag_candidate(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    func_001B43C0(one);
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

/* The same in front of everything (z -2), for mode 4. */
s32 draw_direct_uppercase_tagged_text_at_depth_minus_two_candidate(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_draw_order_word78_candidate(-2);
    set_active_font_cursor_xy_candidate(x, y);
    while (*s != 0) {
        if ((p = copy_angle_tag_contents_and_return_after_closing_bracket_candidate(s, text)) == NULL) {
            s = copy_font_character_run_until_single_byte_angle_opener_candidate(s, text);
            if (max == 0) {
                draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_next_font_character_byte_span_and_full_width_flag_candidate(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(one);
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

/* 0 when the last memory card command has finished, -1 while it runs. */
s32 mc_sync(McJob *mc) {
    return -(sceMc2CheckAsync(&mc->mcCmd, &mc->mcResult) == 0);
}

/* Is there a card in the port? Returns -1 while checking, else the card state. */
s32 Card_GetInfo(McJob *mc) {
    s32 st;

    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub++;
        mc->retries = 3;
    case 1:
        if (sceMc2GetInfoAsync(D_0023BBD8[mc->port], &D_00308C28) < 0) {
            if (--mc->retries > 0) {
                break;
            }
        none:
            mc->sub = 0;
            mc->card[mc->port] = 0;
            mc->free[mc->port] = 0;
            return 0;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        switch ((u16)mc->mcResult) {
        case 0:
            st = 1;
        found:
            if (D_00308C28.type != 2) {
                goto none;
            }
            if (D_00308C28.formatted == 0) {
                goto retry;
            }
            mc->card[mc->port] = st;
            mc->free[mc->port] = D_00308C28.freeClusters;
            goto done;
        case 0x9003:
            mc->newCards |= 1 << mc->port;
            st = 2;
            goto found;
        case 0x2F:
        retry:
            if (--mc->retries > 0) {
            again:
                mc->sub = 1;
                return -1;
            }
            mc->card[mc->port] = 3;
            mc->free[mc->port] = 8000;
            goto done;
        default:
            if (--mc->retries > 0) {
                goto again;
            }
            goto none;
        }
    done:
        mc->sub = 0;
        return mc->card[mc->port];
    }
    return -1;
}

/* Looks for the save's file: 0 found, 1 not there, 3 no save directory, 2 error. */
s32 Card_GetDirEntry(McJob *mc) {
    s32 r;

    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2SearchFileAsync(D_0023BBD8[mc->port], mc->path, &D_00308BF0) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        switch ((u16)mc->mcResult) {
        case 0:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        case 0x9002:
            r = 3;
            break;
        default:
            r = 2;
            break;
        }
        return r;
    }
    return -1;
}

/* Reads the save's file into mc->buf: 0 done, 1 error. */
s32 mc_read_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2ReadFileAsync(D_0023BBD8[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

// src: MH1-SYM 0x0027FEA0
void McActStopSet(s32 result) {
    MemcardWork.job = 0;
    MemcardWork.unkA8 = 0;
}

// src: MH1 0x0027FED0
void mc_act_return(McJob *mc) {
    if (mc->result != -1) {
        McActStopSet(mc->result);
    }
}

/* Job 3: load the save (with flags 0 only check it's there). */
void mc_act_save0(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        switch (Card_GetInfo(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (Card_GetDirEntry(mc)) {
        case 0:
            if (D_00308BF0.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            } else if (mc->flags == 0) {
                mc->step = 0;
                mc->result = 0;
            } else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            if (mc->free[mc->port] >= d->blocks) {
                mc->result = MC_NO_SAVE;
            } else {
                mc->result = MC_NO_ROOM;
            }
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            if (mc->mcResult == mc->size) {
                mc->result = 0;
            } else {
                mc->result = MC_BROKEN;
            }
            break;
        case 1:
            mc->step = 0;
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Checks buf2 (decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate; -1 when it fails), then sets up its part at 8 and its part at 0x108. */
s32 func_001C37F0(HddWork *w) {
    u8 *buf = (u8 *)w->buf2;
    u8 *a = buf + 8;
    u8 *b = buf + 0x108;

    if (decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate((u16 *)buf) < 0) {
        return -1;
    }
    restore_snapshot_settings_notify_and_three_profile_flags_candidate(a);
    restore_first_4234_byte_live_snapshot_section_candidate(b);
    func_001C3720(b);
    func_001C3790(b);
    return 0;
}

/* Restores the 0x4234 bytes at D_00301D60 from the save. */
void restore_first_4234_byte_live_snapshot_section_candidate(u8 *b) {
    memcpy(D_00301D60, b, 0x4234);
}

void restore_snapshot_settings_notify_and_three_profile_flags_candidate(u8 *a) {
    memcpy(D_00306390, a + 8, 0x10);
    func_001B9410();
    D_00306646[0] = ((s8 *)a)[0x18];
    D_00306658[0] = ((s8 *)a)[0x19];
}

/* Reads the two HDD caches (D_002FAD60, D_002F88B0) back from a save buffer. */
void func_001C3720(u8 *b) {
    memcpy(D_002FAD60, b + 0x10000, 0x7000);
    memcpy(D_002F88B0, b + 0x17000, 0x30);
    D_002F88D2[0] = D_00306658[0];
}

/* The HDD save buffer's caches: written from the working copies. */
void func_001C3550(u8 *head, u8 *b) {
    head[0x19] = D_00306658[0];
    memset(b + 0x10000, 0, 0x1FBC0);
    memcpy(b + 0x10000, D_002FAD60, 0x7000);
    memcpy(b + 0x17000, D_002F88B0, 0x30);
}

void capture_8000_and_40_byte_tail_snapshot_sections_candidate(u8 *b) {
    memcpy(b + 0x2FBC0, D_00324580, 0x8000);
    memcpy(b + 0x37BC0, D_00334580, 0x40);
}

void func_001C3790(u8 *b) {
    memcpy(D_00324580, b + 0x2FBC0, 0x8000);
    memcpy(D_00334580, b + 0x37BC0, 0x40);
}

/* Scrambles the save: header (magic 0x6756, key, sum of the plain halfwords), then each halfword xored with a key
   that steps through key * 0xB0 mod 0xFF53. */
void encode_fixed_length_save_payload_with_rng_seed_and_halfword_checksum_candidate(u16 *s) {
    s32 i;
    u16 key = func_001ADEF0(1);
    u16 *sum = s + 2;

    s[0] = 0x6756;
    s[1] = key;
    s[2] = 0;
    s[3] = 0;
    s += 4;
    for (i = 0; i < 0x1FE5C; i++) {
        *sum += *s;
        *s ^= key;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
}

/* Unscrambles the save: 0 good, -1 not a save, -2 the sum is wrong. */
s32 decode_fixed_length_xor_profile_container_and_check_halfword_sum_candidate(u16 *s) {
    u16 key;
    s32 i;
    u16 sum;
    u16 total;

    if (s[0] != 0x6756) {
        return -1;
    }
    key = s[1];
    total = 0;
    sum = s[2];
    s += 4;
    for (i = 0; i < 0x1FE5C; i++) {
        *s ^= key;
        total += *s;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (sum != total) {
        return -2;
    }
    return 0;
}

/* Reads the save pack (D_00234B68) into buf, waiting for it, and takes the save's files from it. */
void load_network_card_icon_asset_and_prepare_manifest_candidate(void *buf) {
    char *name = D_00234B68;
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate((s32 *)buf);
}
