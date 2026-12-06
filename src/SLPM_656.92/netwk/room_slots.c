/* NETWK.BIN, File 2: the room screen's member line, slot widgets, their counts and the blinking cursor. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

extern s8 D_0062E230[];
extern u8 D_0062E235[], D_0062EE35[];
extern u16 D_0062E682[];
extern s16 D_0062E322[], D_0062E234[];
extern s8 D_0062E24A[][4], D_0062E24B[][4];
extern u8 D_0062E24C[][4];
extern u16 f2_D_005EBF90[][2], D_005EBF92[][2], D_005EBFA0[];
extern u16 D_005EBFAE[];
extern char D_005FD340[], D_005FD348[];
extern char **D_005DCED8[];
extern char *D_005DE358[];
extern f32 D_002492E0;           /* match: the float literal in small data, kept as data */

NetWidget *allocate_first_free_overlay_callback_slot(void);
void clear_and_release_overlay_callback_record(void);
void ui_task_anim_reset(NetWidget *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
int sprintf(char *, const char *, ...);
char *get_second_default_character_name_table_unchecked_candidate(u8);
char *get_alternate_character_name_with_ninety_entry_check_candidate(s32);
s32 lookup_id_to_index(u8);
f32 func_00191B60(f32);
void func_005D3F20(NetWidget *w);

/* Widget task: draws the heading and the chosen member's name (with the title D_005DE358 for its byte), until
   the byte at unk10 is cleared. */
void func_005D3890(NetWidget *w) {
    char buf[0x80];

    if (*(u8 *)w->unk10 != 0) {
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        func_00542BF0(0xA0, 0xB0, 3, *D_005DCED8[0]);
        if (D_0062E24A[D_0062E234[0]][0] == 0) {
            char *name;

            if ((name = get_second_default_character_name_table_unchecked_candidate(D_0062E24C[D_0062E234[0]][0])) != NULL) {
                s8 n = D_0062E24B[D_0062E234[0]][0];

                if (n != 0) {
                    sprintf(buf, D_005FD340, name, D_005DE358[(s8)(s32)n]);
                    func_00542BF0(0x11C, 0xC4, 3, buf);
                } else {
                    func_00542BF0(0x11C, 0xC4, 3, name);
                }
            }
        } else {
            s32 i = (u16)lookup_id_to_index(D_0062E24C[D_0062E234[0]][0]);

            if (i >= 0) {
                char *s;

                if ((s = get_alternate_character_name_with_ninety_entry_check_candidate(i)) != NULL) {
                    func_00542BF0(0x11C, 0xC4, 3, s);
                }
            }
        }
    } else {
        clear_and_release_overlay_callback_record();
    }
}

/* Widget task: a blinking mark (alpha follows a sine of unk3A), restarted when unk9 is set. */
void func_005D39F0(NetWidget *w) {
    f32 a;

    if (*(u8 *)w->unk10 == 0) {
        clear_and_release_overlay_callback_record();
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->unk3A = 0;
        w->unk2C = -1;
        w->unk24 |= 0x80;
        if (w->unk2 == 0) {
            w->unk26 = 0x100;
        } else {
            w->unk26 = 0x168;
        }
        w->unk28 = 0xC0;
    case 1:
        w->unk3A = (u16)w->unk3A + 0x400;
        w->unk3A = (u16)w->unk3A & 0x7FFF;
        if (w->unk9 != 0) {
            w->unk3A = 0x4000;
            w->unk9 = 0;
        }
        a = 255.0f * func_00191B60(D_002492E0 * (f32)(s32)(u16)w->unk3A / 65536.0f);
        w->unk2C &= 0xFFFFFF;
        w->unk2C |= (u32)a << 24;
        break;
    }
}

#ifdef NON_MATCHING   /* the picture numbers are copied through a pointer in the original; 2 instructions more here */
/* the slots' three picture numbers, as the data at f2_D_0024AB18 holds them (6 bytes) */
typedef struct { f32 unk0; s16 unk4; } F2SlotPics;
extern f32 f2_D_0024AB18;
extern s16 f2_D_0024AB1C;
void roster_ui_slot_task(NetWidget *w);
void roster_ui_count_draw(NetWidget *w);

/* Opens the room screen's three slot widgets and then its two count widgets, once (D_0062EE35). */
void func_005D3B70(void) {
    F2SlotPics pics;
    F2SlotPics *p;
    s32 i;
    s32 j;
    NetWidget *w;

    p = &pics;
    p->unk0 = f2_D_0024AB18;
    p->unk4 = f2_D_0024AB1C;
    if (D_0062EE35[0] == 0) {
        D_0062EE35[0] = 1;
        for (i = 0; i < 3; i++) {
            w = allocate_first_free_overlay_callback_slot();
            if (w == NULL) {
                return;
            }
            w->unk0 = 1;
            w->unk1 = 1;
            w->unkC = roster_ui_slot_task;
            w->unk22 = ((u16 *)&pics)[i];
            w->unk26 = f2_D_005EBF90[i][0];
            w->unk28 = D_005EBF92[i][0];
            w->unk3 = i;
        }
        for (j = 0; j < 2; j++) {
            w = allocate_first_free_overlay_callback_slot();
            if (w == NULL) {
                return;
            }
            w->unk0 = 1;
            w->unk1 = 1;
            w->unkC = roster_ui_count_draw;
            w->unk3 = j;
        }
    }
}

#endif

/* Widget task of one of the three slots; slot 2 blinks and moves to the row front->unk444F2[0]. */
void roster_ui_slot_task(NetWidget *w) {
    NetFrontWork *front = (NetFrontWork *)D_0062E230;

    if (D_0062E235[0] != 0) {
        clear_and_release_overlay_callback_record();
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk1 = 1;
        w->unk4++;
        if (w->unk3 == 2) {
            ui_task_anim_reset(w);
        }
    case 1:
        if (w->unk3 == 2) {
            func_005D3F20(w);
            w->unk30 = 1;
            w->unk26 = f2_D_005EBF90[front->unk444F2[0]][0];
            w->unk28 = D_005EBF92[front->unk444F2[0]][0];
        }
        break;
    }
}

/* Widget task of the slot counts: widget 0 marks the next free place, widget 1 prints the count. */
void roster_ui_count_draw(NetWidget *w) {
    char buf[0x80];

    if (D_0062E235[0] != 0) {
        D_0062EE35[0] = 0;
        clear_and_release_overlay_callback_record();
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        if (w->unk3 == 0) {
            ui_task_anim_reset(w);
            w->unk22 = 0x123;
        }
    case 1:
        if (w->unk3 == 0) {
            func_005D3F20(w);
            if (D_0062E682[0] >= 4) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            w->unk26 = (D_0062E322[0] - 1) * 0x46 + 0xBA;
            w->unk28 = 0x138;
            /* match: read through the front work; by D_0062E682 mwcc reuses the compare's load */
            w->unk22 = D_005EBFA0[((NetF2Work *)D_0062E230)->unk456];
        } else {
            w->unk22 = 0x11F;
            w->unk26 = D_005EBFAE[D_0062E322[0]] - 0x10;
            w->unk28 = 0x170;
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            sprintf(buf, D_005FD348, D_0062E682[0]);
            func_00542BF0(D_005EBFAE[D_0062E322[0]], 0x178, 0, buf);
        }
        break;
    }
}

/* Advances the blink: the alpha byte of unk2C follows sin(unk3A), from the top again when unk9 is set. */
void func_005D3F20(NetWidget *w) {
    f32 a;

    w->unk3A = (u16)w->unk3A + 0x400;
    w->unk3A = (u16)w->unk3A & 0x7FFF;
    if (w->unk9 != 0) {
        w->unk3A = 0x4000;
        w->unk9 = 0;
    }
    a = 255.0f * func_00191B60(D_002492E0 * (f32)(s32)(u16)w->unk3A / 65536.0f);
    w->unk2C &= 0xFFFFFF;
    w->unk2C |= (u32)a << 24;
}
