// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > partner ai > danger_f1.c */
/* SINGLE.BIN, File 1: which characters count as in danger. Every frame Players_UpdateDanger looks at the eight players
   and sets each one's danger mark (inDanger: 1 in danger, 0 not); the partners' ad-lib chances (talking_f1.c) and
   goals read it.

   Games: File 1 only.
   Versions: Japanese. */
#include "partner_ai.h"
#include "partner_ai_talking.h"

/* Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus
   level, and sets its danger mark (inDanger, 1 or 0) from the rules for its character: by health level, by virus
   level, or by being poisoned or bleeding. Runs every frame of play (30 a second); you see its result when a partner
   rushes to help or calls out. The rules (gDangerRules) come in two sets per character: one for a person the player
   controls, one for a computer-controlled one (isNpc).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Players_UpdateDanger(void) {
    s32 i;
    DrawObjFull *p;
    DangerRule *rule;

    for (i = 0; i < PLAYER_COUNT; i++) {
        p = &gPlayers[i];
        /* Clear last frame's answers. unk1075 is the player's last ad-lib and unk1076 the one seen last frame: when
           they differ, put on the "new ad-lib" mark (unk1082) the partners answer. */
        p->unk1082 = 0;
        p->inDanger = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        /* Keep last frame's motion, health and virus levels, then read this frame's. */
        p->prevMotionKind = p->motionKind;
        p->prevHealthLevel = p->healthLevel;
        p->prevVirusLevel = p->virusLevel;
        p->healthLevel = Player_GetHealthLevel(i);
        p->virusLevel = Player_GetVirusLevel(i);
        /* Find this character's rule: 18 bytes per character, the first 9 for a person the player controls and the
           next 9 for a computer partner. Written this way so it rebuilds the original exactly; the game plays the
           same. Code note: the two parts are added in this order. */
        rule = (DangerRule *)((u8 *)gDangerRules + (p->isNpc * 9 + p->character * 18));
        /* In danger by health level, virus level, or (when the rule says) poisoned or bleeding. */
        if (rule->byHealthLevel[p->healthLevel]) {
            p->inDanger = 1;
        }
        if (rule->byVirusLevel[p->virusLevel]) {
            p->inDanger = 1;
        }
        if (((p->status & PARTNER_STATUS_ANTIDOTE) || (p->status & PARTNER_STATUS_HEMOSTAT)) && rule->whenHurt) {
            p->inDanger = 1;
        }
    }
}
