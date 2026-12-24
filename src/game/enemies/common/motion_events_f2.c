/* FILE 2 ONLY | game > enemies > common > motion_events_f2.c */
/* Animation events, File 2: for each enemy type, the function that plays the sounds and effects tied to frames of its
   animations. Enemy_RunMotionEvents runs the entry for an enemy's type; a type left out here has none.

   Games: File 2 only.
   Versions: Japanese. */
#include "enemy_motion_events_f2.h"
#include "enums/enemy_type.h"

EnemyMotionEvent D_00718320[66] = {
    [ENEMY_LICKER] = (EnemyMotionEvent)Licker_PlayMotionEvents,
    [ENEMY_ZOMBIE] = func_00664A90,
    [ENEMY_DOG] = (EnemyMotionEvent)Dog_PlayMotionEvents,
    [ENEMY_RAT] = Sound_PlayMotion66,
    [ENEMY_CROW] = (EnemyMotionEvent)Crow_PlayMotionEvents,
    [ENEMY_GIANT_BEE] = (EnemyMotionEvent)GiantBee_PlayMotionEventsF2,
    [ENEMY_GIANT_SPIDER] = (EnemyMotionEvent)GiantSpider_PlayMotionEvents,
    [12] = (EnemyMotionEvent)Enemy12_PlayMotionEvents,
    [13] = Enemy13_PlayMotionEvents,
    [16] = (EnemyMotionEvent)Enemy16_PlayMotionEvents,
    [18] = (EnemyMotionEvent)func_0065BE00,
    [ENEMY_QUEEN_LEECH] = (EnemyMotionEvent)dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate,
    [ENEMY_REGIS_LICKER] = (EnemyMotionEvent)dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate,
    [ENEMY_ALPHA_HUNTER] = (EnemyMotionEvent)AlphaHunter_PlayMotionEventsF2,
    [ENEMY_GAMMA_HUNTER] = GammaHunter_PlayMotionEvents,
    [ENEMY_G_MUTANT] = (EnemyMotionEvent)func_0065B730,
    [30] = (EnemyMotionEvent)Enemy30_PlayMotionEvents,
    [32] = (EnemyMotionEvent)Enemy32_PlayMotionEvents,
    [33] = (EnemyMotionEvent)MotionEvents_00697BA0,
    [34] = Enemy_PlayWaitMotionSounds,
    [35] = Enemy35_PlayMotionEvents,
    [ENEMY_SCISSORTAIL] = (EnemyMotionEvent)Enemy_PlayMotionSounds2,
    [41] = (EnemyMotionEvent)Enemy41_PlayMotionEvents,
    [ENEMY_THANATOS] = MotionEvents_006C5480,
    [44] = (EnemyMotionEvent)MotionEvents_007102B0,
    [45] = func_005DFD50,
    [48] = Enemy48_PlayMotionEvents,
    [49] = (EnemyMotionEvent)Enemy49_PlayMotionEvents,
    [ENEMY_TENTACLE_TIP] = func_005EA8B0,
    [ENEMY_SEVERED_ARMS] = SeveredArms_PlayMotionEvents,
    [64] = (EnemyMotionEvent)func_0065C450,
    [65] = (EnemyMotionEvent)Dog_PlayMotionEvents,
};
