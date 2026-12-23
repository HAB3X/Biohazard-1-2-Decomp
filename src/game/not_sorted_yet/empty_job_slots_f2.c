/* FILE 2 ONLY | game > not sorted yet > empty_job_slots_f2.c */
/* File 2's job, effect-job and scenario-task slots that do almost nothing: they end the job at once, do nothing,
   or pass the task to the handler its type picks from a table. */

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

/* Ends this job at once. It is slot 0 of a job table that does nothing else.
   File 2 only. */
void Job_EndAtOnceA(Job *job) {
    Job_Clear(job);
}

/* Ends this job at once. It is slot 1 of a job table that does nothing else.
   File 2 only. */
void Job_EndAtOnceB(Job *job) {
    Job_Clear(job);
}

/* Ends this job at once. It fills most slots of a job table that has one real entry.
   File 2 only. */
void Job_EndAtOnceC(Job *job) {
    Job_Clear(job);
}

/* Ends this effect job at once. It is one slot of the effect job table and does nothing else.
   File 2 only. */
void EffectJob_EndAtOnce(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the task's type from a table (one of the scenario tasks).
   File 2 only. */
void ScenarioTask_RunTypeHandlerA(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* Ends this job at once. It is slot 7 of a job table.
   File 2 only. */
void Job_EndAtOnceD(Job *job) {
    Job_Clear(job);
}

/* Ends this job at once. It is slot 9 of a job table.
   File 2 only. */
void Job_EndAtOnceE(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the task's type from a second table (scenario tasks of types 27, 29 and 30).
   File 2 only. */
void ScenarioTask_RunTypeHandlerB(Thing *t) {
    jtbl_00750F80[t->type](t);
}

/* Does nothing: the handler of the job slots that need none.
   File 2 only. */
void Job_DoNothing(void) {
}
