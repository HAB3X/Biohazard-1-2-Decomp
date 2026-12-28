/* BOTH GAMES | include > lift_menu_seven_stops_f1_decls.h */
#ifndef LIFT_MENU_SEVEN_STOPS_F1_DECLS_H
#define LIFT_MENU_SEVEN_STOPS_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "world_state.h"

typedef struct {
    u16 room;           /* 0x00 */
    u16 zone;           /* 0x02 */
    u16 model;          /* 0x04 */
} LiftStop;

typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    s8 next;            /* 0x05: the step that step 2 goes to */
    u8 pad6[6];
    s16 cursor;         /* 0x0C: the cursor, and the frames the first message has been up */
    s16 count;          /* 0x0E: how many stops are offered (the cursor's last place is cancel) */
    s16 room;           /* 0x10: the room it started in; it ends when that changes */
    u8 pad12[0x60 - 0x12];
    s32 args[3];        /* 0x60 */
    u8 pad6C[0x74 - 0x6C];
    u8 stops[7];        /* 0x74: the offered entries of D_007082F0 */
    u8 pad7B[0x100 - 0x7B];
    u8 player;          /* 0x100 */
} Lift7MenuJob;

extern u8 gPlayers[];
extern u8 D_0048C019[];
extern u16 gOptionsRoom[];
extern LiftStop D_007082F0[7];
extern u8 D_23B360[8];
extern u8 gGamePlayerNo[];
extern u32 gMenuPadHeld[];
extern volatile u32 gMenuPadRepeat[];
extern s32 D_0048C020[];
extern char D_0070E0C0[];
extern u8 D_23B368[8];
extern s16 gForcedCameraTime[];
void Job_Clear(Job *j);
void close_status_menu(void);
void *Zone_FindKind1ById(u8 id);
void set_actor_xyz_and_clear_delta(DrawObjFull *o, Vec3 *pos);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void Camera_ForceRoomCamera(u8 n, u16 v);
void Room_ResetModelStyles(void);
void set_remapped_model_slot_style_word(u8 i, s32 v);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
char *get_interaction_prompt_string(s32 id);
void play_bank_sound_default(s32 id, s32 a);
int sprintf(char *, const char *, ...);
u32 strlen(const char *s);
void Prompt_DrawLines(char **lines, u16 color, u8 n, s32 x, s32 y);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Zone_RunKindCallback(void *proxy);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void Char_ClearTransientCommand(DrawObjFull *o);
void EvFlag_Set(u32 n);

/* Whether stop n of the lift is open: a flag of the players' (from 0x10 on). */
#define LIFT_FLAG(n) ((1 << ((n) & 0x1F)) & gWorldState.flags[(n) >> 5])
#endif
