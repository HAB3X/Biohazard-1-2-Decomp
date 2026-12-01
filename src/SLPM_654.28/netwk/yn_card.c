/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/yn/yn_card.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define YnCard_GetSlot yn_mc_get_current
#define YnCard_MapError yn_mc_error_conv

#include "mh2/common.h"
#include "mh2/yn.h"

void CardTask_Begin(s32 mode);
void CardTask_Update(void);
void CardTask_StartPoll(void);
void CardTask_StartList(s32 a, char *b, u8 *c);
s32 CardTask_Result(void);

extern YnWork *gYnWork;
extern u8 gYnCardDirBuf[16384];

void YnCard_Reset(YnCardCheck *check);

s32 YnCard_CheckSlots(YnCardCheck *check);

s32 YnCard_CheckCurrentSlot(YnCardCheck *check);

void YnCard_SetSlot(YnCardCheck *check, u8 slot);


/* Returns the card slot set by YnCard_SetSlot. */
// src: MH2 0x00AC99F0
// src: MH1 0x0053AFD0
s32 YnCard_GetSlot(YnCardCheck *check) {
    return check->slot;
}

s32 YnCard_ListNetcnfDir(YnCardCheck *check);


/*
 * Maps the card task's error codes to yn's: 0 -> -1, -1 -> -2,
 * -256 -> -3, -255 -> -4, -254 -> -5, -253 -> -7, -252 -> -6, any
 * other -> -3.
 */
// src: MH2 0x00AC9AE0
// src: MH1 0x0053B1C0
s32 YnCard_MapError(s32 err) {
    switch (err) {
    case 0:
        return -1;
    case -1:
        return -2;
    case -256:
        return -3;
    case -255:
        return -4;
    case -254:
        return -5;
    case -253:
        return -7;
    case -252:
        return -6;
    default:
        return -3;
    }
}
