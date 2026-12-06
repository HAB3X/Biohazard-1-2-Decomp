/* NETWK.BIN, File 2: the steps that put up the "entering" message, ask the server to enter the levels and leave the
   screen on its answer (File 1's func_00540820 in the shared online_front_end_small.c is another function). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

void create_modal_callback_for_caller_owned_tagged_text(u8 kind, void *arg);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)());
void enter_screen_mode(s32);
void func_005A63F0();

/* The steps (unk10): the message for 0x2E frames, the request, the wait; the answer (the byte at 0x98F) 1 restarts the
   front end's phase, 2 enters screen mode 4. */
void func_00540820(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        w->unk10++;
        create_modal_callback_for_caller_owned_tagged_text(0x14, w->unk5C8);
        w->unk16 = 0x2E;
        break;
    case 1:
        if (--w->unk16 < 0) {
            w->unk10++;
        }
        break;
    case 2:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 8;
        *((s8 *)w + 0x98F) = 0;
        LobbyReq_EnterLevels(0, 0, 0, func_005A63F0);
        break;
    case 3:
        timeout_counter_tick();
        break;
    case 4:
        if (*((s8 *)w + 0x98F) == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            w->unk12 = 0;
        } else if (*((s8 *)w + 0x98F) == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}
