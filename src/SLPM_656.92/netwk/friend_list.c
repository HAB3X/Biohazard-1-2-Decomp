/* NETWK.BIN, File 2: the friend list screen: copies the entries into the shown list in order of their key, lets the
   player flag them, and its widgets. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

/* one entry of the friend list (D_005FE6C0) and of the shown copy (D_00695410) */
typedef struct {
    char name[0x20];
    u32 key;                        /* 0x20: the shown list is sorted by it */
    u32 flag;                       /* 0x24: bit 0 set by the player, bit 7 that it changed */
} F2FriendEntry; /* 0x28 */
typedef struct { u32 flag; u8 unk4[0x24]; } F2FriendFlag;

typedef struct {
    u8 state;                       /* 0x0 */
    u8 unk1[7];
    s16 shown;                      /* 0x8: entries copied */
    s16 count;                      /* 0xA */
    s16 sel;                        /* 0xC: the cursor's line */
    s16 top;                        /* 0xE: the first line shown */
} F2FriendView;

extern F2FriendEntry D_00695410[100], D_005FE6C0[100];
extern F2FriendFlag D_00695434[];

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strncmp(const char *, const char *, unsigned int);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void func_00543AC0(s16 *, s16 *, u8, s32, s32);
void build_roster_display_list(F2FriendView *);
void func_005A44A0(F2FriendView *d, F2FriendEntry *e);

extern s16 D_005E8118[], D_005E8128[];
extern NetListLine *D_005DC728[];
extern char f2_D_005F8C90[];
extern f32 D_002492E0;           /* match: the float literal in small data, kept as data */
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
int sprintf(char *, const char *, ...);
unsigned int strlen(const char *);
f32 func_00191B60(f32);

/* Leaves the screen: writes the changed flags back into the friend list, by the first 8 characters of the name. */
void func_005A4180(NetF2Work *w) {
    s32 i;
    s32 j;
    F2FriendEntry *f;
    F2FriendEntry *e;
    u32 *flag;

    w->unk1 = 0;
    w->unkE = 0;
    w->unkF = 0;
    w->unk10 = 0;
    w->unk11 = 0;
    for (i = 0; i < 100; i++) {
        e = &D_00695410[i];
        if (*(flag = &e->flag) & 0x80) {
            f = D_005FE6C0;
            for (j = 0; j < 100; j++, f++) {
                if (strncmp(f->name, e->name, 8) == 0) {
                    f->flag = *flag & 0x7F;
                }
            }
        }
    }
}

/* Builds the shown list: the flagged entries, then the others that have a key. */
void func_005A42B0(F2FriendView *d) {
    s32 i;

    d->count = 0;
    memset(D_00695410, 0, sizeof(D_00695410));
    d->shown = 0;
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag != 0) {
            func_005A44A0(d, &D_005FE6C0[i]);
        }
    }
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag == 0 && D_005FE6C0[i].key != 0) {
            func_005A44A0(d, &D_005FE6C0[i]);
        }
    }
    d->state++;
    build_roster_display_list(d);
}

/* Steps the list: left and right flag the chosen entry; button 0x10 leaves (returns 1). */
s32 func_005A43A0(F2FriendView *d) {
    s32 n;

    func_00543AC0(&d->top, &d->sel, d->count, 7, 2);
    if (input_pressed(0x40004) != 0 || input_pressed(0x80008) != 0) {
        n = d->sel + d->top;
        if (D_00695410[n].name[0] != 0) {
            D_00695434[n].flag ^= 1;
            /* match: the sum sits in n for the name test and the first update, and the second update adds the
               offsets again; one n for all three, or the sum written out each time, gives other code */
            D_00695434[d->sel + d->top].flag |= 0x80;
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    }
    if (input_pressed(0x10) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return 1;
    }
    return 0;
}

/* Adds entry e to the shown friend list in the place its key gives (the list is kept in ascending order of key): puts
   it at the end, then moves it up past the entries with a bigger key. */
void func_005A44A0(F2FriendView *d, F2FriendEntry *e) {
    F2FriendEntry tmp;
    s32 i;
    s32 n;
    u32 *kp;
    F2FriendEntry *prev;
    F2FriendEntry *cur;

    if (d->count < 100) {
        memcpy(&D_00695410[d->count], e, sizeof(F2FriendEntry));
        d->count++;
        d->shown++;
        i = d->shown - 2;
        if (i >= 0) {
            n = d->shown - 1;
            cur = &D_00695410[n];
            prev = &D_00695410[n - 1];
            /* match: the key of the entry before cur is read through a pointer made from cur. */
            kp = (u32 *)((u8 *)cur - 8);
            do {
                if (!(e->key < *kp)) {
                    break;
                }
                memcpy(&tmp, prev, sizeof(F2FriendEntry));
                memcpy(prev, e, sizeof(F2FriendEntry));
                memcpy(cur, &tmp, sizeof(F2FriendEntry));
            } while (--i >= 0);
        }
    }
}

NetWidget *allocate_first_free_overlay_callback_slot(void);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void spawn_menu_widgets_from_table(s32, s32, s8 *, s8);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void func_005A48F0(NetWidget *);
void func_005A4A20(NetWidget *);
void func_005A4A60(NetWidget *);

/* Builds the friend list screen's widgets: its frame, a line and a mark for each of up to 7 friends, the two
   scroll arrows and, with friends shown, the menu. */
void build_roster_display_list(F2FriendView *d) {
    NetWidget *w;
    s32 i;
    s32 n;

    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    if ((w = allocate_first_free_overlay_callback_slot()) != NULL) {
        w->unk0 = 1;
        w->unk1 = 1;
        w->unk22 = 0x13A;
        w->unk30 = 1;
        w->unk2 = 0;
        if ((w = allocate_first_free_overlay_callback_slot()) != NULL) {
            w->unk0 = 1;
            w->unk1 = 1;
            w->unk22 = 0x13B;
            w->unk34 = -0x1A;
            n = d->shown;
            if (n > 7) {
                n = 7;
            }
            for (i = 0; i < n; i++) {
                if ((w = allocate_first_free_overlay_callback_slot()) == NULL) {
                    return;
                }
                w->unk0 = 1;
                w->unk1 = 1;
                w->unk22 = 0x6C;
                w->unk30 = 1;
                w->unk26 = 0x28;
                w->unk28 = D_005E8118[i];
                w->unkC = func_005A4A20;
                w->unk3 = i;
                w->unk10 = d;
                if ((w = allocate_first_free_overlay_callback_slot()) == NULL) {
                    return;
                }
                w->unk0 = 1;
                w->unk30 = 1;
                w->unkC = func_005A4A60;
                w->unk3 = i;
                w->unk10 = d;
            }
            if ((w = allocate_first_free_overlay_callback_slot()) != NULL) {
                w->unk0 = 1;
                w->unk1 = 0;
                w->unk22 = 0x6D;
                w->unk30 = 1;
                w->unk2 = 0;
                w->unkC = func_005A48F0;
                w->unk10 = d;
                if ((w = allocate_first_free_overlay_callback_slot()) != NULL) {
                    w->unk0 = 1;
                    w->unk1 = 0;
                    w->unk22 = 0x6E;
                    w->unk30 = 1;
                    w->unk2 = 1;
                    w->unkC = func_005A48F0;
                    w->unk10 = d;
                    if (d->shown != 0) {
                        spawn_menu_widgets_from_table(0x22, 0, (s8 *)d, 2);
                    }
                    spawn_room_header_widget(0x24);
                    enable_special_black_overlay_pass();
                }
            }
        }
    }
}

/* Widget task: a blinking mark beside the list's chosen line. */
void func_005A4790(NetWidget *w) {
    F2FriendView *d = w->unk10;
    f32 a;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->unk3A = 0;
        w->unk24 |= 0x80;
    case 1:
        w->unk28 = D_005E8128[d->sel];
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

/* Widget task: one line of the shown friend list: its number, name, second string and flag caption. */
/* @bug: with nothing shown, unk26 takes an unset value. */
void func_005A4A60(NetWidget *w) {
    char buf[0x40];
    F2FriendView *d;
    s16 x;
    s16 n;
    s16 len;

    w->unk30 = 0;
    d = w->unk10;
    n = d->top + w->unk3;
    w->unk26 = 0x28;
    w->unk28 = D_005E8118[w->unk3];
    w->unk1 = 0;
    if (d->shown != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, f2_D_005F8C90, n + 1);
        func_00542BF0(w->unk26 + 0x26, w->unk28 + 7, 0, buf);
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_00695410[n].name, 8);
        func_00542BF0(w->unk26 + 0x70, w->unk28 + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_00695410[n].name + 0xC, 0x10);
        func_00542BF0(w->unk26 + 0xD8, w->unk28 + 7, 0, buf);
        len = (s16)strlen(buf); /* match: the length is its own local */
        x = w->unk26 + 0xDE + len * 9;
        if (d->sel == w->unk3) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DC728[0]; /* match: the flag's offset is added in a second step */
        l = l + (D_00695434[n].flag & 1);
        ui_draw_set_size(l->size);
        func_00542BF0(l->x, w->unk28 + 7, l->align, l->text);
    }
    w->unk26 = x;
    w->unk28 += 8;
}

extern char D_0062FC0C[];
extern u32 D_0062E210[];

static inline void SeenName(F2FriendEntry *e, char *id, char *name) {
    memset(e->name, 0, 0xC);
    memset(e->name + 0xC, 0, 0x14);
    memcpy(e->name, id, 8);
    memcpy(e->name + 0xC, name, 0x10);
}

/* Marks the player id (called name) in the friend list as seen at D_0062E210; returns whether a known entry has
   a flag set. A new player takes a free entry, else the unflagged one with the latest key. Our own id (D_0062FC0C)
   and calls with skip set do nothing. */
/* match: only -O4 allocates the second loop's offset and entry registers as the original does. */
#pragma push
#pragma optimization_level 4
s32 func_005A3F20(char *id, char *name, s32 skip) {
    s32 i;
    s32 pick;
    u32 latest;
    F2FriendEntry *e;

    if (strncmp(D_0062FC0C, id, 8) == 0) {
        return 0;
    }
    if (skip != 0) {
        return 0;
    }
    for (i = 0, e = D_005FE6C0; i < 100; i++, e++) {
        if (strncmp(e->name, id, 8) == 0) {
            e->key = D_0062E210[0];
            return e->flag != 0;
        }
    }
    for (latest = 0, pick = 0, i = 0; i < 100; i++) {
        e = &D_005FE6C0[i];
        if (e->key == 0) {
            SeenName(&D_005FE6C0[i], id, name);
            D_005FE6C0[i].key = D_0062E210[0];
            D_005FE6C0[i].flag = 0;
            return 0;
        }
        if (e->flag == 0 && latest < e->key) {
            latest = e->key;
            pick = i + 1;
        }
    }
    if (pick != 0) {
        e = &D_005FE6C0[pick - 1];
        SeenName(&D_005FE6C0[pick - 1], id, name);
        D_005FE6C0[pick - 1].key = D_0062E210[0];
        D_005FE6C0[pick - 1].flag = 0;
    }
    return 0;
}
#pragma pop
