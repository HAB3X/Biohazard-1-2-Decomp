/* FILE 1 ONLY | game > not sorted yet > room_jobs_f1.c */
/* File 1's room jobs, most of them The Hive's: a shot with effects from tables, a three-answer question, two door
   models slid in two moves each, and a player sent back from a zone.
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

/* Places the job's thing (a shot, Shot_CreateFromItem) at one of two fixed points and up to four sets of three
   effects at fixed spots (Effect_SpawnThreeAtSpot) from fixed tables (0xFF: none), then ends. It is row 7 of
   D_006D52D0, the job table of The Hive (scenario 28); it runs every frame while the job lives.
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
/* A job that asks a three-answer question. The reply message depends on three event flags (reply 3 also plays a
   sound and sets a flag); the third answer, or the cancel button, ends it. When it ends it lets the room camera go
   and the player stand. The reply line shows for 60 frames (2 seconds at 30 a second); sound 0x7D is bank 2. It is
   row 3 of D_006D52D0, the job table of The Hive (scenario 28); it runs every frame while the job lives. A draft:
   the normal build uses the original code.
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

/* A job that slides two room models (door slots) in two moves each: it starts one child task per model, waits for
   each move to end (with a render-mask bit set between the moves), waits a while (shorter with the half-rate
   option), then ends. It holds a player flag while it runs and stops everything when its cancel event flag is set.
   Each model's task gets a wait of 4 seconds (120 frames at 30 a second; 240 in 60ths), and the job waits 20 seconds
   (600 frames) after the moves before it ends. It is row 5 of D_006D52D0, the job table of The Hive (scenario 28),
   and of D_006D5300; it runs every frame while the job lives.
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

/* A job for six rooms: it takes the room's kind-1 zone, remembers the zone's facing, position and scale as the
   character's return spot (reaction 29); once the character is inside the zone it puts it at the spot it finds and
   ends (reaction 39). The six rooms and their zones are listed in D_006D5390. It ends at once when our player has
   status 0x20000. It is row 11 of the job table D_006D5300, run every frame while the job lives;
   Char_StartRequestWithNearbyActor also starts it.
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
