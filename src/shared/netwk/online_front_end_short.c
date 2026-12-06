/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online front end). */
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_ver.h"
typedef long long s64;
typedef unsigned long long u64;
extern s32 D_003065F4[];
extern s32 D_008B90EC[];

int func_0059A740();
int func_001B39B0();
#ifdef VERSION_F2
void func_001B4750(void);
#endif
int set_active_font_control_word_a0_candidate();
int load_missing_sixteen_lobby_texture_keys_from_owned_filename_table_candidate();
int load_named_assets_pair();
int clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
int func_005BBB80();
int release_scene_model_motion_caches_and_mode3_service_candidate();
int clr_eft_work();
extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
extern s8 D_0062E230[];
extern s8 D_0062EB91[];
extern f32 D_0062EB98[];
extern f32 D_0062EB9C[];

void func_00540240(void) {
    s32 temp_v0;

#ifdef VERSION_F2
    func_001B4750();
#else
    func_001B39B0(7);
#endif
    set_active_font_control_word_a0_candidate(1);
    load_missing_sixteen_lobby_texture_keys_from_owned_filename_table_candidate(0, 0, 0);
    load_named_assets_pair();
    temp_v0 = load_lobby_dictionary_into_workspace();
    if (temp_v0 != 0) {
                func_0059A740(D_003065F4[0] + BY_GAME(0x47640, 0x32100), temp_v0);
        return;
    }
    func_0059A740(0, 0);
}

extern s8 D_0062E64B[], D_0062E230[];
extern u8 D_0023C0BC;
void set_rgb_palette_entry_and_publish_opaque_color(s32);
s32 load_lobby_dictionary_into_workspace(void);
void func_005BE050(s8 *);

void func_005402C0(void) {
    s8 *w = D_0062E230;
    s32 r;

    switch (D_0062E64B[0]) {
    case 0:
        set_rgb_palette_entry_and_publish_opaque_color(0);
        func_001B39B0(7);
        set_active_font_control_word_a0_candidate(1);
        w[0x41B]++;
        break;
    case 1:
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            func_0059A740(D_003065F4[0] + 0x47640, r);
        } else {
            func_0059A740(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x53C) = 0xE10;
        func_005BE050(w + 0x540);
        D_0023C0BC = 0;
        break;
    }
}

extern s32 D_003064D0[];
extern s32 D_003064D8[];
extern s32 D_003064E8[];
extern s32 D_0062DCD0[];
extern s32 D_0062DCD8[];
extern s32 D_0062DCE0[];
extern s8 D_0062E64A[];
extern s8 D_0062E67A[];
void populate_lobby_keyboard_snapshot_adapter(void);
void func_005BDD20(void);
void roomlist_screen_tick(void);
void func_005400D0(void);
void func_005402C0(void);
void func_005404A0(void);
void func_005404B0(void);
s32 func_005BBB90(void);
void func_005BC1E0(void);
void func_005BC370(void);

/* The lobby's frame: takes the pad words, then runs the screen D_0062E64A names (0 to 9). Only screen 5 passes its
   result on. */
s32 ObjAttach_FreeUnkept(void) {
    populate_lobby_keyboard_snapshot_adapter();
    D_0062E67A[0] = 0;
    D_0062DCD8[0] = D_003064D0[0];
    D_0062DCD0[0] = D_003064D8[0];
    D_0062DCE0[0] = D_003064E8[0];
    switch (D_0062E64A[0]) {
    case 6:
        func_005BDD20();
        break;
    case 7:
        roomlist_screen_tick();
        break;
    case 3:
        func_005400D0();
        break;
    case 0:
        func_005402C0();
        break;
    case 1:
        func_005404A0();
        break;
    case 4:
        func_005404B0();
        break;
    case 5:
        return func_005BBB90();
    case 8:
        func_005BC1E0();
        break;
    case 9:
        func_005BC370();
        break;
    }
    return 0;
}

void func_005404B0(void) {
    release_scene_model_motion_caches_and_mode3_service_candidate();
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    clr_eft_work();
    func_005BBB80();
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
    D_008B90EC[0] = 0;
}

void mark_mode_five_session_notice_state_one(void) {
    if ((D_0062E230[0] != 6) && (D_0062E230[0] == 5)) {
        D_0062EB91[0] = 1;
    }
}

void progress_gauge_advance(void) {
    f32 temp_f1;

    if (D_0062EB9C[0] <= 200.0f) {
        temp_f1 = D_0062EB9C[0] + D_0062EB98[0];
        D_0062EB9C[0] = temp_f1;
        if (!(temp_f1 < 100.0f)) {
            D_0062EB9C[0] = 100.0f;
        }
    }
}

typedef struct ObDlRow {
    f32 f0;
    f32 f1;
    f32 f2;
} ObDlRow;

extern ObDlRow D_005FFEC0[];
extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];
s32 cnLBS_Get_FileDownloadInfo();
void *memset(void *, int, int);
int memcpy();           /* declared this way: the original loads the source before the length */

/* The download list's reply: keeps its rows and the file they describe. */
void func_0054E7A0(NetResult res) {
    u8 count;
    ObDlRow *rows;
    s32 i;

    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                D_005FFEC0[i] = *rows;
                rows++;
            }
            memset((u8 *)(D_003065F4[0] + 0x15540), 0, 0x2100);
            memcpy((u8 *)(D_003065F4[0] + 0x15540), *(void **)&D_005FFEC0[0].f2, *(s32 *)&D_005FFEC0[0].f0);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else if (res.val == -1) {
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}
