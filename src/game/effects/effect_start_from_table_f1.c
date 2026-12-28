// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > effects > effect_start_from_table_f1.c */
/* How File 1 starts an effect from its table. */

#include "common.h"
#include "effect_start_from_table_f1_decls.h"
#include "effect_switches.h"
#include "vu0.h"

/* Starts the effect with this number in the effect table: its parts, with their models and tracks, at a place, turned,
   and on the thing it follows if there is one. A row with the switch EFFECT_TABLE_REPEAT is started again and again:
   this makes a hidden effect (tick_delayed_effect_spawner runs it) that comes back here each time the row's delay is
   over, or half the effect's life if the delay is 0, with the number below 0, which says to start it at once. A row
   that faces a random way adds that to the caller's own turn, and so changes the caller's numbers.
   Returns 0, or -1 when there is no such row or nothing is free.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Effect_StartFromTable(s32 id, Mat44 *on, Vec3 *place, EffectTurn *turn) {
    Mat44 m;
    EffectTurn randomTurn;
    u8 *counts;
    s32 delay;
    s32 absId;
    EffectPartTrack *track;
    EffectBank *bank;
    EffectPartSlots *slots;
    s32 i;
    Obj250L *e;
    EffectTableRow *row;
    EffectDefinition *definition;
    s32 now;
    EffectRunningPart *part;

    counts = (u8 *)(gOptionsWorkMemory[0] + WORK_EFFECT_MODEL_COUNTS);
    if ((s16)id < 0) {
        id = (s16)(-id);
        now = 1;
    } else {
        now = 0;
    }
    row = D_006DFAB0;
    absId = (s16)id;
    row--;
    do {
        row++;
        if (row->id < 0) {
            return -1;
        }
    } while (row->id != absId);

    if ((e = allocate_render_work(row->id)) != NULL) {
        u32 flags;

        bind_effect_resource_id_model_index(e, row->id, (s16)(u16)((random_number(1) & 0xFFFF) % counts[row->id]));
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
        e->update = tick_follow_effect;
        e->kind = 0xDE;
        e->unk4 = id;
        e->draw = Effect_DrawQueuedPart;
        flags = row->flags; /* match: with no local here the original's zero-extended load turns into a signed one */
        e->tableFlags = flags & ~EFFECT_TABLE_REPEAT;
        e->unk1F4 = bank;
        e->unk1F8 = (s32)bank->models;
        e->ofs[2] = 0.0f;
        e->ofs[1] = 0.0f;
        e->ofs[0] = 0.0f;

        if ((row->flags & EFFECT_TABLE_REPEAT) && now == 0) {
            e->timer0 = 0;
            delay = row->delay;
            if (delay != 0) {
                e->timer1 = delay;
            } else {
                e->timer1 = e->timer1 / 2;
            }
            e->placeFlags = -absId; /* the number to start, for the repeating */
            if (place != NULL) {
                e->pos = *place;
            } else {
                e->pos.z = 0.0f;
                e->pos.y = 0.0f;
                e->pos.x = 0.0f;
            }
            if (turn != NULL) {
                *(EffectTurn *)e->rot = *turn;
            } else {
                e->rot[2] = 0;
                e->rot[1] = 0;
                e->rot[0] = 0;
            }
            e->mtx = on;
            e->update = tick_delayed_effect_spawner;
            return 0;
        }

        if (on != NULL) {
            e->mtxCopy = *on;
            e->mtx = &e->mtxCopy;
            e->target = on;
        } else {
            flmatInit(&e->mtxCopy);
            e->mtx = NULL;
            e->tableFlags &= ~EFFECT_TABLE_FOLLOW;
        }

        if (row->flags & EFFECT_TABLE_RANDOM_YAW) {
            /* match: the random turn is reached through a pointer; as a member it moves the locals (179 differ). */
            s16 *yaw = &randomTurn.y;

            *yaw = random_number(1);
            if (turn == NULL) {
                randomTurn.z = 0;
                turn = &randomTurn;
                randomTurn.x = 0;
            } else {
                turn->y += *yaw;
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
        slots = (EffectPartSlots *)e->partIds;
        e->nparts = 0;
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
                    Vec3_Add(e->ofs, on->m[3], &place->x);
                    flmatInit(&e->mtxCopy);
                } else {
                    flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
                }
            }
        } else {
            e->boneOfs[2] = 0.0f;
            e->boneOfs[1] = 0.0f;
            e->boneOfs[0] = 0.0f;
            e->ofs[2] = 0.0f;
            e->ofs[1] = 0.0f;
            e->ofs[0] = 0.0f;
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

        if (row->flags & EFFECT_TABLE_FACE_CAMERA) {
            e->update = Effect_TickFacingCamera;
            return 0; /* match: the same as below; without it the function is one instruction short */
        }
        return 0;
    }
    return -1;
}
