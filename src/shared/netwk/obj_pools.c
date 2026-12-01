/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/obj_pools.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */

#include "mh2/common.h"
#include "mh2/sprite.h"
#include "mh2/chat_log.h"
#include "mh2/quest.h"
#include "mh2/player.h"
#include "mh2/em.h"
#include "mh2/scene.h"
#include "mh2/syssettings.h"
#include "mh2/objhead.h"
#include "mh2/objattach.h"
#include "mh2/obj.h"
#include "mh2/window.h"
#include "mh2/render_state.h"
#include "mh2/area.h"
#include "mh2/hud.h"
#include "mh2/adx.h"
#include "mh2/sound.h"
#include "mh2/bgm.h"
#include "mh2/sprite_queue.h"
#include "mh2/lobby_state.h"
#include "mh2/area_draw.h"
#include "mh2/kbd.h"
#include "mh2/save.h"
#include "mh2/text.h"
#include "mh2/village_cond.h"
#include "mh2/libc.h"

#define OBJ_POOL_SIZE       128     /* gObjPool's objects */
#define OBJ_ATTACH_POOL_SIZE 64     /* gObjAttachPool's */
#define OBJ_BUF_BLOCKS      256     /* gObjBufBlocks' blocks */
#define OBJ_BUF_BLOCK_SHIFT 9       /* of 512 bytes */
extern u8 gObjBufUsed[OBJ_BUF_BLOCKS];
extern u8 *gObjBufBlocks;
extern Obj **gObjFreeList;
extern s32 gObjFreeCount;
extern Obj gObjPool[OBJ_POOL_SIZE];
extern Obj *gObjList;
extern ObjAttach **gObjAttachFreeList;
extern s32 gObjAttachFreeCount;
extern ObjAttach gObjAttachPool[OBJ_ATTACH_POOL_SIZE];

extern ObjAttach gObjAttachPoolLast;
extern ObjAttach *gObjAttachList;
extern Em gEms[];

void Obj_InitAll(void);


/* Frees the objects of the three pools that are not marked to keep. */
// src: MH2 0x00363D50
void Obj_FreeAll(void) {
    Obj_FreeUnkept();
    StageObj_FreeUnkept();
    ObjAttach_FreeUnkept();
}

s32 ObjBuf_FindFree(s32 n);

u8 *ObjBuf_GetBlock(s32 blk);

void ObjBuf_MarkUsed(s32 start, s32 n);

void ObjBuf_MarkFree(s32 start, s32 n);

void Obj_InitPool(void);

void Obj_FreeUnkept(void);

Obj *Obj_Alloc(s32 n);

void Obj_Free(Obj *obj);

void Obj_UpdateAll(void);

void Obj_DrawAll(void);

void ObjAttach_InitPool(void);

void ObjAttach_FreeUnkept(void);

void ObjAttach_Reset(ObjAttach *att);

ObjAttach *ObjAttach_Alloc(s32 n);

void ObjAttach_Free(ObjAttach *att);

void ObjAttach_UpdateAll(void);

void ObjAttach_DrawAll(void);

