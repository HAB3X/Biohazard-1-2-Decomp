// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > sound > sound_at_effect_size_f2.c */
/* File 2's task that plays a sound by an effect's size. */

#include "common.h"
#include "sound_at_effect_size_f2.h"

/* Plays one of two sounds when an effect grows or shrinks past a size, in one of the three directions;
   Sound_StartEffectTasks starts it.
   File 2 only. */
void Task_SoundAtEffectSize(SizeSoundTask *t) {
    EffectSize *e;
    Vec3 at;

    switch (t->act[0]) {
    case 0:
        t->e = e = (EffectSize *)Effect_FindByKind(t->unk4);
        switch (t->act[3]) {
        case 0:
        case 1:
            t->last = e->x;
            break;
        case 2:
        case 3:
            t->last = e->y;
            break;
        case 4:
        case 5:
            t->last = e->z;
            break;
        }
        t->act[0]++;
    case 1:
        e = t->e;
        flmatGetTrans(&at, e->mtx);
        switch (t->act[3]) {
        case 0:
            if (e->x <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->x;
            break;
        case 1:
            if (!(e->x < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->x;
            break;
        case 2:
            if (e->y <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->y;
            break;
        case 3:
            if (!(e->y < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->y;
            break;
        case 4:
            if (e->z <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->z;
            break;
        case 5:
            if (!(e->z < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->z;
            break;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}
