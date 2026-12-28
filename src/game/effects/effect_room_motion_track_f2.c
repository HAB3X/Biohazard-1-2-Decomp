// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_room_motion_track_f2.c */
/* The drops of the liquid that a File 2 enemy spits, as they fall to the floor. */

#include "common.h"
#include "effect_parts.h"
#include "effect_room_motion_track.h"
#include "effect_switches.h"
#include "effect_table.h"
#include "enums/enemy_type.h"

/* Turns a part with its effect. It turns once for each channel the part has.
   File 2 only. */
static inline void turn_part(Obj250L *e, ChildTrackPart *part) {
    u32 i;
    PieceTrackSetA *a = ((PieceTrackSets *)e->unk1F4)->a;
    s32 list = a->table[part->block][part->row];

    for (i = 0; i < a->channelLists[list].count; i++) {
        /* match: the turn goes through a local, or it is loaded after the angle it is added to. */
        s32 turn = e->turnEach;

        part->rot.z += turn;
    }
}

/* Runs a drop of the liquid an enemy spits (Effect_SpawnThrownLiquid makes five): it moves on and falls, with its
   parts moving by their tracks, until it meets the floor; there it hides and makes its splash or sound. A drop of the
   Queen Leech's stops at the height where the spit it trails ended, once that has ended. The drop keeps its
   enemy's type in unk32[0].
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateRoomMotionTrack(Obj250L *e) {
    void *enemy = e->unk_28;
    Obj250L *spit = e->target;
    Mat44 m;
    Vec3 move;
    u8 floorKind;
    f32 floorY;
    EffectPartSlots *slots;
    ChildTrackPart *part;
    s32 i;

    flmatInit(&m);
    if (spit->unk4 != 0x12) {
        Mtx_SetAngles(e->rot[0], e->rot[1], e->rot[2], &m);
    }
    flvecApplyMat33(&move, &e->speed, &m);
    /* match: move is read as numbers, not members, or the two loads and the sum swap (6 instructions differ). */
    e->pos.x += ((f32 *)&move)[0];
    e->pos.y += ((f32 *)&move)[1];
    e->pos.z += ((f32 *)&move)[2];
    e->speed.y += e->gain.y;
    e->speed.z += e->gain.z;
    *(Vec3 *)e->ofs = e->pos;
    floorY = Coll_GetFloorHeight(&e->pos.x, &floorKind, 0xFF);
    if (e->unk32[0] == ENEMY_QUEEN_LEECH) {
        if (e->act[1] == 0) {
            if (spit->act[0] == 3) {
                e->act[1] = 1;
                e->act[2] = spit->act[3];
                e->landing = spit->pos;
            }
        } else {
            floorY = e->landing.y;
        }
    }
    if (e->pos.y <= floorY) {
        e->act[0] = 3;
        e->pos.y = floorY;
        e->visible = 0;
        switch (e->unk32[0]) {
        case ENEMY_QUEEN_LEECH:
            if (e->act[2] != 1) {
                play_bank_12_sound_when_tagged(enemy, 14, &e->pos.x);
            }
            break;
        case ENEMY_GIANT_SPIDER:
        case ENEMY_CATERPILLAR:
            if (e->unk5 == 0) { /* only the first of the five */
                Obj250L *splash = Effect_Spawn(NULL, &e->pos.x, 0, 0x87, 0, 0x1A193, Effect_UpdateSimple);

                if (splash != NULL) {
                    /* @bug: the fade level and the switches go to the drop, which is hidden now, and not to the
                       splash, so the size copied below is never applied. */
                    if (e->unk32[0] == ENEMY_GIANT_SPIDER) {
                        Effect_SetTint(splash, 0.6f, 0.6f, 0.45f);
                        e->scale = 0.8f;
                    } else {
                        Effect_SetTint(splash, 0.95f, 1.0f, 0.7f);
                        e->scale = 1.0f;
                    }
                    splash->size = e->size;
                    e->placeFlags = EFFECT_PLACE_FADE | EFFECT_PLACE_SCALED;
                }
            }
            break;
        case ENEMY_G_MUTANT:
            if (e->unk5 == 0) {
                Effect_SpawnStandard(NULL, &e->pos.x, 0, 0x7C, 1, 0x1A193);
                Eff_SpawnJitterBurst7B(enemy, &e->pos.x, 0, 0);
            }
            break;
        }
    } else if (e->timer1 >= 0) {
        slots = (EffectPartSlots *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            part = slots->parts[i];
            e->partPlaced[i] = Eff_SampleChildTrack(e, part, slots->tracks[i], e->placeFlags);
            turn_part(e, part);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}
