/* NETWK.BIN, File 2: the chat line of the lobby (File 1's func_005A7CE0 in the shared online_results_and_rankings_short.c
   keeps its text and flags elsewhere). */
#include "common.h"
#include "mh1/types.h"

extern s8 D_0062DE03[], D_0062DE04[], D_0062E777[];
extern u8 D_0062E230[];
extern char D_0062E354[];
extern s32 D_0062DCD0[], D_0062DCD8[], D_0062DCE0[];
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void func_00553470(s32, u8, u16, char *);
s32 SoftKeyboard_move();
s32 func_005A8E20(char *);
void func_005609A0(u8, char *, s32);
void SoftKeyboard_exit(void);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(s32, s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
s32 input_pressed(s32);
void *memset(void *, int, unsigned int);
unsigned strlen(const char *);

/* Sends what the keyboard holds as a chat line, to the room D_0062E230 names. */
static inline void SendChat(void) {
    func_005609A0(D_0062E230[0], D_0062E354, (u16)strlen(D_0062E354));
}

/* The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else
   button 0x100 turns the chat window on and off and 0x10 closes it. */
s32 func_005A7CE0(void) {
    if (D_0062DE03[0] != 0) {
        if (D_0062DE04[0] == 0) {
            D_0062DE04[0]++;
            memset(D_0062E354, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            func_00553470(0, 0, 0x21, D_0062E354);
            request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x42);
        } else {
            if (!SoftKeyboard_alive_check()) {
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                return 1;
            }
            switch ((s8)SoftKeyboard_move(D_0062E354, D_0062DCD0[0], D_0062DCD8[0] | D_0062DCE0[0])) {
            case 0:
                if (strlen(D_0062E354) != 0) {
                    SendChat();
                    memset(D_0062E354, 0, 0x80);
                    D_0062DE03[0] = 0;
                    D_0062DE04[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
                if (func_005A8E20(D_0062E354) != 0 && strlen(D_0062E354) != 0) {
                    SendChat();
                }
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    if (input_pressed(0x100) != 0) {
        D_0062E777[0] ^= 1;
        if (D_0062E777[0] == 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
        } else {
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        }
    } else if (D_0062E777[0] != 0 && input_pressed(0x10) != 0) {
        D_0062E777[0] = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return 1;
    }
    return D_0062E777[0];
}
