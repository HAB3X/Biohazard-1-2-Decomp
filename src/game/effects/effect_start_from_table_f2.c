// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_start_from_table_f2.c */
/* How File 2 starts an effect from its table. */

#include "common.h"
#include "effect_start_from_table_f2.h"
#include "effect_switches.h"

/* Starts the effect with this number in the effect table: its parts, with their models and tracks, at a place, turned,
   and on the thing it follows if there is one. A row with the switch EFFECT_TABLE_REPEAT is started again and again:
   this makes a hidden effect (tick_delayed_effect_spawner runs it) that comes back here each time the row's delay is
   over, or half the effect's life if the delay is 0, with the number below 0, which says to start it at once. A row
   that faces a random way adds that to the caller's own turn, and so changes the caller's numbers.
   Returns the effect, or NULL when there is no such row, nothing is free, or it is a repeating one.
   File 2 only. */
Obj250L *Effect_StartFromTable(s32 id, Mat44 *on, Vec3 *place, EffectTurn *turn) {
    u8 *counts = (u8 *)(gOptionsWorkMemory[0] + WORK_EFFECT_MODEL_COUNTS);
    EffectTurn randomTurn;
    Mat44 m;
    s32 now;
    EffectTableRow *row;
    Obj250L *e;
    EffectBank *bank;
    EffectDefinition *definition;
    EffectPartTrack *track;
    EffectPartSlots *slots;
    EffectRunningPart *part;
    s32 i;

    if ((s16)id < 0) {
        now = 1;
        id = (s16)-id;
    } else {
        now = 0;
    }
    row = gEffectTable;
    row--;
    do {
        row++;
        if (row->id < 0) {
            return NULL;
        }
    } while (row->id != (s16)id);
    if ((e = Effect_AllocFromId(row->id)) != NULL) {
        bind_effect_resource_id_model_index(e, row->id, (u16)((u16)random_number(1) % counts[row->id]));
        bank = (EffectBank *)(gOptionsWorkMemory[0] + WORK_EFFECTS);
        definition = &bank->definitions[(u16)e->unk206];
        track = (EffectPartTrack *)((u8 *)bank->definitions + definition->parts);
        e->active = 1;
        e->visible = 0;
        e->timer0 = 0;
        e->duration = definition->duration;
        e->timer1 = definition->duration;
        e->timer2 = 0;
        e->timer3 = row->delay;
        e->update = Effect_UpdateTimedParts;
        e->kind = 0xDE;
        e->unk4 = id;
        e->draw = Effect_DrawQueuedPart;
        e->tableFlags = row->flags & ~EFFECT_TABLE_REPEAT;
        e->unk1F4 = bank;
        e->unk1F8 = (s32)bank->models;
        e->ofs[0] = e->ofs[1] = e->ofs[2] = 0.0f;
        if ((row->flags & EFFECT_TABLE_REPEAT) && now == 0) {
            e->timer0 = 0;
            if (row->delay != 0) {
                e->timer1 = row->delay;
            } else {
                e->timer1 = e->timer1 / 2;
            }
            e->placeFlags = -(s16)id; /* the number to start, for the repeating */
            if (place != NULL) {
                e->pos = *place;
            } else {
                e->pos.x = e->pos.y = e->pos.z = 0.0f;
            }
            if (turn != NULL) {
                *(EffectTurn *)e->rot = *turn;
            } else {
                e->rot[0] = e->rot[1] = e->rot[2] = 0;
            }
            e->mtx = on;
            e->update = tick_delayed_effect_spawner;
            return NULL;
        }
        if (on != NULL) {
            e->mtxCopy = *on;
            e->mtx = &e->mtxCopy;
            e->target = on;
        } else {
            flmatInit(&e->mtxCopy);
            e->mtx = NULL;
            e->tableFlags &= ~(EFFECT_TABLE_FOLLOW | EFFECT_TABLE_FOLLOW_OFFSET);
        }
        if (row->flags & EFFECT_TABLE_RANDOM_YAW) {
            randomTurn.y = random_number(1);
            if (turn == NULL) {
                randomTurn.x = randomTurn.z = 0;
                turn = &randomTurn;
            } else {
                turn->y += randomTurn.y;
            }
        }
        if (turn != NULL && (turn->x != 0 || turn->y != 0 || turn->z != 0)) {
            e->tableFlags |= EFFECT_TABLE_TURNED;
            *(EffectTurn *)e->rot = *turn;
            flmatInit(&m);
            Mtx_SetAngles(turn->x, turn->y, turn->z, &m);
            flmatMul33_2(&e->mtxCopy, &m);
            if (on == NULL) {
                e->mtx = &e->mtxCopy;
            }
        }
        e->flags = 0x5A193;
        e->nparts = 0;
        slots = (EffectPartSlots *)e->partIds;
        for (i = 0; i < definition->nparts; i++, track++) {
            if ((part = (EffectRunningPart *)Effect_TakePart()) != NULL) {
                part->owner = e;
                part->model = IdList_IndexOf(track->model);
                part->row = track->row;
                part->flags = e->flags;
                slots->tracks[i] = track->track;
                slots->parts[i] = part;
                e->nparts++;
                if (!(row->turnedParts & (1 << i))) {
                    part->flags |= EFFECT_PART_FACES_CAMERA;
                }
            } else {
                slots->tracks[i] = -1;
                slots->parts[i] = NULL;
            }
        }
        e->placeFlags = 0;
        if (place != NULL) {
            *(Vec3 *)e->ofs = *place;
            if (on != NULL) {
                *(Vec3 *)e->boneOfs = *place;
                if (e->tableFlags & EFFECT_TABLE_OFFSET_ONLY) {
                    Vec3_Add(e->ofs, on->m[3], place);
                    flmatInit(&e->mtxCopy);
                } else {
                    flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
                }
            }
        } else {
            e->ofs[0] = e->ofs[1] = e->ofs[2] = e->boneOfs[0] = e->boneOfs[1] = e->boneOfs[2] = 0.0f;
        }
        if (row->flags & EFFECT_TABLE_RANDOM_SIZE) {
            e->size.x = e->size.y = e->size.z = 0.5f + (f32)((u16)random_number(1) % 6) / 10.0f;
            e->placeFlags |= EFFECT_PLACE_SCALED;
        }
        if ((e->tableFlags & EFFECT_TABLE_PLACE_ONLY) && on != NULL) {
            flmatInit(&e->mtxCopy);
            e->mtxCopy.m[3][0] = on->m[3][0];
            e->mtxCopy.m[3][1] = on->m[3][1];
            e->mtxCopy.m[3][2] = on->m[3][2];
        }
        if (row->flags & (EFFECT_TABLE_YAW | EFFECT_TABLE_YAW_PITCH)) {
            flmatInit(&m);
            flmatRotY33(&m, -1.5707964f);
            if (row->flags & EFFECT_TABLE_YAW_PITCH) {
                flmatRotX33(&m, 1.5707964f);
            }
            flmatMul33(&e->mtxCopy, &m, &e->mtxCopy);
        }
    }
    return e;
}
