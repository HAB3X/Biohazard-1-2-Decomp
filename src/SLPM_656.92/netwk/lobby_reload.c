/* NETWK.BIN, File 2: the room list's cursor between the shoulder buttons, and the reload of the lobby page. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_f2.h"
#include "options.h"

typedef struct {
    u8 unk0[0x2E6C];
    char id[8];                     /* 0x2E6C */
} F2RoomAt;
typedef struct {
    u8 unk0[0x44C];
    s8 unk44C;                      /* 0x44C: the room picked */
    u8 unk44D[0x900 - 0x44D];
    s8 unk900;                      /* 0x900: the room shown */
    u8 unk901[0x3D0C - 0x901];
    char own[8];                    /* 0x3D0C: our room's name */
} F2ChoiceWork;

extern s8 D_00696DD0[];
extern u8 D_0062E237[];
extern u8 D_0068C4A0[];
extern char D_005FA930[];
extern u8 D_0024AEF8, D_0024B394;
extern s8 D_0024B4A0;

s32 input_pressed(s32);
s32 func_005B3900(s8, s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
int strcmp(const char *, const char *);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_00542DD0(void);
void FlushCache(int);
void *memset(void *, int, unsigned int);
void func_005749A0(s32);
char *strcpy(char *, const char *);
void func_00560F90(s32);
s32 func_005615F0(void);
s32 func_005660D0(void);
void screen_gfx_reset(void);
void func_005BC1B0(void);
void register_lobby_texture_slots(s32);
void func_005432B0(void);
s32 func_005BC170(void);
void reset_lobby_sm_flags(void);

/* Moves the shown room with buttons 0x800 and 0x400; returns 1 when another room is now shown. */
s32 func_005AEB90(F2ChoiceWork *w) {
    s32 r = 0;
    s8 old;
    s32 n;

    if (input_pressed(0x800) != 0) {
        old = w->unk900;
        n = (u8)func_005B3900(old, 0);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * 0x3A8;
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = func_005B3900(w->unk900, 0);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    } else if (input_pressed(0x400) != 0) {
        old = w->unk900;
        n = (u8)func_005B3900(old, 1);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * 0x3A8;
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = func_005B3900(w->unk900, 1);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    }
    if (w->own[0] == 0) {
        w->unk900 = func_005B3900(w->unk900, 0);
    }
    w->unk44C = w->unk900;
    return r;
}

/* Reloads the lobby page (D_005FA930) into D_0068C4A0 and goes on when it has loaded. */
void func_005B6640(void) {
    s8 *step = D_00696DD0;

    switch (*step) {
    case 0:
        (*step)++;
        clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        func_00542DD0();
        D_0062E237[0] = 0;
        break;
    case 1:
        (*step)++;
        FlushCache(0);
        memset(D_0068C4A0, 0, 0x100);
        func_005749A0(D_00306590.unk4C + 0x2FF000);
        D_0024AEF8 = 0;
        D_0024B394 = 0;
        strcpy((char *)D_0068C4A0, D_005FA930);
        func_00560F90(0);
        break;
    case 2:
        switch (func_005615F0()) {
        case 0:
            break;
        case 1:
            if (func_005660D0() != 0) {
                screen_gfx_reset();
                *step = 4;
                D_0024AEF8 = 0;
            } else {
                (*step)++;
                D_0024AEF8 = 1;
            }
            break;
        case 2:
            break;
        case -1:
            screen_gfx_reset();
            D_0024AEF8 = 0;
            D_0024B4A0 = -0x7B;
            func_005BC1B0();
            break;
        case -100:
            screen_gfx_reset();
            *step = 1;
            break;
        }
        break;
    case 3:
        (*step)++;
        screen_gfx_reset();
        register_lobby_texture_slots(0);
        func_005432B0();
        break;
    case 4:
    default:
        if (func_005BC170() != 0) {
            reset_lobby_sm_flags();
        }
        break;
    }
}
