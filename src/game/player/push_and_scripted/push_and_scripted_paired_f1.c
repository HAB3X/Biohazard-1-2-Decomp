// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_paired_f1.c */
/* File 1's step for two characters moving as a pair: one has taken the other, who was down, with an arm over its
   shoulder (Char_ShoulderPartner, shoulder_partner.c, leads into it). The function is a draft: its C does not rebuild
   the original yet (NON_MATCHING), so the game still uses the original code.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_push_and_scripted_decls.h"
#include "player_push_and_scripted_f1_decls.h"
#include "push_and_scripted_paired_f1_decls.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* A computer partner's state byte at 0xFCF (npc.h names it state; what each value is has not been worked out). */
typedef struct {
    u8 pad00[0xFCF];
    s8 unkFCF;
} PartnerView;

