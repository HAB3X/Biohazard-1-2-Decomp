// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > job_ask_three_choices_f1.c */
/* One of The Hive's room jobs: a question with three answers. A job is a small program a room's script starts; it runs
   every frame until it ends itself. It has its own file for it was built with another build of the compiler. */

#include "job_ask_three_choices_f1.h"

/* The bits of w that m picks. match: written out in place, two of the three flag tests give the original's registers
   only this way.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 MaskAnd(u32 w, u32 m) {
    return w & m;
}

/* The Hive (job 3 of its list, D_006D52D0): asks a question with three answers (message msg), with the room shown from
   the job's camera, while our player stands still. Up and down move the choice (with a sound); confirm picks it; the
   third answer or the cancel button ends the job with no reply. The reply is message msg + 1, + 2 or + 3, shown for 60
   frames (2 seconds), and depends on four flags the script names: a global flag A (flagA), two flags counted across the
   flag banks, B (flagB) and C (flagB + 1), and an event flag D (flagC).

   First answer: A set gives reply 1; else C set gives reply 2; else B clear gives reply 3 and sound 0x7D (sound table
   2); else (B set) it sets flag A and gives no reply.

   Second answer: with A clear, reply 2, or reply 3 and the sound when C is clear. With A set, reply 1 when D is set;
   else reply 2, or reply 3, the sound and flag D set when C is clear.

   When it ends it lets the room camera go and our player move again.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThreeChoicesThenReply(ThreeChoicesWork *w) {
    s32 reply;
    u32 c;
    Vec3 pos;
    u32 a;
    u32 b;

    pos = D_006D5380;
    if (Player_IsBusyOrFlagged(&D_006D5380) != 0) {
        w->step = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch (w->step) {
    case 0:
        w->step++;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_4778A4[gGamePlayerNo[0] * CHARACTER_SIZE] = 2;
        Camera_ForceRoomCamera(w->camera, 0xFFFF);
        w->cursor = 2;
        patch_selected_color_markup(w->msg, w->cursor, 3);
        Prompt_ShowMessage(w->msg, 1);
        break;
    case 1:
        if (gMenuPad.pressed & 0xC) {
            play_bank_sound_default(0xB, 0);
            if (gMenuPad.pressed & 4) {
                w->cursor = w->cursor == 0 ? 2 : w->cursor - 1;
            } else {
                w->cursor = w->cursor == 2 ? 0 : w->cursor + 1;
            }
        } else if (D_0048C020[0] & 0x20) {
            play_bank_sound_default(0xC, 0);
            if (w->cursor == 2) {
                w->step = 3;
            } else {
                w->step = 2;
            }
        } else if (D_0048C020[0] & 0x10) {
            w->step = 3;
        }
        patch_selected_color_markup(w->msg, w->cursor, 3);
        Prompt_ShowMessage(w->msg, 1);
        break;
    case 2:
        reply = 0;
        a = MaskAnd(gGlobalFlags[w->flagA >> 5], 1 << (w->flagA & 0x1F));
        b = (1 << (w->flagB & 0x1F)) & gWorldState.flags[w->flagB >> 5];
        c = (1 << ((w->flagB + 1) & 0x1F)) & gWorldState.flags[(w->flagB + 1) >> 5];
        if (w->cursor == 0) {
            if (a == 0) {
                if (c == 0) {
                    if (b == 0) {
                        reply = 3;
                        request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                    } else {
                        EvFlag_PutAsOurs(w->flagA, 1);
                    }
                } else {
                    reply = 2;
                }
            } else {
                reply = 1;
            }
        }
        if (w->cursor == 1) {
            if (a == 0) {
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                } else {
                    reply = 2;
                }
            } else {
                if (MaskAnd(gEventFlags[w->flagC >> 5], 1 << (w->flagC & 0x1F)) == 0) {
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    } else {
                        reply = 2;
                    }
                } else {
                    reply = 1;
                }
            }
        }
        if (reply != 0) {
            TimedText_ShowMode0((w->msg + reply) & 0xFFFF, 0x3C);
        }
    case 3:
        if (w->camera != 0xFF) {
            if (gRoomCamerasCurrent[0] == w->camera) {
                gForcedCameraTime[0] = 0;
                D_3AEF84[gRoomCamerasCurrent[0] * 0x198] = 0;
            }
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(w);
        break;
    }
}
