/* FILE 1 ONLY | game > not sorted yet > room_jobs_f1.c */
/* File 1's room jobs, most of them The Hive's. A job is a small program a room's script starts; it runs every frame (30
   a second) until it ends itself, and the script hands it a few numbers (which message, flag or camera to use). Here: a
   shot with effects placed from tables, a question with three answers, two room models slid in two moves each, and a
   player walked back out of a zone.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "effect.h"
#include "effect.h"
#include "game.h"
#include "item.h"
#include "batch_gameplay_step.h"
#include "npc_script_f1.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "item.h"
#include "model.h"
#include "motionm.h"
#include "effect_pool.h"
#include "src/engine/memory_cards/save_work.h"
#include "game_setup.h"
#include "shot_pose.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "enemy_ai.h"
#include "game_not_sorted_yet_decls.h"
#include "world_state.h"

typedef struct {
    s16 yaw[4];
} YawQuad;
typedef struct {
    u8 flag[4];
} FlagQuad;
typedef struct {
    Vec3 v[4];
} PosTab4;
typedef struct {
    Vec3 v[2];
} PosTab2;
extern PosTab2 D_006D5330;
extern PosTab4 D_006D5350;
extern YawQuad D_0023A7A8;
extern FlagQuad D_0023A7B0;
void Job_Clear(void *j);
void Shot_CreateFromItem(s32 a, f32 *m, Vec3 *pos, s32 b);
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg);
void Actor_QueueReaction(void *o, u8 code);
/* The choice menu's work block: step (0x04), cursor (0x0C), the three confirmation flags (0x60, 0x6C, 0x70),
   notification id (0x64) and message base (0x68). */
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 cursor;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    u32 flagA;          /* 0x60 */
    s32 camera;         /* 0x64 */
    s32 msg;            /* 0x68 */
    u32 flagB;          /* 0x6C */
    u32 flagC;          /* 0x70 */
} ChoiceWork;
extern s32 D_0048C020[];
extern u8 D_0048C019[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
s32 Player_IsBusyOrFlagged(void);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Prompt_ShowMessage(s32 msg, u16 color);
void Camera_ForceRoomCamera(u8 n, u16 v);
void request_bank2_sound_remapped(f32 *pos, s32 a);
/* One child task of the curve controller: the model slot it drives (0x06), its stage (0x08) and its delay (0x12). */
typedef struct {
    u8 pad0[6];
    s8 slot;            /* 0x06 */
    u8 pad7;
    s8 stage;           /* 0x08 */
    u8 pad9[9];
    s16 delay;          /* 0x12 */
} CurveChild;
/* The controller's work block: flag id, first slot id, render-mask index, cancel bit, children and counts. */
typedef struct {
    u8 pad0[4];
    s32 flagId;         /* 0x04 */
    s32 baseSlot;       /* 0x08 */
    s32 maskIndex;      /* 0x0C */
    u32 cancelBit;      /* 0x10 */
    CurveChild *child[2]; /* 0x14 */
    u8 count;           /* 0x1C */
    u8 done;            /* 0x1D */
} CurveState;
/* The controller: its step (0x04), a countdown (0x09) and the work block at 0x60. */
typedef struct {
    u8 pad0[3];
    s8 mode;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 pad5[4];
    s8 timer;           /* 0x09 */
    u8 padA[0x60 - 0xA];
    CurveState s;       /* 0x60 */
    u8 pad80[0x100 - 0x80];
    u8 player;          /* 0x100 */
} CurveCtl;
u8 resolve_resource_byte_id_table32(u8 id);
void Render_SetUpperMaskBit(s32 index);
void Render_ClearUpperMaskBit(s32 index);
typedef struct {
    u16 room;           /* 0x00 */
    u8 proxyId;         /* 0x02 */
    u8 pad3[3];
} RoomProxyEntry;
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0xABC - 0x44];
    Vec3 retPos;        /* 0xABC */
    s32 retYaw;         /* 0xAC8 */
    f32 retScale;       /* 0xACC */
    u8 padAD0[0xAEA - 0xAD0];
    s16 unkAEA;         /* 0xAEA */
    u8 padAEC[0xBA0 - 0xAEC];
    s32 flagsBA0;       /* 0xBA0 */
    s32 flagsBA4;       /* 0xBA4 */
    u8 padBA8[0x10E0 - 0xBA8];
} ProxyChar;
typedef struct {
    u8 pad0[0x5C];
    Vec3 pos;           /* 0x5C */
    s32 yaw;            /* 0x68 */
    u8 pad6C[4];
    s32 scale;          /* 0x70 */
} ProxyZone;
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 index;          /* 0x0C */
} ProxyTick;
extern RoomProxyEntry D_006D5390[];
s32 Zone_Contains(void *zone, f32 *pos);
ProxyZone *Zone_FindKind1ById(u8 id);
void set_actor_xyz_and_clear_delta(void *ch, f32 *pos);

/* The Hive (job 7 of its list, D_006D52D0): places one thing at one of two fixed points (a shot, made with
   Shot_CreateFromItem) and up to four sets of three effects at fixed spots (Effect_SpawnThreeAtSpot), each turned and
   with its own sound from fixed tables; what they look like is not known yet. The script picks the point and the spots
   (numbers from byte 0x60 of the job on; 0xFF: leave that one out). It does all of this on its first frame and ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SpawnShotAndEffectsFromTables(s32 *j) {
    FlagQuad flag;
    YawQuad yaw;
    f32 m[16];
    PosTab2 b;
    PosTab4 a;
    s32 i;

    b = D_006D5330;
    a = D_006D5350;
    yaw = D_0023A7A8;
    flag = D_0023A7B0;

    if (j[0x60 / 4] != 0xFF) {
        flmatInit(m);
        Shot_CreateFromItem(0, m, &b.v[j[0x60 / 4]], 1);
    }
    for (i = 1; i < 5; i++) {
        s32 n = j[0x60 / 4 + i];
        if (n != 0xFF) {
            Effect_SpawnThreeAtSpot(&a.v[n], yaw.yaw[n], flag.flag[n]);
        }
    }
    Job_Clear(j);
}

#ifdef NON_MATCHING
/* The Hive (job 3 of its list, D_006D52D0): asks a question with three answers (message msg), with the room shown from
   the job's camera, while our player stands still. Up and down move the choice (with a sound); confirm picks it; the
   third answer or the cancel button ends the job with no reply. The reply is message msg + 1, + 2 or + 3, shown for 60
   frames (2 seconds), and depends on four flags the script names: a global flag A (flagA), two flags counted across the
   flag banks, B (flagB) and C (flagB + 1), and an event flag D (flagC).

   First answer: A set gives reply 1; else C set gives reply 2; else B clear gives reply 3 and sound 0x7D (sound table
   2); else (B set) it sets flag A and gives no reply.

   Second answer: with A clear, reply 2, or reply 3 and the sound when C is clear. With A set, reply 1 when D is set;
   else reply 2, or reply 3, the sound and flag D set when C is clear.

   When it ends it lets the room camera go and our player move again.
   Not finished: a first draft that does not rebuild the original yet, so the game uses the original's code.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThreeChoicesThenReply(ChoiceWork *w) {
    s32 reply;
    u32 c;
    Vec3 pos;
    u32 a;
    u32 b;

    pos = D_006D5380;
    if (Player_IsBusyOrFlagged() != 0) {
        w->step = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch (w->step) {
    case 0:
        w->step++;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_4778A4[gGamePlayerNo[0] * 0x10E0] = 2;
        Camera_ForceRoomCamera(w->camera, 0xFFFF);
        w->cursor = 2;
        patch_selected_color_markup(w->msg, w->cursor, 3);
        Prompt_ShowMessage(w->msg, 1);
        return;
    case 1:
        if (gMenuPad.pressed & 0xC) {
            play_bank_sound_default(0xB, 0);
            if (gMenuPad.pressed & 4) {
                w->cursor = w->cursor == 0 ? 2 : w->cursor - 1;
            } else {
                w->cursor = w->cursor == 2 ? 0 : w->cursor + 1;
            }
        } else if (D_0048C020[0] & 0x20) {
            play_bank_sound_default(0xC, 0);
            if (w->cursor == 2) {
                w->step = 3;
            } else {
                w->step = 2;
            }
        } else if (D_0048C020[0] & 0x10) {
            w->step = 3;
        }
        patch_selected_color_markup(w->msg, w->cursor, 3);
        Prompt_ShowMessage(w->msg, 1);
        return;
    case 2:
        reply = 0;
        a = gGlobalFlags[w->flagA >> 5] & (1 << (w->flagA & 0x1F));
        b = gWorldState.flags[w->flagB >> 5] & (1 << (w->flagB & 0x1F));
        c = gWorldState.flags[(w->flagB + 1) >> 5] & (1 << ((w->flagB + 1) & 0x1F));
        if (w->cursor == 0) {
            if (a == 0) {
                if (c == 0) {
                    if (b == 0) {
                        reply = 3;
                        request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                    } else {
                        EvFlag_PutAsOurs(w->flagA, 1);
                    }
                } else {
                    reply = 2;
                }
            } else {
                reply = 1;
            }
        }
        if (w->cursor == 1) {
            if (a == 0) {
                reply = 2;
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                }
            } else {
                reply = 1;
                if ((gEventFlags[w->flagC >> 5] & (1 << (w->flagC & 0x1F))) == 0) {
                    reply = 2;
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped((f32 *)&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    }
                }
            }
        }
        if (reply != 0) {
            TimedText_ShowMode0((w->msg + reply) & 0xFFFF, 0x3C);
        }
    case 3:
        if (w->camera != 0xFF) {
            if (gRoomCamerasCurrent[0] == w->camera) {
                gForcedCameraTime[0] = 0;
                D_3AEF84[gRoomCamerasCurrent[0] * 0x198] = 0;
            }
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(w);
        return;
    }
}
#endif

/* The Hive (job 5 of its list, D_006D52D0, and of the list D_006D5300): slides two room models the script names (which
   two depend on the room; the task's name calls them doors), each in two moves, and keeps them open a while. It starts
   one small task per model (task_slide_door_slot_in_two_moves), each told to wait 4 seconds (120 frames at 30 a second;
   240 at 60) first. Between the two moves it sets a mark the drawing code reads (a "render mask" bit: which part of the
   room it shows or hides is not known yet) and clears it after the second. It then waits 20 seconds (600 frames) and
   ends. While it runs a player flag the script names is set. When the script's cancel
   flag is set, it stops both models where they are and ends at once.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SlideTwoDoorSlots(CurveCtl *c) {
    s16 i;
    s16 delay;
    CurveChild *k;
    CurveState *s = &c->s;

    switch (c->step) {
    case 0:
        c->step = 1;
        s->count = 0;
        s->done = 0;
        delay = gOptionsHalfRate[0] != 0 ? 0x78 : 0xF0;
        for (i = 0; i < 2; i++) {
            if ((k = create_callback_task(c, task_slide_door_slot_in_two_moves)) != NULL) {
                k->slot = resolve_resource_byte_id_table32((s->baseSlot + i) & 0xFF);
                k->delay = delay;
                s->child[i] = k;
                s->count++;
            } else {
                s->child[i] = NULL;
            }
        }
        PlayerFlag_Put(s->flagId, 1, c->player);
        /* The job's leaving step: if the room is left now, step 6 runs (it lets the models and the flag go). */
        c->mode = 6;
        return;
    case 1:
        if (s->done == s->count) {
            c->step = 2;
            Render_SetUpperMaskBit(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 2:
        if (s->done == s->count * 2) {
            c->step = 3;
            Render_ClearUpperMaskBit(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 3:
        if (s->done >= s->count * 3) {
            c->step = 4;
            c->timer = gOptionsHalfRate[0] != 0 ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (c->timer == 0) {
            c->step = 5;
        }
        c->timer--;
        break;
    case 5:
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    case 6:
        Render_ClearUpperMaskBit(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    }
    if (gWorldState.flags[s->cancelBit >> 5] & (1 << (s->cancelBit & 0x1F))) {
        Render_ClearUpperMaskBit(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        for (i = 0; i < 2; i++) {
            if (s->child[i] != NULL) {
                s->child[i]->stage = 0x63;
                s->child[i] = NULL;
            }
        }
        Job_Clear(c);
    }
}

/* File 1, six rooms (job 11 of the list D_006D5300; Char_StartRequestWithNearbyActor also starts it): walks our player
   back out of an area of the room. On its first frame it finds this room in its list of six (D_006D5390), takes that
   room's doorway zone (a zone of kind 1: an area that leads to another place), and gives our player the zone's place,
   facing and size as a spot to walk to; reaction 0x1D starts that walk. Once our player is inside the zone, it puts
   them at the place func_00829640 works out (still in assembly), with reaction 0x27, and ends. (Job_WalkPlayerOutOfRoom
   does the same with its own list.) It ends at once when our player is busy (status bit 0x20000). Every frame it also
   sets status bit 0x04000000 on our player (its use is not known yet).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ReturnPlayerFromZone(ProxyTick *w) {
    ProxyChar *ch = (ProxyChar *)&gPlayers[gGamePlayerNo[0]];
    s32 i;
    ProxyZone *z;
    f32 pos[3];

    if (ch->flagsBA0 & 0x20000) {
        w->step = 2;
    }
    ch->flagsBA4 |= 0x04000000;
    switch (w->step) {
    case 0:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        w->step = 1;
        w->index = i;
        z = Zone_FindKind1ById(D_006D5390[w->index].proxyId);
        /* Byte 0xAEA is set to 60 and back to 0 a few lines on (its use is not known yet). */
        ch->unkAEA = 60;
        ch->retYaw = z->yaw;
        ch->retPos = z->pos;
        ch->retScale = (f32)(u32)z->scale;
        ch->unkAEA = 0;
        Actor_QueueReaction(ch, 0x1D);
        break;
    case 1:
        if (Zone_Contains(Zone_FindKind1ById(D_006D5390[w->index].proxyId), &ch->pos.x) != 0) {
            func_00829640(pos, ch);
            Actor_QueueReaction(ch, 0x27);
            set_actor_xyz_and_clear_delta(ch, pos);
            w->step = 2;
    case 2:
            Job_Clear(w);
        }
        break;
    }
}
