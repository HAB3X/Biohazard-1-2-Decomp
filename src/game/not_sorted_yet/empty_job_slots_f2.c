/* FILE 2 ONLY | game > not sorted yet > empty_job_slots_f2.c */
/* File 2's job kinds and task rows that do almost nothing: they end the job at once, do nothing, or pass the task to
   the function its type picks from a table.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"

extern void (*jtbl_0074EE20[])(Thing *t);
extern void (*jtbl_00750F80[])(Thing *t);

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is kind 0 of the job table D_006D67A0
   (the first player's jobs that room script op 0xD1 starts, Scr_SetupEvent).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceA(Job *job) {
    Job_Clear(job);
}

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is kind 1 of the job table D_006D67A0
   (the first player's jobs that room script op 0xD1 starts, Scr_SetupEvent).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceB(Job *job) {
    Job_Clear(job);
}

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is most kinds of the job table D_006D67D0
   (the other players' jobs that room script op 0xD1 starts offline).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceC(Job *job) {
    Job_Clear(job);
}

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is kind 7 of the effect job table at
   0x0074E350.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_EndAtOnce(Job *job) {
    Job_Clear(job);
}

/* Runs the function for the task's type from jtbl_0074EE20. It is row 15 of the task table at 0x00718750, run
   every frame while the task lives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ScenarioTask_RunTypeHandlerA(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is kind 7 of the job table D_00750AF0,
   which Job_DispatchB runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceD(Job *job) {
    Job_Clear(job);
}

/* Ends the job at once (Job_Clear), so a job of this kind does nothing. It is kind 9 of the job table D_00750AF0,
   which Job_DispatchB runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceE(Job *job) {
    Job_Clear(job);
}

/* Runs the function for the task's type from jtbl_00750F80. It is rows 27, 29 and 30 of the task table at
   0x00718750, run every frame while the task lives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ScenarioTask_RunTypeHandlerB(Thing *t) {
    jtbl_00750F80[t->type](t);
}

/* Does nothing: the function of job kinds that need none (kind 0 of D_00751090 and kinds 0 to 5 of D_007510B0, which
   Job_DispatchC runs).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_DoNothing(void) {
}
