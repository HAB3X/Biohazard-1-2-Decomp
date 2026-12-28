/* FILE 1 ONLY | include > files_background_f1.h */
#ifndef FILES_BACKGROUND_F1_H
#define FILES_BACKGROUND_F1_H

/* What the drawing of File 1's menu background uses. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "uiscreen.h"

/* A player's flags and the three counts that hold the sparks still, from D_00477974 on (one player to the next is a
   whole DrawObjFull). */
typedef struct {
    u32 flags;
    u8 pad4[0x12 - 4];
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[sizeof(DrawObjFull) - 0x18];
} SparkGatePlayer;

extern FilesBackground *gFilesBackground;
extern DrawObjFull gPlayers[];
extern SparkGatePlayer D_00477974[];
extern u8 gGamePlayerNo[];
extern u8 D_0048C00E[];             /* 0 while the virus picture is not drawn */
extern FileBgPart D_006FF7C0[];     /* the parts of the background's picture */
extern s32 D_00281DB4[];            /* 0: the picture is drawn at half height */
extern s32 D_00281DBC[];            /* the screen's width */
extern s32 D_00281DC0[];            /* and height */
extern s32 D_006FFAA4[9];           /* a closed tab (a FileBgSprite) */
extern s32 D_006FFAC8[9];           /* the open tab (a FileBgSprite) */
extern s16 D_0023B208[3];           /* where the tabs are */
extern u8 D_00723F9E[];             /* which tab is open */
extern s32 D_006FF840[4];           /* the colour of the parts round the health's stripes, by the health */
extern s32 D_006FF850[4];           /* and of the stripes */
extern FileBgSprite D_006FF8F0[7];  /* the seven parts of the health's stripes */
extern FileBgSprite D_006FF9F0[4];  /* a player's panel, what is drawn while no item is chosen, the
                                       frame round a cell, a row of the list of choices */
extern s32 D_006FFA80[36];          /* the frame round a row, first (a FileBgSprite) */
extern FileBgSprite D_006FFAEC;
extern FileBgSprite D_006FFB10;
extern FileBgSprite D_006FFB70[4];  /* the four parts of the virus picture */
extern s32 D_006FFC10[8];           /* the colour of its middle part, by the virus level */
extern s16 D_006FEBB0[][2];         /* where each player's panel is */
extern s16 D_006FED50[][2];         /* where each row of the list is */
extern s16 D_006FF150[][2];         /* the two columns of cells of each player */
extern s16 D_0023B210[4];           /* the rows of cells */
extern s16 D_0023B218;              /* where our own box is */
extern s16 D_0023B21A;
extern u8 gItemSelection[];
extern u8 gItemSelecting[];
extern u8 gItemChoice[];
extern u8 gItemRequestRow[];
extern u8 gBoxTargetRow[];
extern u8 gItemPagePart[];
extern u8 gItemPopupOpen[];
extern u8 gItemPopupKind[];
extern u8 gBoxPickEnded[];
extern u8 gItemMessageShown[];
extern u8 gMenuPlayerHealth[];      /* the health each player's stripes show */
extern u8 *gItemActionLists[];
extern f32 D_00239D30;              /* 2 pi */

f32 flSin(f32 x);
f32 flCos(f32 x);

#endif
