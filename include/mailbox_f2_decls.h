/* FILE 2 ONLY | include > mailbox_f2_decls.h */
#ifndef MAILBOX_F2_DECLS_H
#define MAILBOX_F2_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern u8 D_005FE658[];
s32 WriteMail_RunInDialog();
s32 Mailbox_StepBlockSender();
s32 Mailbox_StepAddSenderToFriends();
extern s16 D_005EBDB0[];
extern WidgetDef *D_005EBDA0[];

#endif
