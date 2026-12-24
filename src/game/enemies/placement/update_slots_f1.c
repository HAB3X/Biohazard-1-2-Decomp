/* FILE 1 ONLY | game > enemies > placement > update_slots_f1.c */
/* Putting enemies into a room, File 1: which function runs each enemy type every frame. The first table gives, for each
   enemy type, a place in the second; the second holds the functions. A type not listed uses place 0, the do-nothing
   enemy.

   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"
#include "enums/enemy_type.h"
#include "enemy_room_update.h"

s16 D_006D7040[62] = {
    [ENEMY_LICKER] = 1,
    [ENEMY_ZOMBIE] = 2,
    [ENEMY_DOG] = 3,
    [ENEMY_RAT] = 4,
    [ENEMY_CROW] = 5,
    [ENEMY_GIANT_BEE] = 6,
    [ENEMY_GIANT_SPIDER] = 7,
    [ENEMY_GIANT_MOTH] = 8,
    [ENEMY_CATERPILLAR] = 9,
    [ENEMY_CROWD] = 10,
    [ENEMY_QUEEN_LEECH] = 11,
    [ENEMY_REGIS_LICKER] = 12,
    [ENEMY_ALPHA_HUNTER] = 13,
    [ENEMY_GAMMA_HUNTER] = 14,
    [ENEMY_NEPTUNE] = 15,
    [ENEMY_LEECHMAN] = 16,
    [ENEMY_G_MUTANT] = 17,
    [30] = 18,
    [ENEMY_SCISSORTAIL] = 19,
    [ENEMY_LOW_DETAIL_ZOMBIE] = 20,
    [ENEMY_COCOON] = 21,
    [ENEMY_THANATOS] = 22,
    [52] = 23,
    [ENEMY_TENTACLE_TIP] = 24,
    [ENEMY_RUSTED_RODS] = 25,
    [58] = 26,
    [ENEMY_SEVERED_ARMS] = 27,
    [60] = 28,
    [ENEMY_TYPEWRITER] = 29,
};

EnemyStep D_006D7110[30] = {
    /* Default */               start_motion_0x64_then_advance,
    /* Licker */                dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate,
    /* Zombie */                Zombie_Update,
    /* Dog */                   Dog_Update,
    /* Rat */                   Enemy_RunActionByParity,
    /* Crow */                  Crow_Update,
    /* Giant bee */             GiantBee_Update,
    /* Giant spider */          GiantSpider_Update,
    /* Giant moth */            Moth_Update,
    /* Caterpillar */           Caterpillar_Update,
    /* Crowd */                 Crowd_Update,
    /* Queen leech */           QueenLeech_Update,
    /* Regis licker */          RegisLicker_Update,
    /* Alpha hunter */          AlphaHunter_Update,
    /* Gamma hunter */          GammaHunter_Update,
    /* Neptune */               Neptune_Update,
    /* Leechman */              Leechman_Update,
    /* G mutant */              func_00655B10,
    /* Type 30 */               Enemy30_Update,
    /* Scissortail */           Scissortail_Update,
    /* Low detail zombie */     LowZombie_UpdateCrowd,
    /* Cocoon */                (EnemyStep)Cocoon_Update,
    /* Thanatos */              Thanatos_Update,
    /* Sliding model */         SlidingModel_Run,
    /* Tentacle tip */          TentacleTip_Update,
    /* Rusted rods */           RustedRods_Update,
    /* Type 58 */               Enemy58_Update,
    /* Severed arms */          SeveredArms_Update,
    /* Type 60 */               Enemy60_Update,
    /* Typewriter */            StaticProp_InitZoneAndQueue,
};
