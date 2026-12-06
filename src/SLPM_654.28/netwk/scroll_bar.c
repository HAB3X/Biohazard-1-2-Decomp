/* NETWK.BIN, File 1: the option screen's scroll bar (File 2 has it as func_005B8CF0 in its option_screen.c, reading
   the same values from one block). */
#include "mh1/types.h"
#include "netwk_widget.h"

extern s8 D_0062EB09[]; /* the lines shown */
extern u8 D_00633E24[]; /* the lines in all */
extern s8 D_0062EB06[];
extern s16 D_0062EB14[];

/* Widget task: a scroll bar, its length the share of the lines shown and its top at the first line. */
void func_005C0ED0(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;
    s32 cur;
    u32 mx;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk26 = 0x257;
        w->unk28 = 0x30;
        w->unk24 |= 0x200;
        w->unk3C = 0x10;
        w->unk3E = 0x90;
    case 1:
        cur = D_0062EB09[0];
        mx = D_00633E24[0];
        /* match: mx <= cur instead of cur >= mx keeps the compare in $at */
        if ((s32)mx <= cur) {
            r = 1.0f;
        } else {
            r = (f32)cur / (f32)mx;
        }
        n = mx - cur;
        h = 304.0f * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (0x130 - h) / (s16)n;
        }
        w->unk28 = (f32)(step * D_0062EB06[0] + 0x48) - D_0062EB14[0] / 100.0f * step;
        w->unk3E = h;
        break;
    }
}
