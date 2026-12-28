// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_update_face_f2.c */
/* How File 2 moves a character's face. */

#include "common.h"
#include "char_update_face_f2.h"

/* How the face is moved: 0 by the character, 1 by the model, others not at all.
   File 2 only. */
static inline u8 Face_GetType(FaceOwner *o) {
    if (D_0024ADA8 == 1 && ((s8 *)D_004912C0)[8] == 0) {
        switch (o->state) {
        case 0:
        case 1:
        case 3:
        case 4:
            return 0;
        }
        return 0xFF;
    }
    return o->faceType;
}

/* Which row of faces goes with the model: 1 with a model of its own, 3 in the second form, 0 otherwise.
   File 2 only. */
static inline u8 Face_GetForm(FaceOwner *o) {
    if (o->npcModel == 0) {
        if (o->form == 1) {
            return 3;
        }
        return 0;
    }
    return 1;
}

/* Moves the face of a character: finds the face that goes with its model, moves its eyes and links its bones. Some
   have hair or cloth that is moved first.
   File 2 only. */
void Char_UpdateFace(FaceOwner *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (Face_GetType(o)) {
        case 0:
            switch (Face_GetForm(o)) {
            case 0:
                if (o->character == 7 && o->costume == 0) {
                    func_005F7600(o);
                }
                n = D_0023ABA0[o->character];
                if (n != 0xFF && o->costume == 0) {
                    break;
                }
                goto end;
            case 1:
                if (o->character == 0xCF) {
                    func_005F7600(o);
                }
                n = D_006DB500[o->character];
                if (n != 0xFF) {
                    break;
                }
                goto end;
            case 3:
                if (o->character == 7 && o->costume == 0) {
                    func_005F7600(o);
                }
                n = D_0023ABA8[o->character];
                if (n != 0xFF) {
                    break;
                }
                goto end;
            case 4:
                if (o->character == 0xCF) {
                    func_005F7600(o);
                }
                n = D_006DB5E0[o->character];
                if (n != 0xFF) {
                    break;
                }
                goto end;
            }
            break;
        default:
            return;
        case 1:
            if (o->npcModel == 0xCF) {
                func_005F7600(o);
            }
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                if (n != 0xFF) {
                    break;
                }
                goto end;
            }
            n = D_006DB500[o->npcModel];
            if (n != 0xFF) {
                break;
            }
            goto end;
        }
        Face_UpdateEyes((DrawObjFull*)o, n);
        Face_LinkBones(o->model + 0x820, D_0071D5E0[n], n);
    }
end:;
}
