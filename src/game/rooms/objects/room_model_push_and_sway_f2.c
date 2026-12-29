// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_model_push_and_sway_f2.c */
/* File 2's models of the rooms that players push, and one that moves up and down by keys. */

#include "common.h"
#include "room_model_push_and_sway_f2.h"
#include "room_objects.h"

/* Updates the model of a thing: starts it moving when a push begins, with its place in the grid and the message for the
   others, and keeps the thing where the model is.
   Runs as entries 0, 1, 2 and 3 of the table that Grid_CreateActor reads. */
void RoomModel_UpdatePushed(PushedModel *t) {
    RoomExtraSlot *r = &gRoomObjects[t->slot];

    if (t->flags & 8) {
        t->visible = 0;
    } else {
        t->visible = 1;
    }
    if (r->pushNeed > 0) {
        if (r->flags & 2) {
            if (r->area != 0) {
                Grid_GetFootprintCorners(r, r->area);
            }
            RoomModel_StepPushed(t, r);
        } else if (r->flags & 0x80) {
            switch (r->move) {
            case 1:
                r->y++;
                break;
            case 2:
                r->x++;
                break;
            case 4:
                r->y--;
                break;
            case 8:
                r->x--;
                break;
            }
            if (get_session_mode_byte() == 1) {
                if ((r->pushers & (1 << D_47BD33[gGame.playerNo].v)) && r->index == D_47C9F0[gGame.playerNo].v &&
                    (gPlayers[gGame.playerNo].status & 0x20000000)) {
                    Char_SendOwnUpdate(&gPlayers[gGame.playerNo], 9);
                }
            }
            if (r->sideAreaA != 0 && r->sideAreaB != 0) {
                Grid_GetSideAreaQuads(r, r->sideAreaA, r->sideAreaB);
            }
            if (r->topArea != 0) {
                Grid_BuildFootprintQuad(r, r->topArea);
            }
            t->dir = r->move;
            t->step = 0;
            r->flags &= ~0x80;
            r->flags |= 2;
            D_0024B1A0 = 1;
        }
        *(Vec3 *)r->pos = t->at;
    }
    if (t->flags & 8) {
        t->drawnAt = t->at;
    }
}

/* Moves a thing by 50 units the way it is pushed: faster for a strong character, and faster still for two.
   Runs when RoomModel_UpdatePushed calls it. */
void RoomModel_StepPushed(PushedModel *t, RoomExtraSlot *s) {
    f32 speed = 0.0f;
    u32 i;

    for (i = 0; i < D_0024AFCC; i++) {
        if (s->pushers & (1 << i)) {
            if (speed != 0.0f) {
                speed = 2.5f;
            } else {
                speed = 1.25f * D_00729410[gPlayers[i].character];
            }
        }
    }
    if (speed == 0.0f) {
        speed = 1.0f;
    }
    switch (t->step) {
    case 0:
        t->step++;
        t->left = (u32)(50.0f / speed);
        t->moved = 0.0f;
        request_bank2_sound_unremapped(s->pos, 0x1B, Grid_GetPushSoundF2(s->index));
    case 1:
        switch (t->dir) {
        case 1:
            t->at.z += speed;
            break;
        case 2:
            t->at.x += speed;
            break;
        case 4:
            t->at.z -= speed;
            break;
        case 8:
            t->at.x -= speed;
            break;
        }
        t->moved += speed;
        if (--t->left <= 0) {
            t->step++;
        }
        if (t->moved > 50.0f + speed) {
            t->step = 0xFF;
        }
        break;
    default:
        Grid_UpdatePositionRecord(s->index);
        break;
    }
}

/* Moves a model of the room up and down by a table of keys, two keys' frames at a time at the half frame rate, with a
   sound at both ends.
   Job_ShowModelsTurnAndMove hands it on to be run. */
void ModelTask_MoveByKeys(SwayTask *t) {
    s8 n;
    RoomModelMats *room = &D_00470090;
    SwayKey *k;
    f32 y;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = 0;
        t->timer1 = 0;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_pose(t->slot, &t->mtx);
        request_bank2_sound_remapped(NULL, 0xD);
        break;
    case 1:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0024A3B4[t->timer1];
            y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            y += k[0].y;
            t->timer0++;
            if (k[1].frame <= t->timer0) {
                k++;
                t->timer1++;
            }
            if (k[1].frame < 0) {
                t->act[0]++;
                request_bank2_sound_remapped(NULL, 0xE);
            }
            t->mtx.m[3][0] = room->at[t->slot].m[3][0];
            t->mtx.m[3][1] = room->at[t->slot].m[3][1] + y;
            t->mtx.m[3][2] = room->at[t->slot].m[3][2];
            t->mtx.m[3][3] = room->at[t->slot].m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        room->at[t->slot] = t->mtx;
        Task_Free(t);
        break;
    }
}
