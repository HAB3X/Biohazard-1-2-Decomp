/* BOTH GAMES | include > netwk_message_boxes.h */
#ifndef NETWK_MESSAGE_BOXES_H
#define NETWK_MESSAGE_BOXES_H
/* NETWK.BIN: the lobby's predefined message boxes (src/online/lobby/menus/message_boxes.c). */

/* Starts the message widget with predefined message n. */
void create_predefined_modal_text_callback(s32 n);

/* The box that shows the server's own message (create_modal_for_tagged_text; NetFrontWork.serverMessage). */
#define MODAL_SERVER_MESSAGE 0x14

#endif
