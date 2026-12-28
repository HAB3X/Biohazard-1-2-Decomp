// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_update_face_f1.c */
/* How a character's face moves each frame, in File 1. File 2's copy is char_update_face_f2.c. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "char_update_face_f1_decls.h"
#include "enums/actor_type.h"

/* Which list of faces fits a player's look (enum FaceList): the NPC's when it wears an NPC's model, the zombie form's
   in form 1, else its own.
   Games: File 1 only.
   Versions: Japanese. */
static inline u8 Char_FaceForm(DrawObjFull *o) {
    if (o->npcModel == 0) {
        if (o->form == 1) {
            return FACES_OWN_ZOMBIE;
        }
        return FACES_OWN;
    }
    return FACES_NPC_MODEL;
}

/* Whose rules o's face follows: its actor type, a player or an NPC. With the debug checks on (D_0023BB98) and no
   message up, a character counts as a player when its unkFAC is 0, 1, 3 or 4, and has no face (0xFF) otherwise.
   Games: File 1 only.
   Versions: Japanese. */
static inline u8 Char_FaceType(DrawObjFull *o) {
    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        switch (o->unkFAC) {
        case 0:
        case 1:
        case 3:
        case 4:
            return ACTOR_TYPE_PLAYER;
        }
        return 0xFF;
    }
    return o->type;
}

/* Moves a character's face for the frame: finds the face list that fits its look (its character, zombie form, or the
   NPC model it wears), moves Cindy's hanging bones (Char_UpdateHangingBones checks for her itself), turns the eyes and
   joins the face bones, so that the face moves with the head. The player sees the face and eyes move as the character
   looks about.
   When the game runs it: once a frame for each character in our room (Players_AfterUpdate and others).
   In: o, the character. Out: nothing. Hidden characters, those with no face (0xFF) and a player's own look in any
   costume but the first get nothing.
   Code note (match): the tests for 0xFF are switches in three places, and every way out goes to the one label at the
   end; as plain ifs 11 instructions differ, and with returns the function is seven longer. The list FACES_NPC_ZOMBIE is
   never asked for, but the original has it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (Char_FaceType(o)) {
        case ACTOR_TYPE_PLAYER:
            switch (Char_FaceForm(o)) {
            case FACES_OWN:
                Char_UpdateHangingBones(o);
                n = D_0023ABA0[o->character];
                if (n == 0xFF) {
                    goto out;
                }
                if (o->costume == 0) {
                    break;
                }
                goto out;
            case FACES_NPC_MODEL:
                n = D_006DB500[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            case FACES_OWN_ZOMBIE:
                Char_UpdateHangingBones(o);
                n = D_0023ABA8[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            case FACES_NPC_ZOMBIE:
                n = D_006DB5E0[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            }
            break;
        default:
            return;
        case ACTOR_TYPE_NPC:
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                switch (n) {
                case 0xFF:
                    goto out;
                }
            } else {
                n = D_006DB500[o->npcModel];
                if (n == 0xFF) {
                    goto out;
                }
            }
            break;
        }
        Face_UpdateEyes(o, n);
        Face_LinkBones(((Slot1468 *)o->model)->blockTable, D_006DB890[n], n);
    out:;
    }
}
