/* BOTH GAMES | include > gamedecl.h */
#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "uiscreen.h"
#include "common.h"
#include "boot_info.h"
#include "model.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 kOneTenth;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 kTwoPi;   /* 2 pi */
extern Vec3 gGuardAheadDir;   /* (0, 0, 1): straight ahead, turned to the hitter's heading by Char_GuardBlockFrontHit */
extern f32 kEpsilon;   /* how close to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
#ifdef D_0023AE88_IS_ARRAY
extern s32 D_0023AE88[];    /* match: the original reads it here by its full address */
#else
extern s32 D_0023AE88;
#endif
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 gMsgQueueWritePos;   /* a queue's read and write positions */
extern s16 gMsgQueueReadPos;
extern s16 gFreeZoneCount;   /* how many */
extern s16 gPushEntryCount;   /* how many */
extern s16 gFreeShotCount;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 gFreeEffectPartCount;   /* effect parts free */
extern s16 gFreeEffectCount;   /* free */
extern s16 gEffectListCounts[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 gHitTargetCount;
extern s32 gObjectTriCount;   /* the objects' triangles in use */
extern s32 gNavNodeCount;   /* nodes */
extern s8 gGridHasFloors;   /* (the objects' grid has floors) */
extern s8 gRoomObjectsPlaced;   /* objects placed */
extern s8 gRoomObjectCount;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 gCameraPos[3];   /* the camera */
extern u8 gOptionsVramKind[];    /* what the menus have set the video memory up for (1: the item menu) */
extern u8 gOptionsHalfRate[];
extern u16 gOptionsScenario[];   /* the scenario */
extern u32 D_0048FFF4[];   /* the global event flags */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 gItemCursor[0x10];
extern s32 gShownEffectMask[];
extern u8 D_00476DC5[];   /* per player */
extern s32 gScriptGlobalMask[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in gWorldState) how many of ids are set */
extern u8 gRoomVariant[];
extern u16 gRoomState[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 gEnemyGroupsOn[];
extern u8 gEventFlagOwners[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 gGamePlayerNo[];   /* our player number */
extern u8 gMapOpenPlayer[];
extern u8 gGameTimeF[];   /* counts frames */
extern u8 gGameDifficulty[];   /* the difficulty */
extern u8 gSharedMotionSet[];
extern u8 gPlayerMotionSet[];
extern u8 D_004BBA40[];
extern u8 gEffectMasks[];   /* per effect: its mask */
extern u32 gVirusMax[];   /* per character: the virus count that is 100% */
extern f32 gCharacterScales[][3];   /* per character: its size */
extern s32 gObjectTriList[];   /* the objects' triangles */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 gItemTypeById[600];
extern u32 gTimerRunningBits[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 gEnemySetsDead[];

/* Functions, by address. */
s32 flFileRead(const char *name, void *buf, s32 size);
f32 flConvertStoR(u32 a);
f32 flArcTan2(f32 y, f32 x);
f32 flCos(f32 x);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
void flReloadTexture(s32 n, u32 *tex);
s32 read_room_file(const char *name, void *buf);
void stop_three_stream_channels(void);
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
u16 random_number(s32 n);
void set_blend_mode(s32 a, s32 b);
void Session_End(void);
s32 is_session_up(void);
void route_session_op_two_zero_args(u8 player);
void announce_own_player_left_room(s32 player);
s32 test_first_room_owner_by_session_mode(s32 player);
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
void select_font6_reset_text_workspace(void);
void clear_message_queue(void);
s32 disabled_feature_query_zero(s32 flag);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void stop_pad0_vibration(void);
void start_pad0_vibration(s32 arg);
s32 LevelFade_FromColour(s16 frames, u32 color);
void Backdrop_Init(u32 color);
void Backdrop_UpdateColour(void);
void AreaFade_Start(s32 a);
void release_assets_by_key_range(s32 first, s32 n);
void load_single_player_script(void);
void load_scenario_dm_event_file(s32 mode);
void decode_npc_set_file_to_spawns(void);
void Mtx_RotAngles();
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 Math_SafeSqrt(f32 x);   /* square root */
void MessageScreen_Start(void);
void MessageScreen_StartForMessage(void);
void Camera_SetDefaults(void);
void Camera_SendToRenderer(void);
void Players_PoseSkeletons(void);
void Npcs_PoseSkeletons(void);
void Enemies_PoseSkeletons(void);
void Movie_SetFullScreenVram(void);
void Log_EventRecordWithValues();
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void Actor_StartDoorModelProgram(void *actor, u8 model);
s32 Map_IsLevelShown(s32 n);
void RoomCounter_Decrease(u8 room, u8 bit, s32 value);
s32 Task_Free(void *t);
void func_005437C0(void);
void *create_callback_task(void *owner, void *fn);
void run_four_active_large_callbacks(void);
void Grid_ConstrainMove(f32 *to, f32 *from, f32 *out);
void ItemActor_ResetPool(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 ItemSlot_GetWeapon(u8 item);
void Job_Unhook(s32 i);
void RoomCamera_UpdateOverride(void);
void RoomCam_ChooseAndUpdate(void);
void MsgCam_UpdateKeys(void);
void Room_UpdateDoorsAndSwitches(void);
void Attacks_UpdateInProgress(void);
void Effect_SpawnGlint(f32 *pos, s16 *wait);
void Msg_TickCue(void);
void ItemMenu_CloseStatus(void);
void GamePhase_Playing(void);
f32 Coll_GetFloorSubKind(const f32 *p, u8 *sub, s32 want);
s32 Coll_SweepSphereContacts(f32 *from, f32 *to, f32 *n, f32 r, f32 *push, f32 *q,
        u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void Nav_ResetNodes(void);   /* (game/rooms/rooms.c) clears the nodes */
void Player_ForceDead(s32 a);
void Players_Update(void);
void Players_AfterUpdate(void);
#ifdef ROOM_ACTOR_ID_IS_INT
void Room_RegisterActor(u8 type, s32 id);     /* match: the id goes unextended */
#else
void Room_RegisterActor(u8 type, s16 id);
#endif
void Mark_SendChanges(void);
void clear_room_queue_counts(void);
void invalidate_registry_owner(u8 player);
void Npcs_RunFrame(void);
void Actors_UpdateInOurRoom(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void Grid_LoadPlacements(void);
void Grid_BuildGrid(void);
void Grid_BuildBlockedGrid(void);
void Grid_MoveChar(s8 now, s8 prev);
s8 Grid_AtCell(s8 x, s8 z);
f32 Grid_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void Switch_RestFromZone(u8 n);
void Talk_Update(void);
void TimerRunningBit_Switch(s32 n, s32 on);
void Enemy_EmptyPool(void);
void Placement_LoadEnemyList(void);
void Placement_CreateRoomEnemies(void);
void Enemy_UpdateAll(void);
void Rel_UpdateAll(void);
void MenuPage_SetShown(s32 a);
void load_door_records(void);
void load_item_message_files(s32 a);
s32 func_006AC490(void);
void gameplay_ui_update_dispatch(void);
void show_virus_meter(void);
void Menu_Open();
void Ingame_StartDrawing(void);
void Effect_UpdateAll(void);
s32 flFileLength(const char *name);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
s32 Archive_ReadFile(const char *name, void *buf, s32 flags, s32 unused);
s32 is_session_offline(void);
void Scenario_LoadScript(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif
