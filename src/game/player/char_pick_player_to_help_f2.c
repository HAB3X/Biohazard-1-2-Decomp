// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_pick_player_to_help_f2.c */
/* Whom a character of File 2 helps. */

#include "common.h"
#include "char_pick_player_to_help_f2.h"

/* Finds the nearest player that lies hurt and that the character can help.
   File 2 only. */
HelpingCharacter *Char_PickPlayerToHelp(HelpingCharacter *o) {
    HelpingCharacter *p;

    if (D_4912C8[0] != 0) {
        return NULL;
    }
    if (o->type != 0) {
        return NULL;
    }
    if (o->motionKind == 0x16) {
        return NULL;
    }
    if (o->flags & 0x1E8) {
        return NULL;
    }
    switch (o->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        break;
    default:
        return NULL;
    }
    if (o->state & 0x30000) {
        return NULL;
    }
    if (o->flags & 0x400) {
        return NULL;
    }
    p = (HelpingCharacter *)func_0063A750((ActorD *)o, 3, 100.0f);
    if (p == NULL) {
        return NULL;
    }
    if (p->unkBE8 != 0) {
        return NULL;
    }
    switch (p->motionKind) {
    case 0:
    case 1:
    case 3:
    if (p->condition == 2 || (p->flags & 8)) {
        if (is_locally_controlled_actor(o) == 1 && (p->flags & 8)) {
            D_38AE0A[0]++;
            if (p->type == 0) {
                Log_EventRecordWithValues(9, (u16)(((p->chr & 0xF) << 12) | (p->data & 0xFFF)), 0);
            }
        }
        return p;
    }
        break;
    }
    return NULL;
}
