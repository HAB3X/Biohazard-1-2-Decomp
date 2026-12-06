/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, network wrapper). */
#include "mh1/types.h"
#include "netwk_ver.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0023C0CC;
int func_0058D720();
int func_0058D730();
int Net_demo_camera_set();
extern u8 D_0068C601[];
extern s32 D_0068C61C[];
int release_scene_auxiliary_subsystems_in_fixed_order_candidate();
int func_001B39B0();
int clr_item_work();
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s8 D_0068C624[];
extern s8 D_0068C625[];
extern s8 D_0068C626[];
extern s8 D_0068C627[];
extern s8 D_0068C628[];
extern s8 D_0068C629[];
extern s8 D_0068C62A[];
extern s8 D_0068C62B[];
extern s8 D_0068C62C[];
extern s8 D_0068C62D[];
int flCompact();
int release_first_matching_asset_for_each_key_in_range_candidate();
extern s32 D_0023C0EC;
extern s32 D_0023C0E8;
int func_0034AA60();
int func_00349E20();

s32 func_005898A0(void) {
    if (!(D_0068C601[0] & 1)) {
        return 2;
    }
    func_0058D720(0);
    func_0058D730();
    Net_demo_camera_set();
    D_0068C61C[0] = 0;
    D_0023C0CC = 0;
    return 1;
}

s32 net_ready_flag_get(void) {
    return (D_0068C601[0] & 1) == 0 ? 2 : 1;
}

void ui_gfx_page_setup(void) {
    release_scene_auxiliary_subsystems_in_fixed_order_candidate();
    func_001B39B0(6);
    clr_item_work();
}

void element_config_show_A(s8 arg0, s8 arg1) {
    D_0068C624[0] = arg1;
    D_0068C625[0] = arg0;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x80;
    D_0068C61C[0] |= 0x100;
    D_0068C61C[0] |= 0x200;
}

void element_config_show_B(s8 arg0, s8 arg1) {
    D_0068C626[0] = arg1;
    D_0068C627[0] = arg0;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x80000;
    D_0068C61C[0] |= 0x100000;
    D_0068C61C[0] |= 0x200000;
}

void text_field_reset_show_multi(void) {
    D_0068C628[0] = 0;
    D_0068C629[0] = 0;
    D_0068C62A[0] = 0;
    D_0068C62B[0] = 0;
    D_0068C62C[0] = 0;
    D_0068C62D[0] = 0;
    D_0068C61C[0] |= 0x4000;
    D_0068C61C[0] |= 0x8000;
    D_0068C61C[0] |= 0x02000000;
}

void clr_set_work(void) {
    release_first_matching_asset_for_each_key_in_range_candidate(0x4000, BY_GAME(8, 9));
    release_first_matching_asset_for_each_key_in_range_candidate(0x4100, 1);
    flCompact();
}

void start_frontend_archive_movie_only_if_inactive(void) {
    if (D_0023C0EC == 0) {
        func_0034AA60();
        D_0023C0EC = 1;
        D_0023C0E8 = 1;
    }
}

void func_00599EB0(void) {
    if (D_0023C0EC != 0) {
        func_00349E20();
        D_0023C0EC = 0;
        D_0023C0E8 = 0;
    }
}

void func_00599EE0(void) {
    if (D_0023C0EC == 0) {
        D_0023C0E8 = 0;
        return;
    }
    func_00349E20();
}

extern s32 D_003065DC[];
extern u16 D_003065AA[];
char *strcpy(char *, const char *);
extern char D_005F8110[];
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void lz_decompress_halfwords();
s32 rescache_lookup_current(s32);
void rescache_alloc_load_variantA();
void load_single_resource();
/* Loads the fourteen pictures from one packed file into the two caches, reusing those already cached. */
void func_00599930(s32 *first, s32 *second) {
    char path[0x100];
    s32 id;
    s32 i;
    u16 saved;
    s32 handle;
    s32 base;
    s32 packed;

    base = D_003065DC[0];
    id = 0x4000;
    packed = base + 0x100000;
    saved = D_003065AA[0];
    D_003065AA[0] = 0xFFFF;
    strcpy(path, D_005F8110);
    if (gfx_decode_image_dispatch(path, base, 0x10001, 0) == 0) {
        D_003065AA[0] = saved;
        return;
    }
    lz_decompress_halfwords(base, packed);
    for (i = 0; i < 6; i++, packed += 0x10500, id++) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *first++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *first++ = rescache_lookup_current(id);
        }
    }
    for (; i < 8; id++, i++, packed += 0x10500) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *second++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *second++ = rescache_lookup_current(id);
        }
    }
    load_single_resource();
}
