/* NETWK.BIN, File 2: the lobby file dialogs: their menus and the answer of a file fetch (request 0x1D). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern s8 D_0062E230[];
extern u8 D_0062E65B[], D_0062EE34[];
extern s32 f2_D_0062F1E0[];
extern char D_0062EDE5[][0x1D];
extern char D_0062E7F8[];
extern char D_006AE3E1[], D_006AE3E9[];
extern char f2_D_005FD1E0[], D_005FD1F8[], D_005FD208[];
extern char **D_005DCDC8[], **D_005DCEDC[];

s32 cursor_nav_byte(void *, s32, s32);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void f2_func_005D1190(NetF2Work *);
s32 func_005CFE80(NetF2Work *);
s32 func_005CFED0(NetF2Work *, NetF2Dialog *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int sprintf(char *, const char *, ...);
void cnLBS_Get_ServerMessage(char *);
void *memset(void *, int, unsigned int);
void text_tag_substitute(char *, char *);

/* Steps the file dialog menu: three target rows (confirm takes the name, 0x200 edits it), the fetch and send
   entries; 0x10 cancels. */
s32 func_005CE850(NetF2Work *w, NetF2Dialog *d) {
    if (cursor_nav_byte(&d->sel, 4, 2) == 0) {
        if (input_pressed(0x20) != 0) {
            switch (d->sel) {
            case 0:
            case 1:
            case 2:
                d->state = 4;
                d->step = 0;
                f2_func_005D1190(w);
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
                break;
            case 3:
                d->state = 3;
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
                break;
            case 4:
                if (func_005CFE80(w) == 0) {
                    request_bank_twelve_sound_by_event_second_entry_candidate(5);
                } else {
                    d->state++;
                    d->step = 0;
                    request_bank_twelve_sound_by_event_second_entry_candidate(1);
                }
                break;
            }
        } else if (input_pressed(0x10) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
            return 1;
        } else if (input_pressed(0x200) != 0) {
            switch (d->sel) {
            case 0:
            case 1:
            case 2:
                if (w->target[d->sel].id[0] != 0) {
                    d->state = 5;
                    d->step = 0;
                    request_bank_twelve_sound_by_event_second_entry_candidate(1);
                }
                break;
            }
        }
    }
    return 0;
}

/* Steps the fetched list menu: confirm waits 8 frames then opens the row or sends; 0x200 asks about the entry. */
s32 func_005CFC90(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        cursor_nav_byte(&d->sel, 3, 2);
        if (input_pressed(0x20) != 0) {
            if (d->sel == 3 && func_005CFE80(w) == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
            } else {
                d->step++;
                d->sub = 0;
                d->unk14 = 1;
                d->timer = 8;
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
            }
        } else if (input_pressed(0x10) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
            return 1;
        } else if (d->sel < 3 && input_pressed(0x200) != 0 && (s8)w->unk0 != 4) {
            if (func_005CFED0(w, d) == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
            } else {
                d->state = 4;
                d->step = 0;
                d->sub = 0;
            }
        }
        break;
    case 1:
        if (--d->timer <= 0) {
            if (d->sel == 3) {
                d->state++;
                d->step = 0;
                d->sub = 0;
            } else {
                d->state = 3;
                d->step = 0;
                d->sub = 0;
                f2_func_005D1190(w);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
            }
        }
        break;
    }
    return 0;
}

/* The file fetch's answer: adds a line about the target to the chat text D_0062E7F8, with the server message on
   failure. */
void func_005CF480(NetResult res) {
    char line[0x80];
    char msg[0x80];
    char text[0x80];
    s32 n;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x1D) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            n = f2_D_0062F1E0[0];
            if (D_0062EDE5[n][0] != 0) {
                sprintf(line, f2_D_005FD1E0, ((NetF2Work *)D_0062E230)->target[n].id,
                        ((NetF2Work *)D_0062E230)->target[n].name);
            } else {
                sprintf(line, D_005FD1F8, ((NetF2Work *)D_0062E230)->target[n].id, *D_005DCDC8[0]);
            }
            D_0062EE34[0] = 2;
            strcat(line, *D_005DCEDC[0]);
        } else {
            n = f2_D_0062F1E0[0];
            if (D_0062EDE5[n][0] != 0) {
                sprintf(line, f2_D_005FD1E0, ((NetF2Work *)D_0062E230)->target[n].id,
                        ((NetF2Work *)D_0062E230)->target[n].name, *D_005DCDC8[0]);
            } else {
                sprintf(line, D_005FD1F8, ((NetF2Work *)D_0062E230)->target[n].id, *D_005DCDC8[0]);
            }
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(msg);
            memset(text, 0, 0x40);
            text_tag_substitute(msg, text);
            strcat(line, text);
        }
        strcat(line, D_005FD208);
        strcat(D_0062E7F8, line);
    }
}
