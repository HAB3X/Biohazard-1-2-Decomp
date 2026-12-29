// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > messages > msg_reserve_characters_f2.c */
/* Which characters a message of File 2 uses. */

#include "common.h"
#include "msg_reserve_characters_f2.h"

/* Whether a character is taken: 0xFF, or in one of the two lists.
   File 2 only. */
static s32 Msg_IsCharacterReserved(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < gMsgNamedCount; i++) {
        if (gMsgNamedCharacters[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < gMsgTakenCount; i++) {
        if (gMsgTakenCharacters[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* Notes that a character is taken.
   File 2 only. */
static void Msg_AddReservedCharacter(s8 v) {
    gMsgTakenCharacters[gMsgTakenCount] = v;
    gMsgTakenCount++;
}

/* Finds a free place for each character a message needs: first those it names, then the ones it leaves open, from
   those nobody has taken.
   File 2 only. */
void Msg_ReserveCharacters(void) {
    s8 ids[32];
    s32 i;
    s32 used;
    s32 kinds;
    s32 placed;
    s8 n;
    s32 k;
    MessageCue *e;
    MessagePlayer *o;

    for (i = 0, used = 0, kinds = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    n = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[n] = e->param;
            n++;
        }
    }
    Msg_SetCharacterLists(ids, n);
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                o = (MessagePlayer *)Msg_FindFreeCharacter();
                o->character = e->param;
                configure_scene_actor(o, (MessagePlace *)&((MsgWork *)&gMsgWork)->sets[i], e->flag ^ 1);
                Msg_AddReservedCharacter(o->character);
                used++;
                break;
            case 3:
                if (e->param == 0) {
                    if (gMsgWork.owner == 0) {
                        for (k = 0; k < gMsgWork.n; k++) {
                            if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
                                o = (MessagePlayer *)Msg_FindFreeCharacter();
                                o->character = gMsgWork.chr[k];
                                Msg_AddReservedCharacter(o->character);
                                configure_scene_actor(o, (MessagePlace *)&((MsgWork *)&gMsgWork)->sets[i], e->flag ^ 1);
                                placed = 1;
                                used++;
                                break;
                            }
                        }
                    } else if (Msg_IsCharacterReserved(gMsgWork.chr[gMsgWork.owner - 1]) == 0) {
                        o = (MessagePlayer *)Msg_FindFreeCharacter();
                        o->character = gMsgWork.chr[gMsgWork.owner - 1];
                        Msg_AddReservedCharacter(o->character);
                        configure_scene_actor(o, (MessagePlace *)&((MsgWork *)&gMsgWork)->sets[i], e->flag ^ 1);
                        placed = 1;
                        used++;
                    } else {
                        for (k = 0; k < gMsgWork.n; k++) {
                            if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
                                o = (MessagePlayer *)Msg_FindFreeCharacter();
                                o->character = gMsgWork.chr[k];
                                Msg_AddReservedCharacter(o->character);
                                configure_scene_actor(o, (MessagePlace *)&((MsgWork *)&gMsgWork)->sets[i], e->flag ^ 1);
                                placed = 1;
                                used++;
                                break;
                            }
                        }
                    }
                } else if (gMsgWork.n - (used + 1) >= 0 && placed != 0) {
                    for (k = 0; k < gMsgWork.n; k++) {
                        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
                            o = (MessagePlayer *)Msg_FindFreeCharacter();
                            o->character = gMsgWork.chr[k];
                            Msg_AddReservedCharacter(o->character);
                            configure_scene_actor(o, (MessagePlace *)&((MsgWork *)&gMsgWork)->sets[i], e->flag ^ 1);
                            placed = 1;
                            used++;
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
}
