/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Quest_TeardownNet CCnNetMsg_CnWrite
#define Anim_LoadPlayer tmplCCnNetMsg_CnClear
#define Anim_SetupPlayer CngNet_MSG_Clear
#define Load_PlayerAnim CngNet_MSG_Init

#include "mh2/common.h"
#include "mh2/syssettings.h"
#include "mh2/quest.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/pad.h"
#include "mh2/stageobj.h"
#include "mh2/model.h"
#include "mh2/syssave.h"
#include "mh2/save.h"
#include "mh2/task.h"
#include "mh2/area.h"
#include "mh2/qsync.h"
#include "mh2/render_state.h"
#include "mh2/area_draw.h"
#include "mh2/bgm.h"
#include "mh2/obj.h"
#include "mh2/place_rules.h"
#include "mh2/camera.h"
#include "mh2/capsule.h"
#include "mh2/hud.h"
#include "mh2/light.h"
#include "mh2/movie.h"
#include "mh2/plsel.h"
#include "mh2/prim.h"
#include "mh2/qnet.h"
#include "mh2/sound.h"
#include "mh2/stream.h"
#include "mh2/texture.h"
#include "mh2/village_cond.h"
#include "mh2/draw_helpers.h"
#include "mh2/draw_slots.h"
#include "mh2/file_load.h"
#include "mh2/font.h"
#include "mh2/frame.h"
#include "mh2/game_util.h"
#include "mh2/gm_load.h"
#include "mh2/main.h"
#include "mh2/mem_util.h"
#include "mh2/menu_util.h"
#include "mh2/packet_mode.h"
#include "mh2/rand.h"
#include "mh2/sprite_queue.h"
#include "mh2/vibration.h"
#include "mh2/screen_fade.h"
#include "mh2/libkernl.h"
#include "mh2/tex_files.h"

void * memset(void *p, s32 c, u32 n);
extern u8 gLightSets;
extern u16 gNextQuestId;
extern s8 gGalleryTitle[];
extern u8 gPadReplay;
extern u8 *gLoadBuf;

extern s32 gAreaTexFiles[];
extern s32 gOnlineVillageTexFiles[2];
extern s32 gArea84TexFiles[2];
extern s32 gCommonModelTexFiles[];
Model *Model_SetupWithPack(s16 idx, s32 a, s32 slot, s32 tex, s32 b, s32 c);
extern u8 gSoundLoading;
extern s32 D_005B1DB8;
extern s32 D_005B1DC0;
extern u16 gFrameTick;
char *strcpy(char *dst, char *src);

typedef struct SprDesc {
    s32 tex;                    /* 0x00 */
    f32 pos[3];                 /* 0x04 */
    f32 size[2];                /* 0x10 */
    f32 scale[2];               /* 0x18 */
    f32 uv[4];                  /* 0x20 */
    f32 alpha;                  /* 0x30 */
    s32 unk34;                  /* 0x34 */
    s32 flags;                  /* 0x38 */
    u32 color;                  /* 0x3C */
    f32 rot[3];                 /* 0x40 */
} SprDesc;
extern struct SprDef;
extern u8 gPlayerSys[];
s32 sprintf(char *dst, char *fmt, ...);

void Plsel_ApplyStageEquip(Player *p, s32 i);
void Text_SetColor(s16 color);
s32 Str_Length(char *s);
void Text_Printf(char *fmt, ...);
void Text_DrawAllPages(void);
extern u8 gCameraPreset;
extern s16 gAreaSeBanks[];
extern struct SndFile;
s32 Sound_LoadBank(struct SndFile *f, u32 slot);
s32 Sound_LoadStaged(struct SndFile *f, u8 *out, u32 slot);
extern u8 gScreenCaptureOk;
extern u32 *gReadBuf;
void FreeList_InitAll(void);

extern u8 gGmSubLoaded;

void Scene_QuestTask(u8 *task);

void Scene_EnterField(void);

void Scene_StartQuest(void);

void Scene_StartQuestPlay(void);

void Scene_LoadQuestSounds(void);

void Scene_StartField(void);

void Scene_EnterArea(void);

void Scene_QuestStartTask(void);

void Scene_UpdateQuest(void);

void Scene_ResultFade(void);

void Scene_Idle(void);

void Scene_QuestFrameTick(void);

s32 Scene_FieldFrame(void);

void PlayTime_Tick(void);

s32 Scene_RequestPause(s32 mode);

s32 Game_PauseState(void);

s32 Quest_Teardown(s32 unused);

void Quest_TeardownNet(void);

void Scene_Opening(void);

void Scene_ResetAll(void);

void Hud_Start(void);

void Quest_Setup(void);

void Player_SetupQuest(s32 idx);

void Quest_LoadCommonModels(void);

void Quest_SetupStub(void);

void Quest_SpawnMonsters(s32 mode);

void Quest_InitPlayers(void);

void Area_ResetStub(void);

void Light_Reset(void);

void Pad_ResetInput(void);

void Area_Load(s32 area);

void Anim_LoadCommon(s32 set);


/* Loads and sets up player idx's animations for a weapon type. */
// src: MH2 0x00328920
void Anim_LoadPlayer(s32 idx, s32 weaponType) {
    Load_PlayerAnim(idx, weaponType);
    Anim_SetupPlayer(idx);
}

void Anim_LoadEm(s32 idx, s32 kind);

void Anim_LoadEmSlot(s32 slot, s32 set, s32 idx);

