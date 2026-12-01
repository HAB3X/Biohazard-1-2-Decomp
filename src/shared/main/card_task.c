/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/card_task.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define CardTask_EndIfDone mc_act_return
#define CardTask_PollStep mc_act_check
#define Card_IsChanged McActNewChk
#define gCardTask D_00308D74

#include "mh2/common.h"
#include "mh2/syssettings.h"
#include "mh2/em.h"
#include "mh2/save.h"
#include "mh2/player.h"
#include "mh2/objhead.h"
#include "mh2/card.h"
#include "mh2/syssave.h"
#include "mh2/net_menu.h"
#include "mh2/scene.h"
#include "mh2/text.h"
#include "mh2/chat_phrases.h"
#include "mh2/libmc.h"

extern s32 gCardFileKind;
extern s32 gCardLocked;
extern McDirEntry gCardDirEntry;
extern char gCardDeletePath[];
extern McDirEntry gCardFileAttr;
extern u8 gOldGameKind;
extern SaveData *gCardSlots;

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
void MWSFD_GetCcirFx(void);
void MWSFD_CnvFrmUpHalfARGB8888(void);
char *strcpy(char *dst, const char *src);
s32 sceMcSetFileInfo(s32 port, s32 slot, char *name, McDirEntry *info, s32 flags);
char *strcat(char *dst, const char *src);
s32 Card_StubFail(void);
s32 sprintf(char *buf, char *fmt, ...);
void CardState_SetFlags(s32 a);
extern struct NetMenu;
s32 sceMcGetDir(s32 port, s32 slot, char *name, u32 mode, s32 max, McDirEntry *table);
u16 strlen(char *s);

#pragma rodata on
extern char gCardSaveTitle1[24];
extern char gCardSaveTitle2[13];
extern char gCardIconSysName[12];
extern char gCardSaveIconName[12];
extern char gCardSystemFileName[16];
extern char gCardCharFileName0[16];
extern char gCardCharFileName1[16];
extern char gCardCharFileName2[16];
extern char gCardPatchFileName[16];
extern char gNetFileTitle1[16];
extern char gNetFileTitle2[16];
extern char gNetFileIcon1[16];
extern char gNetFileIcon2[16];
extern char gNetFileIcon3[16];
extern char gNetFileName[16];

extern char gCardNoName[32];
extern char gOldMhgDirName[16];
#pragma rodata off

void Card_Lock(void);

void Card_Unlock(void);

void Card_Init(void);

s32 Card_Sync(CardTask *task);

s32 Card_GetInfo(CardTask *task);

s32 Card_GetDirEntry(CardTask *task);

s32 Card_ReadFile(CardTask *task);

s32 Card_MkDir(CardTask *task);

s32 Card_CreateFile(CardTask *task);

s32 Card_WriteFile(CardTask *task);

s32 Card_SetFileInfo(CardTask *task);

s32 Card_Delete(CardTask *task);

s32 Card_Format(CardTask *task);

s32 Card_StubFail(void);

#pragma rodata on
extern char gCardDirListFmt[5];
extern char gCardPathFmt[6];
extern char gCardNameFmt[3];
#pragma rodata off

s32 Card_DeleteDir(CardTask *task);

s32 Card_GetDir(CardTask *task);

void CardTask_Begin(s32 i);

void CardTask_Update(void);

void CardTask_End(void);

void CardTask_IdleStep(void);

void CardTask_EndIfDone(CardTask *task);

void CardTask_StartPoll(void);


/* Polls Card_GetInfo on the current port and moves to the next port when it finishes. Never ends.
 */
// src: MH2 0x003DF6E0
// src: MH1 0x0027FF40
void CardTask_PollStep(CardTask *task) {
    if (Card_GetInfo(task) >= 0) {
        if (++task->port >= task->portCount) {
            task->port = 0;
        }
    }
}

void CardTask_StartRead(s32 port, u8 *buf);

void CardTask_ReadStep(CardTask *task);

void CardTask_StartFind(s32 port, u8 *buf, s32 readFound);

void CardTask_FindStep(CardTask *task);

void CardTask_StartSave(s32 port, u8 *buf);

void CardTask_SaveStep(CardTask *task);

void CardTask_SelectFile(s32 fileArg, s32 clear);

void CardTask_StartFormat(s32 port);

void CardTask_FormatStep(CardTask *task);

void CardTask_StubStep(CardTask *task);


/* A step nothing starts: gets the card's state, finds the task's entry and deletes it with
 * Card_DeleteDir. Result: CARD_OK, CARD_ERR_NO_CARD, CARD_ERR_UNFORMATTED, CARD_ERR_NO_FILE or
 * CARD_ERR_FAILED. */
// src: MH2 0x003E0370
void CardTask_DeleteSaveStep(CardTask *task) {
    switch (task->step) {
    case 0:
        switch (Card_GetInfo(task)) {
        case CARD_STATE_NONE:
            task->result = CARD_ERR_NO_CARD;
            break;
        case CARD_STATE_UNFORMATTED:
            task->result = CARD_ERR_UNFORMATTED;
            break;
        case CARD_STATE_SAME:
        case CARD_STATE_NEW:
            task->step++;
            break;
        }
        break;
    case 1:
        switch (Card_GetDirEntry(task)) {
        case CARD_ENTRY_FOUND:
            task->step++;
            break;
        case CARD_ENTRY_MISSING:
            task->step = 0;
            task->result = CARD_ERR_NO_FILE;
            break;
        case CARD_ENTRY_NO_CARD:
            task->step = 0;
            task->result = CARD_ERR_NO_CARD;
            break;
        case CARD_ENTRY_FAILED:
            task->step = 0;
            task->result = CARD_ERR_FAILED;
            break;
        }
        break;
    case 2:
        switch (Card_DeleteDir(task)) {
        case CARD_CALL_DONE:
            task->step = 0;
            task->result = CARD_OK;
            break;
        case CARD_CALL_FAILED:
            task->step = 0;
            task->result = CARD_ERR_FAILED;
            break;
        }
        break;
    }
    CardTask_EndIfDone(task);
}

void CardTask_DeleteDirStep(CardTask *task);

void CardTask_StartList(s32 port, char *dir, u8 *table);

void CardTask_ListStep(CardTask *task);

s32 CardTask_Result(void);

s32 Card_PortState(s32 i);

void Card_ClearChanged(void);


/* Nonzero when the card in port i changed. */
// src: MH2 0x003E0720
// src: MH1 0x00280D30
s32 Card_IsChanged(s32 i) {
    return gCardTask.changed & (1 << i);
}

s32 CardOp_SetFiles(s32 *data);

void Card_GetDate(void *dst);

void McDate_SetWeekday(McDateTime *date);

void CardOp_MakeIconSys(CardTask *task);

extern char gOldMhDirName[];
extern CardOp gCardOps_0;
extern CardOp gCardOps_1;
extern CardOp gCardOps_2;
extern CardOp gCardOps_3;
extern CardOp *gCardOps[12];
extern McDirEntry gCardFileAttr;
extern void (*gCardSteps[CARD_STEP_COUNT])(CardTask *t);
