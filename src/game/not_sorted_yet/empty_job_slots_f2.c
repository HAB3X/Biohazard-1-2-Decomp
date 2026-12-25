/* FILE 2 ONLY | game > not sorted yet > empty_job_slots_f2.c */
/* File 2's job kinds that do almost nothing: they end the job at once, do nothing, or pass the job to the function its
   kind picks from a table. A job is a small piece of work a room script starts (for example "wait, then set a flag");
   it runs every frame until it ends. Each scenario has its own tables of job kinds (lists of functions picked by
   number).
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

/* Job kind 0 of the first player's list for room script op 0xD1 (the script command that starts a job by its kind;
   the list is D_006D67A0): it ends the job at once (Job_Clear), so this kind does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceA(Job *job) {
    Job_Clear(job);
}

/* Job kind 1 of the same list as Job_EndAtOnceA (the first player's jobs of room script op 0xD1): it ends the job at
   once, so this kind does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceB(Job *job) {
    Job_Clear(job);
}

/* The job kinds of the other players' list for room script op 0xD1 offline (D_006D67D0) that need no work: it ends
   the job at once, so those kinds do nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceC(Job *job) {
    Job_Clear(job);
}

/* Job kind 7 of End of the Road's job table (scenario 6; the table File 1 calls D_006D5CD0, here at 0x0074E350,
   which RoomJob_RunByKind runs): it ends the job at once, so this kind does nothing. (The name says "effect", but it
   is a room job like the others.)
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_EndAtOnce(Job *job) {
    Job_Clear(job);
}

/* The room job of Desperate Times (scenario 15; row 15 of the room-job table by scenario, D_006D66F0, here at
   0x00718750): every frame while a job lives, it runs the function for the job's kind from that scenario's job
   table (jtbl_0074EE20). What each kind does is in its own function.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ScenarioTask_RunTypeHandlerA(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* Job kind 7 of Underbelly's job table (scenario 10; D_00750AF0, which Job_DispatchB runs): it ends the job at once,
   so this kind does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceD(Job *job) {
    Job_Clear(job);
}

/* Job kind 9 of Underbelly's job table (scenario 10; D_00750AF0, which Job_DispatchB runs): it ends the job at once,
   so this kind does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_EndAtOnceE(Job *job) {
    Job_Clear(job);
}

/* The room job of the three Elimination scenarios (rows 27, 29 and 30 of the room-job table by scenario,
   D_006D66F0, here at 0x00718750): every frame while a job lives, it runs the function for the job's kind from their
   job table (jtbl_00750F80).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ScenarioTask_RunTypeHandlerB(Thing *t) {
    jtbl_00750F80[t->type](t);
}

/* Does nothing: the function of job kinds in Training Ground (scenario 20) that need no work (kind 0 of its first
   job table, D_00751090, and kinds 0 to 5 of the table for the other players offline, D_007510B0; Job_DispatchC
   runs both).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_DoNothing(void) {
}
