/* BOTH GAMES | include > game_player_push_and_scripted_decls.h */
#ifndef GAME_PLAYER_PUSH_AND_SCRIPTED_DECLS_H
#define GAME_PLAYER_PUSH_AND_SCRIPTED_DECLS_H

#include "common.h"

extern f32 D_00239DDC;
extern u8 D_0023AC58;
extern u8 D_006DC128[];
extern u8 D_006DC138[];
extern u8 D_006DC170[];
extern u8 D_006DC188[];
extern u8 D_006DC190[];
extern u8 D_006DC198[];
extern u8 D_006DC1A0[];
extern u8 D_006DC1C8[];
extern u8 D_006DC270[];
extern u8 D_006DC3C0[];
u8 count_other_actors_in_motion_8(DrawObjFull *o);
s32 end_step_four_when_input_bit_10_clear(DrawObjFull *o);
s32 exit_phases_4_5_by_virus_gauge(DrawObjFull *o);
s32 step_held_release_to_five_or_action_2f(DrawObjFull *o);
void TimedText_ShowMode2For60(s32 id);
extern u8 D_006DC130[];
extern u8 D_006DC3B0[];
extern u8 D_006DC3B8[];
extern u8 D_006DC220[];
extern u8 D_006DC378[];
extern u8 D_006DC388[];
extern u8 D_006DC368[];
extern u8 D_006DC360[];
extern u8 D_006DC370[];
extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
extern u8 D_006DC118[];
extern u8 D_006DC1F0[];
extern u8 D_006DC200[];
extern u8 D_006DC120[];
extern u8 D_006DC140[];
extern u8 D_006DC1D0[];
extern u8 D_006DC110[];
extern f32 D_006E78F4[][4];
extern u8 D_0023AC48;
extern u8 D_0023AC50;
extern u8 D_006DC4D0[];
extern u8 D_006DC4B0[];
extern u8 D_006DC440[];
extern u8 D_006DC448[];
extern u8 D_006DC450[];
extern u8 D_006DC410[];
extern u8 D_006DC418[];
extern u8 D_006DC428[];
extern u8 D_006DC430[];
extern u8 D_006DC148[];
extern u8 D_006DC150[];
void Actor_QueueDoorReaction(DrawObjFull *o);
void Door_EndInteractionAdapter(void *o);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
void Job_SendKind3ToStep7(void *o);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
void Player_StartZModelTask(DrawObjFull *o, u8 a, s32 b);
void Switch_SetUpFromZone(s32 unused, u8 n);
extern u8 D_006DC2D8[];
extern u8 D_006DC480[];
extern u8 D_006DC488[];
extern u8 D_006DC490[];
extern u8 D_006DC4E0[];
extern u8 D_006DC4E8[];
extern u8 D_006DC4F0[];

#endif
