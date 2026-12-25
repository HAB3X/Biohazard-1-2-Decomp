/* FILE 2 ONLY | game > partner ai > danger_f2.c */
/* SINGLE.BIN, File 2: which characters count as in danger. Every frame Players_UpdateDanger looks at the eight players
   and sets two yes-or-no marks in each (f2_unk1094[0] and [1], 1 yes): whether the lead player is in danger as this
   character sees it, and whether this character itself is. Partner_RollObeyAdLib (talking_f2.c) and the partner's
   look step read them. File 1's twin is in danger_f1.c.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus
   level, and sets its two danger marks (1 yes, 0 no). Mark 0 (f2_unk1094[0]) is on when the lead player (player 0)
   is in danger, by the rules for the lead's character as seen by this one; mark 1 (f2_unk1094[1]) when this
   character itself is. A character is in danger by its health
   level, by its virus level, or by being poisoned or bleeding. Runs every frame of play (30 a second); you see its
   result when a partner obeys or ignores your ad-lib.
   Name: worked out from what it does.
   How the games differ: File 1 keeps one flag per player (inDanger) with rules by character and by computer control;
   File 2 has a table per pair of characters (gPlayerDangerRules) and one of each character's own (gOwnDangerRules).
   Games: File 2 only.
   Versions: Japanese. */
void Players_UpdateDanger(void) {
    s32 i;
    DrawObjFull *p;
    DrawObjFull *lead = gPlayers;
    DangerRule *rule;

    for (i = 0; i < PLAYER_COUNT; i++) {
        p = &gPlayers[i];
        /* Clear last frame's answers. unk1075 is the player's last ad-lib and unk1076 the one seen last frame: when
           they differ, put on the "new ad-lib" mark (unk1082) the partners answer. */
        p->unk1082 = 0;
        p->f2_unk1094[1] = 0;
        p->f2_unk1094[0] = 0;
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
        /* Find the rule for the lead's character as this one sees it: 72 bytes per seeing character, 9 per lead
           character. Written this way so it rebuilds the original exactly; the game plays the same. Code note: the
           two parts are added in this order. */
        rule = (DangerRule *)((u8 *)gPlayerDangerRules + (lead->character * 9 + p->character * 72));
        /* Flag 0: the lead player in danger, by the rule of the lead's character as this one sees it. */
        if (rule->byHealthLevel[lead->healthLevel] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (rule->byVirusLevel[lead->virusLevel] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (((lead->status & PARTNER_STATUS_ANTIDOTE) || (lead->status & PARTNER_STATUS_HEMOSTAT)) &&
            rule->whenHurt != 0) {
            p->f2_unk1094[0] = 1;
        }
        /* Flag 1: this character in danger, by its own rule. */
        rule = &gOwnDangerRules[p->character];
        if (rule->byHealthLevel[p->healthLevel] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (rule->byVirusLevel[p->virusLevel] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (((p->status & PARTNER_STATUS_ANTIDOTE) || (p->status & PARTNER_STATUS_HEMOSTAT)) && rule->whenHurt != 0) {
            p->f2_unk1094[1] = 1;
        }
    }
}
