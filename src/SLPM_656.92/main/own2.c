/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 *D_00313890[];
extern s32 *D_00313894[];
extern s32 *D_00313898[];
extern s32 D_00324580[];
extern s32 D_0032C580[];
extern s32 D_00334580[];
s32 release_six_motion_store_pairs_and_reset_id_map_candidate();
s32 release_scene_motion_resources_when_special_mode_active_candidate();
s32 func_001B1A60();
s32 release_ten_additional_motion_resource_stores_candidate();
s32 func_001C6C80(s32);
s32 func_001C6CB0(s32);
s32 func_001C7230(s32, s32, s32);

extern s32 D_00292DA8[];        /* bytes in the send buffer */
extern u8 D_00293000[];         /* the sound driver's send buffer (ended by 0xFF) */
extern u8 D_003065CD[];         /* (Options) the language */
extern char **D_0021EC60[];     /* per language */

void func_001B1DF0(void) {
    func_001B1A60();
    release_ten_additional_motion_resource_stores_candidate();
    release_six_motion_store_pairs_and_reset_id_map_candidate();
    release_scene_motion_resources_when_special_mode_active_candidate();
}

void func_001C69D0(void) {
    D_00313890[0] = D_00324580;
    D_00313894[0] = D_0032C580;
    D_00313898[0] = D_00334580;
}

s32 func_001C6DC0(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x2030, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    func_001C6C80(base + 0x10);
    func_001C6CB0(base + 0x30);
    return 0;
}

/* Appends the top n (at most 4) bytes of v to the sound driver's send buffer; -1 when it won't fit. */
s32 func_001A7DD0(u32 v, s32 n) {
    s32 sh;

    if (n > 4) {
        return -1;
    }
    if (D_00292DA8[0] + n >= 0x200) {
        return -1;
    }
    for (sh = 24; n > 0; sh -= 8, n--) {
        D_00293000[D_00292DA8[0]] = v >> sh;
        D_00292DA8[0]++;
    }
    D_00293000[D_00292DA8[0]] = 0xFF;
    return 0;
}

/* Sets bit n of a bit array. */
static void func_001AFED0(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

char *func_001C1980(s32 n) {
    return D_0021EC60[D_003065CD[0]][n];
}

extern char *D_0021F0A0[];
void set_active_font_line_and_glyph_advance_size_candidate(s32 a);
void set_active_font_packed_rgba_candidate(u32 color);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void func_001B5030(s32 a);
void func_001B43C0(char *s);

/* Draws the list D_0021F0A0 (ends at a NULL) as 20-pixel lines from y = 180 at x = 30. */
void func_001C1F70(void) {
    char **p;
    s32 y;

    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    set_active_font_packed_rgba_candidate(0x80808080);
    func_001B5030(1);
    p = D_0021F0A0;
    y = 0xB4;
    while (*p != NULL) {
        set_active_font_cursor_xy_candidate(0x1E, y);
        func_001B43C0(*p);
        p++;
        y += 0x14;
    }
    func_001B5030(0);
}

/* File 2's small leaf functions (placeholders: what they are for is not shown yet). */
extern s32 flSystemRenderOperation;
void flPS2SendRenderState_ALPHA(s32 op, s32 value);
void func_001AFF60(s32 p);
extern char D_003164D0[];
extern s32 D_0024AE18;
extern s32 D_00249564;
extern u8 D_00325921[];
void mcsls_set_status(s32 status);
extern u8 D_0024AEF4;
extern u8 D_0024AEF0;
extern u8 D_0024AEEC;
extern u8 D_0024AEE8;
void func_001A9030(s32 a);

void func_001A09A0(void) {
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
}

void func_001C6EF0(s32 base) {
    func_001AFF60(*(s32 *)(base + 0xEC) + 0x108);
}

void func_001C6940(void) {
    memset(D_003164D0, 0, 0x140);
}

void func_001CCAF0(void) {
    D_0024AE18 = D_00249564;
    D_00325921[0] = 0;
    mcsls_set_status(5);
}

void func_001DD9A0(void) {
    D_0024AEF4 = 0;
    D_0024AEF0 = 0;
    D_0024AEEC = 0;
    D_0024AEE8 = 0;
    func_001A9030(1);
}

static s32 func_001AFEA0(u32 *bits, s32 n) {
    return (bits[n >> 5] & (1 << (n & 0x1F))) != 0;
}

/* Sets the bits whose numbers are the n bytes at src, in a bit set of 32-bit words. */
static void func_001AFE50(u8 *src, u32 *bits, s32 n) {
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        c = *src++;
        bits[c >> 5] |= 1 << (c & 0x1F);
    }
}

s32 func_001C7480(char *base) {
    return strlen(base + 0x8390) != 0;
}

typedef struct OptionsTail {
    char pad0[0xE0];
    u8 unkE0[4];
    u16 unkE4[4];
} OptionsTail;

extern OptionsTail D_00306590;
typedef struct Slot8C {
    s16 unk0;
    char pad2[9];
    u8 unkB;
    char padC[0x80];
} Slot8C;

extern Slot8C D_002F7450[32];
extern char D_0030A530[];
extern char D_002479B8[];
extern u16 D_003065AA[];
extern u8 D_003181D6[];
extern char app_send_que[];
extern char tcp_send_buff[];
extern u8 D_0030665A[];
s32 func_001A8990(s32 a);
s32 CCnNetMsg_CnGetReadSize(void *q);
void release_first_matching_asset_for_each_key_in_range_candidate(s32 id, s32 n);
void flCompact(void);
void read_named_snd_file_wait_for_cri_completion_and_install_sound_bank_candidate(char *name, s32 n);

void func_001BBF70(void) {
    OptionsTail *o = &D_00306590;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->unkE0[i] = 0;
        o->unkE4[i] = 0;
    }
}

void func_001B4500(s32 limit) {
    Slot8C *e = D_002F7450;
    s32 i;

    for (i = 0; i < 32; i++, e++) {
        if (e->unk0 != 0 && limit < e->unkB) {
            e->unk0 = 0;
        }
    }
}

void func_001C6CD0(char *base) {
    memcpy(D_0030A530, base + 0x10, 0x7800);
    memcpy(D_003164D0, base + 0x8390, 0x140);
}

void func_001DADF0(void) {
    char name[0x80];

    sprintf(name, D_002479B8, D_003065AA[0]);
    read_named_snd_file_wait_for_cri_completion_and_install_sound_bank_candidate(name, 0xD);
}

void func_001A9030(s32 a) {
    if (a == 0) {
        func_001A8990(4);
        D_0030665A[0] = 4;
    } else {
        func_001A8990(6);
        D_0030665A[0] = 6;
    }
}

void release_list_channels_and_flush(void) {
    release_first_matching_asset_for_each_key_in_range_candidate(1, 4);
    release_first_matching_asset_for_each_key_in_range_candidate(10, 1);
    flCompact();
}

void register_lobby_texture_slots(void) {
    release_first_matching_asset_for_each_key_in_range_candidate(0x4000, 0x18);
    release_first_matching_asset_for_each_key_in_range_candidate(0x4019, 4);
    release_first_matching_asset_for_each_key_in_range_candidate(0x4018, 1);
    release_first_matching_asset_for_each_key_in_range_candidate(0x4100, 1);
    flCompact();
}

s32 func_001CE640(void) {
    s32 n;

    if (D_003181D6[0] == 7) {
        return 0;
    }
    n = 0;
    n += CCnNetMsg_CnGetReadSize(app_send_que);
    n += CCnNetMsg_CnGetReadSize(tcp_send_buff);
    return n;
}

extern s8 D_73DED1[];   /* (GAME.BIN) */
extern s8 D_73E000[];   /* (GAME.BIN) */

s32 func_001B87B0(u8 *obj) {
    u16 k = *(u16 *)(obj + 0xBC8);
    s32 i;

    if (k) {
        i = (k - 1) * 2;
        return D_73DED1[i];
    }
    return D_73E000[obj[0xBB0] * 5 + obj[0xBD0]];
}

extern char D_0030A530[];
extern char D_00301D60[][20];
extern u8 D_002493F8[5];
extern s32 *D_0021E9F0[];
extern s32 D_0021EA20[];
typedef struct F2Menu {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    s32 *unkC;
    char pad10[0x210];
} F2Menu;
extern F2Menu D_003160B0;
void func_001C27A0(F2Menu *m);
extern char D_0023DDB0[];
extern u8 D_48C001[];
s32 request_formatted_voice_archive_member_and_poll_until_state_three_candidate(s32 id, s32 n);
s32 query_stream_channel_status_level_or_control_field_candidate(s32 a, s32 b);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void func_001B9C10(s32 id, s32 n);

void func_001C6960(char *base) {
    memset(base + 0x10, 0, 0x7800);
    memcpy(base + 0x10, D_0030A530, 0x7800);
    memset(base + 0x8390, 0, 0x140);
    memcpy(base + 0x8390, D_003164D0, 0x140);
}

void func_001C6A10(char *base) {
    if (D_00313890[0] == NULL || D_00313898[0] == NULL) {
        D_00313890[0] = D_00324580;
        D_00313894[0] = D_0032C580;
        D_00313898[0] = D_00334580;
    }
    memcpy(base + 0x10, D_00313890[0], 0x8000);
    memcpy(base + 0x10010, D_00313898[0], 0x40);
}

void func_001C28B0(s32 n) {
    memset(&D_003160B0, 0, 0x220);
    D_003160B0.unk8 = D_0021EA20;
    D_003160B0.unkC = D_0021E9F0[n];
    func_001C27A0(&D_003160B0);
}

extern u8 D_0021BFE0[];
extern u8 D_0021C000[];
extern u8 D_0021C020[];
extern u8 D_0021C060[];
extern u8 D_0021C0A0[];
extern u32 D_0021C100[];
extern u8 D_002493E0[4];
extern u8 D_002493E8[8];

/* Fills the flag sets of the save block at obj from the table at D_00301D60: the bit lists, the masked words at
   obj + 4 and obj + 0xC, and the bits at obj + 0x40F4 for the entries of D_0021BFE0 that are set in the table's
   bit set at +0x1420. */
void func_001B0150(u8 *obj) {
    u8 *g = (u8 *)D_00301D60;
    s32 i;
    u32 j;
    u8 v;

    func_001AFE50(D_0021BFE0, (u32 *)(obj + 0x4094), 0x1F);
    func_001AFE50(D_0021C020, (u32 *)(obj + 0x4094), 0x3E);
    func_001AFE50(D_0021C060, (u32 *)(obj + 0x4094), 0x3B);
    func_001AFE50(D_0021C0A0, (u32 *)(obj + 0x4094), 0x10);
    func_001AFE50(D_002493E0, (u32 *)(obj + 0x4094), 4);
    for (i = 0; i < 8; i++) {
        v = g[8 + i];
        obj[4 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(obj + 0xC + i * 4) |= *(u32 *)(g + 0x10 + i * 4) & D_0021C100[i];
    }
    /* match: the cast makes the loop test stay at the bottom, entered by a jump (as the original's). */
    for (j = 0; (u8)(j < 0x1F); j++) {
        if (func_001AFEA0((u32 *)(g + 0x1420), D_0021C000[j])) {
            func_001AFED0((u32 *)(obj + 0x40F4), D_0021BFE0[j]);
        }
    }
}

void func_001B0290(void) {
    char (*q)[20] = D_00301D60;
    s32 i;
    s32 j;
    u32 *e;

    for (i = 0; i < 5; i++) {
        e = (u32 *)(q[i] + 0x13A8);
        for (j = 0; j < D_002493F8[i]; j++) {
            func_001AFED0(e, j);
        }
    }
}

void func_001B9C10(s32 id, s32 n) {
    char buf[0x100];

    if (id < 5) {
        sprintf(buf, D_0023DDB0, 2, n);
        if (request_formatted_voice_archive_member_and_poll_until_state_three_candidate(id, n) != 0) {
            D_48C001[id] = n + 1;
        } else {
            D_48C001[id] = 0;
        }
    }
}

#ifdef NON_MATCHING /* 12 differ: the original tests the first byte's value 0 and 5 apart and branches around the second call differently */
void func_001B9A70(s32 a, s32 b) {
    s32 r;

    if (a == 0) {
        s32 v = *(u8 *)0x491341;

        if (v == 0 || v != 5) {
            func_001B9C10(0, 5);
        }
    }
    r = query_stream_channel_status_level_or_control_field_candidate(1, 0);
    switch (r) {
    case 1:
    case 2:
        break;
    default:
        f2_func_001AD420(1, b, 5);
        break;
    }
}
#endif

extern u8 *D_0031383C[];
s32 func_001C6860();
void func_001C6AB0();
s32 func_001C7050();
void func_001B0150();

/* Fills the save image of the object at base+0xE8 (three parts: 0x2030 bytes, 0x84D0 and 0x10050) and signs each. */
void func_001C6BE0(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    func_001C6860(p + 0x10);
    func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
    func_001C7050(p, 0x2030, *(s32 *)(obj + 0x20));
    func_001C6960(a);
    func_001C7050(a, 0x84D0, *(s32 *)(obj + 0x20));
    func_001C6A10(b);
    func_001C7050(b, 0x10050, *(s32 *)(obj + 0x20));
}

void func_001C6D20(char *base) {
    u8 *p = D_0031383C[0];

    memset(p, 0, 0x10040);
    D_00313890[0] = (s32 *)p;
    D_00313898[0] = (s32 *)((s32)D_00313890[0] + 0x8000);
    D_00313894[0] = (s32 *)((s32)D_00313898[0] + 0x100);
    memcpy(D_00313890[0], base + 0x10, 0x8000);
    memcpy(D_00313898[0], base + 0x10010, 0x40);
}

s32 func_001C6F00(char *obj) {
    char *p;

    if (func_001C7230(*(s32 *)(obj + 0xEC), 0x3FCC8, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    p = *(char **)(obj + 0xE8);
    memcpy(p, *(char **)(obj + 0xEC), 0x3FCC8);
    func_001B0150(p + 0x108);
    func_001C7050(p, 0x3FCC8, *(s32 *)(obj + 0x20));
    return 0;
}

/* Writes one part of the save image (the one the object's mode at +0xF8 names) and signs it. */
void func_001C6B00(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    switch (*(s32 *)(obj + 0xF8)) {
    case 0:
        func_001C6860(p + 0x10);
        func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
        func_001C7050(p, 0x2030, *(s32 *)(obj + 0x20));
        break;
    case 1:
        func_001C6960(a);
        func_001C7050(a, 0x84D0, *(s32 *)(obj + 0x20));
        break;
    case 2:
        func_001C6A10(b);
        func_001C7050(b, 0x10050, *(s32 *)(obj + 0x20));
        break;
    }
}

extern s32 D_003130BC[];
extern s32 D_00312758[];
extern u8 D_00311D51[];
extern u8 D_00311D55[];
extern u8 D_00311D54[];
extern u8 D_0021BF00[];
void func_001AFF00(void);

void func_001AE830(void) {
    s32 i;

    memset(D_00301D60, 0, 0x1474);
    D_003130BC[0] = 0x1F;
    D_00312758[0] = 0x1E;
    D_00311D51[0] = 1;
    D_00311D55[0] |= 3;
    func_001AFF00();
    for (i = 0; D_0021BF00[i] != 0xFF; i++) {
    }
    D_00311D54[0] = i;
}

s32 func_001A8AD0();
s32 func_34E4B0();
char *func_001C1EC0(s32 n);
char *func_001C17D0(s32 n);
s32 func_6BB4C0();
s32 func_6BABD0();
char *strcpy();
char *get_alternate_character_name_with_ninety_entry_check_candidate(s32 n);
extern u16 D_003065AA[];
extern u8 D_47BD30[];

void func_001C6870(void) {
    char *p = D_003164D0;
    u8 *o;
    s32 r;

    if (func_001A8AD0(2, 0) != 0) {
        strcpy(p, func_001C1EC0(func_34E4B0(D_003065AA[0])));
        func_6BB4C0(p + 0x80);
        o = D_47BD30;
        if (*(u16 *)0x47C8F8 == 0) {
            strcpy(p + 0x100, func_001C17D0(o[0xBB0]));
        } else {
            r = func_6BABD0(*(u16 *)(o + 0xBC8) - 1);
            if (r >= 0) {
                strcpy(p + 0x100, get_alternate_character_name_with_ninety_entry_check_candidate(r));
            } else {
                p[0x100] = 0;
            }
        }
    }
}

extern u8 *D_0023BAB8;
s32 func_001A19F0();
s32 func_00151CB0();

s32 func_001B0720(void) {
    u8 i;
    u8 *t = D_0023BAB8;
    u8 *q;

    for (i = 0; i <= 0; i++) {
        if (t[(u8)i * 120] == 2) {
            return -1;
        }
    }
    func_001A19F0(1);
    q = D_0023BAB8;
    if (*(u16 *)(q + 2) == 0) {
        return -2;
    }
    if (*(u16 *)(q + 2) != 1 || q[1] != 0x73) {
        return -2;
    }
    return (s8)func_00151CB0();
}

typedef struct FadeRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u32 color;
} FadeRect;

typedef struct F2Overlay {
    u8 enabled;     /* 0x00 */
    char pad1[0xB];
    u32 unkC;
    u8 unk10;
} F2Overlay;

extern F2Overlay D_002F8800;
s32 return_disabled_resident_feature_query_zero_candidate(s32 id);
void net_flps0004(FadeRect *r);

void func_001BBCF0(void) {
    FadeRect r;
    F2Overlay *o = &D_002F8800;

    if (return_disabled_resident_feature_query_zero_candidate(0x58) == 0 && o->enabled != 0) {
        r.x = 0;
        r.w = 0x280;
        r.y = 0;
        r.h = 0x1C0;
        r.color = (o->unkC & 0xFFFFFF) | (o->unk10 << 24);
        net_flps0004(&r);
    }
}

typedef struct McFile {
    char pad0[0x54];
    s32 unk54;
} McFile;

extern McFile *mc_file_tbl[];
extern s32 D_00316094[];
extern s32 D_00308E18[];
extern s32 D_00308DA4[];
extern s32 MemcardWork[];
extern s32 D_00308D84[];
extern s32 D_00308D94[];
extern s32 D_00308E1C[];
extern char D_00308DC4[];
extern char D_00232370[];
extern char D_00316010[];
extern s32 D_0031607C[];

void func_001BFDA0(s32 a, s32 b) {
    McFile *mc = mc_file_tbl[D_00316094[0]];

    D_00308E18[0] = 2;
    D_00308DA4[0] = -1;
    MemcardWork[0] = 0;
    D_00308D84[0] = 0;
    D_00308D94[0] = a;
    D_00308E1C[0] = b;
    sprintf(D_00308DC4, D_00232370, D_00316010, D_00316010);
    D_0031607C[0] = mc->unk54;
}

extern char D_00247948[];
s32 func_5895C0(u8 a);
void func_6905D0();
void reqqueue_enqueue_16(char *s, s32 n);

void func_001DABC0(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            reqqueue_enqueue_16(buf, obj[3] + 8);
        }
    }
}

extern u16 D_003065AC[];
extern u16 D_490910[];  /* (GAME.BIN) */
extern u16 D_490A10[];  /* (GAME.BIN) */
extern u16 D_490B10[];  /* (GAME.BIN) */

#ifdef NON_MATCHING /* 27 differ: the original leaves the delay slots of the first two tests empty and shares one return 1 */
s32 func_001B2E80(u8 *o) {
    u8 k = o[2];

    if (k == *(u16 *)0x490C10 && D_490910[D_003065AC[0]] == D_490910[o[0x22]]) {
        return 1;
    }
    if (k == *(u16 *)0x490C12 && D_490A10[D_003065AC[0]] == D_490A10[o[0x22]]) {
        return 1;
    }
    if (k == *(u16 *)0x490C14) {
        if (D_490B10[D_003065AC[0]] == D_490B10[o[0x22]]) {
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

typedef struct Mc2SocketParam {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Mc2SocketParam;

extern s32 D_00315FD0[];
extern s32 D_0023BBD8[2];
extern char D_00315EC0[];
extern s32 D_0024ADE8;
s32 func_00180848();
s32 sceMc2CreateSocket();
void sceCdReadClock();

#ifdef NON_MATCHING /* 37 differ: the original keeps the address of the parameter block's fields in saved registers across the loop (a larger frame) */
void func_001BEF00(void) {
    Mc2SocketParam sp;
    s32 *m = MemcardWork;
    s32 i;

    memset(m, 0, 0xE8);
    D_0023BBD8[0] = 0;
    D_00315FD0[0] = 1;
    while (func_00180848(0) < 0) {
    }
    for (i = 0; i < m[4]; i++) {
        sp.unk0 = 2;
        sp.unk4 = i + 2;
        sp.unk8 = 0;
        D_0023BBD8[i] = sceMc2CreateSocket(&sp, D_00315EC0 + i * 0x100);
    }
    sceCdReadClock(&D_0024ADE8);
}
#endif

void func_001C6AB0(p)
char *p;
{
    memset(p, 0, 4);
    memcpy(p, D_00301D60, 0x1474);
}

void load_costume_asset_31b0(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            read_named_snd_file_wait_for_cri_completion_and_install_sound_bank_candidate(buf, obj[3] + 8);
        }
    }
}

extern char D_00247988[];
extern char D_00247998[];
extern char D_002479A8[];

void load_stage_asset_variant(u8 *obj) {
    char buf[0x80];
    s32 k = *(u16 *)(obj + 0xBC8);

    if (k == 0) {
        sprintf(buf, D_00247988, obj[0xBB0]);
    } else if ((u16)k == 0x5B) {
        sprintf(buf, D_00247998);
    } else {
        sprintf(buf, D_002479A8, obj[0xBB0]);
    }
    read_named_snd_file_wait_for_cri_completion_and_install_sound_bank_candidate(buf, obj[3] + 4);
}

void *flFindGroupRoot(void *g);
void func_00193270(void *root, s32 a, f32 t, f32 inv);

s32 func_00193210(void *g, s32 a, f32 t) {
    void *root = flFindGroupRoot(g);

    if (root != NULL) {
        func_00193270(root, a, t, 1.0f - t);
    }
    return 1;
}

void f2_func_001B29F0(void) {
    *(u16 *)0x490C1C = 0;
}

void f2_func_001B1E30(char *p) {
    memset(p, 0, 0x820);
    *(u16 *)(p + 0x810) = 0xFFFF;
}

extern s32 D_0024AD48;
extern s32 D_0021C4FC[];
extern u8 D_003065BB[];
extern u16 D_003065E4[];
s32 Mem_Alloc();
s32 flPS2GetSystemBuffAdrs();
s32 gfx_decode_image_dispatch();
void func_001B4710();
void func_001B3DB0();

#ifdef NON_MATCHING /* 23 differ: the original loads the buffer pointer into a0 for its tests (the pointer is a different type there) */
void func_001B4750(void) {
    s32 buf;

    if (D_0024AD48 == 0) {
        D_0024AD48 = Mem_Alloc(0x280000, 1);
        if (D_0024AD48 == 0) {
            return;
        }
    }
    buf = flPS2GetSystemBuffAdrs();
    if (buf == 0) {
        func_001B4710();
        return;
    }
    gfx_decode_image_dispatch(D_0021C4FC[0], buf, 1, 0);
    D_003065BB[0] = 1;
    func_001B3DB0(7, buf, 0x600, D_003065E4[0]);
}
#endif
