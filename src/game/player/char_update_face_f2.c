// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_update_face_f2.c */
/* How File 2 moves a character's face each frame. */

#include "common.h"
#include "char_update_face_f2.h"
#include "enums/actor_type.h"
#include "enums/character.h"

/* The face table that says "no face". */
#define FACE_NONE 0xFF

/* Which look picks the face: 0 the character's own, 1 the NPC model's, others none. With the debug checks on and no
   message playing, it goes by where the online game has the character instead.
   File 2 only. */
static inline u8 Face_GetType(Character *o) {
    if (D_0024ADA8 == 1 && gGame.msgPlaying == 0) {
        switch (o->unkFAC) {
        case 0:
        case 1:
        case 3:
        case 4:
            return ACTOR_TYPE_PLAYER;
        }
        return FACE_NONE;
    }
    return o->type;
}

/* Which face table goes with the look: 1 for an NPC's model, 3 for the second form (zombie), 0 for the usual one.
   File 2 only. */
static inline u8 Face_GetForm(Character *o) {
    if (o->npcModel == 0) {
        if (o->form == 1) {
            return 3;
        }
        return 0;
    }
    return 1;
}

/* Moves the face of a character for this frame: finds the face that goes with its look, moves its eyes and joins the
   face to the head's bones. Cindy in her first costume, and NPC model 0xCF, first have the parts that hang from two
   of their bones moved. A hidden character, or a look with no face, gets nothing.
   Games: File 2 only.
   Versions: Japanese. */
void Char_UpdateFace(Character *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        /* match: every "no face" goes to one shared end, and the case for other looks sits in the middle. With plain
           returns the end is copied at each one (7 instructions more); with that case last, 63 differ. */
        switch (Face_GetType(o)) {
        case ACTOR_TYPE_PLAYER:
            switch (Face_GetForm(o)) {
            case 0:
                if (o->character == CHARACTER_CINDY && o->costume == 0) {
                    Char_PlaceFourHangingEnds((ActorF2 *)o);
                }
                n = D_0023ABA0[o->character];
                if (n != FACE_NONE && o->costume == 0) {
                    break;
                }
                goto end;
            case 1:
                if (o->character == 0xCF) {
                    Char_PlaceFourHangingEnds((ActorF2 *)o);
                }
                n = D_006DB500[o->character];
                if (n != FACE_NONE) {
                    break;
                }
                goto end;
            case 3:
                if (o->character == CHARACTER_CINDY && o->costume == 0) {
                    Char_PlaceFourHangingEnds((ActorF2 *)o);
                }
                n = D_0023ABA8[o->character];
                if (n != FACE_NONE) {
                    break;
                }
                goto end;
            case 4: /* Face_GetForm never answers this */
                if (o->character == 0xCF) {
                    Char_PlaceFourHangingEnds((ActorF2 *)o);
                }
                n = D_006DB5E0[o->character];
                if (n != FACE_NONE) {
                    break;
                }
                goto end;
            }
            break;
        default:
            return;
        case ACTOR_TYPE_NPC:
            if (o->npcModel == 0xCF) {
                Char_PlaceFourHangingEnds((ActorF2 *)o);
            }
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                if (n != FACE_NONE) {
                    break;
                }
                goto end;
            }
            n = D_006DB500[o->npcModel];
            if (n != FACE_NONE) {
                break;
            }
            goto end;
        }
        Face_UpdateEyes(o, n);
        Face_LinkBones(((BonesOfModel *)o->model)->bones, D_0071D5E0[n], n);
    }
end:;
}
