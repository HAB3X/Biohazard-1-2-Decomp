/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > message_boxes.c */
/* NETWK.BIN: the lobby's predefined message boxes.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "netwk_widget.h"
#include "netwk_message_boxes.h"
#include "netwk_f2_screens.h"
#include "online_lobby_menus_decls.h"
#include "message_boxes_decls.h"
void func_005511B0(NetWidget *);

/* create_predefined_modal_text_callback: puts up one of the lobby's ready-made message boxes ("Connecting...", "The
   room is full" and so on). In: n, which message, by its number in the lobby's message list. It clears the marks left
   by the last box, takes a free slot from the pool of small jobs the lobby runs each frame, and sets the box up there
   with the message box's own drawing job (func_005511B0). If no slot is free, no box appears. Runs whenever a lobby
   screen tells the player something with a fixed message: the account screens, a lost connection, the mailbox, room
   entry and many more.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. The box's frame picture, by its number in the lobby's picture set: File 1 always uses 0x84;
   File 2 uses 0x8E for messages 0x86, 0x88 and 0xAF and 0x8D for the others. */
void create_predefined_modal_text_callback(s32 n) {
    NetWidget *w;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    w = (NetWidget *)allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        w->channel = n;
        w->task = func_005511B0;
#ifdef VERSION_F2
        if ((u8)(s8)n == 0x86 || (u8)(s8)n == 0xAF || (u8)(s8)n == 0x88) {
            w->pic = 0x8E;
        } else {
            w->pic = 0x8D;
        }
#else
        w->pic = 0x84;
#endif
    }
}
