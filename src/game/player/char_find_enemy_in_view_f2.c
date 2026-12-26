// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_find_enemy_in_view_f2.c */
/* How File 2 finds an enemy that someone sees. */

#include "common.h"
#include "char_find_enemy_in_view_f2.h"

/* Where the head of someone is: its bone, or the body when there is no model.
   File 2 only. */
static inline void HeadAt(ViewingCharacter *o, Vec3 *out) {
    if (o->model == NULL) {
        *out = o->pos;
    } else if (o->model->bone[0] != NULL) {
        *out = o->model->bone[o->headBone]->at;
    } else {
        *out = o->pos;
    }
}

/* Finds the enemy number `nth` of those near who are in reach, not hidden and within the view, by the way it turns or
   by its eyes.
   File 2 only. */
ViewingCharacter *Char_FindEnemyInView(ViewingCharacter *o, s32 how, s16 view, u8 nth, f32 range) {
    s16 to;
    u8 *near;
    ViewingCharacter *e;
    Vec3 at;
    RelationRow *rel;
    u8 i;
    u8 id;
    u8 n;
    Vec3 from;

    i = n = 0;
    if (o->type == 0) {
        near = gEnemiesNearPlayer[o->no];
        rel = gPlayerRelations[o->no];
    } else {
        near = gEnemiesNearNpc[o->no];
        rel = gNpcRelations[o->no];
    }
    for (; near[i] != 0xFF && i < 50; i++) {
        id = near[i];
        e = &gEnemyPool[id];
        if (e != NULL && e->active != 0 && e->model != NULL && !(e->status & 1) && rel[id].dist <= range &&
                e->pos.y - o->pos.y <= 300.0f && o->pos.y - e->pos.y <= 100.0f && rel[id].blocked == 0) {
            switch (how) {
            case 0:
            default:
                if (!(flAbs((s16)(rel[near[i]].angle - o->turn)) <= flAbs(view / 2))) {
                    continue;
                }
                break;
            case 1:
                from = o->model->bone[11]->at;
                HeadAt(e, &at);
                to = Geom_HeadingTo(&from, &at);
                if (!(flAbs((s16)(to - o->turn)) <= flAbs(view / 2))) {
                    continue;
                }
            }
            if (n == nth) {
                return e;
            }
            n++;
        }
    }
    return NULL;
}
