/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, end of netwk). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

void func_005D2620(void) {

}

extern u8 D_0062E230[];
extern u8 D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
void func_00542840(void *);

void func_005D2740(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xC;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
}

void func_005D5B60(void) {

}

void func_00548020(void);
void func_00552740(void);
void ui_sound_play_a(s32, s32);

s32 presence_list_reset(void *w, s8 *step) {
    func_00548020();
    (*step)++;
    func_00552740();
    ui_sound_play_a(0, 0xA);
    return 0;
}
