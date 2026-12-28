// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > not sorted yet > timer_draw_f1.c */
/* The countdown of a File 1 scenario on the screen. File 2's copy is timer_draw_f2.c in the menu folder. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "timer_draw_f1_decls.h"
#include "world_state.h"

/* Whether bit n of the list of bits a is on. */
#define BIT_TEST(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])

/* Draws the scenario's countdown on the screen: minutes, seconds and hundredths, from the script timer its job names
   (the job's third flag picks which of two), or, once the job's fourth flag is on, one sign that fades in and out
   instead. The time is counted in frames, 30 a second.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Timer_Draw(Job *unused) {
    Job *j = gJobHooks[1].j;
    u32 tex;
    s32 v;
    s32 min;
    s32 sec;
    s32 cs;

    if (j != NULL && gJobHooks[1].unk0 != 0) {
        tex = rescache_lookup_current(0x2500);
        flSetRenderState(0x6C, 1);
        set_blend_mode(4, 5);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        SetFilterMode(0);
        if (!BIT_TEST(gWorldState.flags, j->args[4])) {
            v = (BIT_TEST(gWorldState.flags, j->args[3]) == 0) ? j->args[0] : j->args[1];
            if (v >= 8) {
                return;
            }
            min = gScriptOptions[v] / 1800;
            sec = (gScriptOptions[v] % 1800) / 30;
            cs = ((gScriptOptions[v] % 30) * 100) / 30;
            if (min > 99) {
                min = 99;
            }
            if (min < 0) {
                min = 0;
            }
            if (sec > 59) {
                sec = 59;
            }
            if (sec < 0) {
                sec = 0;
            }
            if (cs > 99) {
                cs = 99;
            }
            if (cs < 0) {
                cs = 0;
            }
            Hud_DrawSmallPic(0, min / 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(1, min % 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(2, 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(3, sec / 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(4, sec % 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(5, 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(6, cs / 10, 0xC0FFFFFF);
            Hud_DrawSmallPic(7, cs % 10, 0xC0FFFFFF);
        } else {
            u32 color;

            if ((s8)j->unk5 == 0) {
                j->unkC += 0x10;
                if (j->unkC > 0xFF) {
                    j->unk5 = 1;
                    j->unkC = 0xFF;
                }
            } else {
                j->unkC -= 0x10;
                if (j->unkC < 0) {
                    j->unk5 = 0;
                    j->unkC = 0;
                }
            }
            color = (j->unkC << 24) | 0x00E01010;
            j->unkC += *(s16 *)j->unkE;
            if (j->unkC & 0x100) {
                *(s16 *)j->unkE = -*(s16 *)j->unkE;
                j->unkC += *(s16 *)j->unkE;
            }
            Hud_DrawSmallPic(0, 11, color);
        }
        flSetRenderState(0x6C, 0);
    }
    gJobHooks[1].unk0 = 0;
}
