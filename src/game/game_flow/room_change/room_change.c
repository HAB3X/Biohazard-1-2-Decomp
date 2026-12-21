// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > room_change.c */
/* GAME.BIN: the game's main task (slot 4) and its top-level states. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "room_change_decls.h"

/* After the event: the pools are reset and each character gets its player's id (offline, all of
   them get ours); Options.unk1E is the table entry for our id. */

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

/* A 2D sprite (12 bytes): its picture (D_006D8F80), or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

typedef struct {
    s32 tex;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SpritePicW;          /* a picture: its texture (in gResultWork's table) and where in it */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

/* gResultWork's work as ResultScreen_CountEntries reads it. */
typedef struct {
    u8 unk0[0x31C];
    u16 unk31C;         /* 0x31C: counts 0 to 0x1F, a step per sprite drawn */
    u8 unk31E[0x525 - 0x31E];
    u8 unk525;          /* 0x525: a bit per entry */
    s8 unk526;          /* 0x526: how many entries count */
    u8 unk527[0x530 - 0x527];
    s32 unk530[3];      /* 0x530: per entry (2: does not count) */
} Work23BEA4;



void GamePhase_PlayMessage(void);
void Players_RestoreRooms(void);
void Sprite2D_DrawTexRectScreen(SpriteQuad *q);
void Sprite2D_DrawRectScreen(SpriteBox *b);

/* Entering a room: its data, then everything in it. */

#ifdef VERSION_F2
#endif
/* Both games. */

/* Both games. */

/* Both games. */

#pragma push

#pragma optimize_for_size off

/* Draws n sprites in color using an explicit picture UV rectangle (or solid boxes when kind is nonzero).
   Both games. */
void RoomChange_DrawSprites(Sprite2 *s, SpritePicW *d, s32 n, u32 color, s32 opaque) {
    /* match: kept in the optimize_for_size off block and written with gotos to match the original loop. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        tex = gResultWork[d->tex + 3];
        qp = &q;
        if (tex != 0) {
            if (opaque == 0) {
                set_blend_mode(4, 5);
            } else {
                set_blend_mode(4, 1);
            }
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            Sprite2D_DrawTexRectScreen(qp);
        }
    } else {
        set_blend_mode(4, 5);
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        Sprite2D_DrawRectScreen(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop

/* Both games. */

#ifdef VERSION_F2
#endif

/* State 4: changing rooms: (0) out with a fade (or straight to 2 for a cut), (1) until the
   streams stop, (2) the old room goes, (3) the new one loads (func_005BDA70) and fades in, (4)
   online until everyone's there (else on to 5), (5) the room starts: the characters, the items,
   the fade in, back to state 2.
   File 1 only. */
void GamePhase_PlayMessage(void) {
    GameState *g = &gGame;
    DrawObjFull *p;
    s32 i;

    switch (gGame.step) {
    case 0:
        g->timer = 0;
        announce_own_player_left_room(gGame.playerNo);
        close_sound_bank_loader();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        end_room_sounds_and_clear();
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
        LevelFade_ToColour(0x10, 0xFF000000);
        run_pending_player_resets();
        g->step++;
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            func_00341B20();
            pause_ADXT_channel(0);
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            g->step++;
            break;
        }
        Game_UpdateFrame();
        break;
    case 2:
        pause_ADXT_channel(0);
        stop_stream_channel(1);
        stop_stream_channel(2);
        flSndAllStop();
        end_room_sounds_and_clear();
        func_00348DA0();
        Msg_BeginNext();
        if (D_0048BF88[0] == 0) {
            LevelFade_ToColour(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font6_reset_text_workspace();
        g->step++;
        break;
    case 3:
        if (func_005BDA70() != 0) {
            LevelFade_ToColour(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            MsgPlay_UpdateActors(D_0035FFFF[0]);
            func_006897A0();
            func_0064A6E0();
            Players_RunTransition();
            Npcs_PoseSkeletons();
            Enemies_PoseSkeletons();
            Players_FinishFaces();
            apply_model_style_override_and_advance_interaction_records_candidate();
            service_active_category_ten_model_records_in_fixed_sixteen_slot_bank();
            func_005437C0();
            Effect_UpdateAll();
            run_four_active_large_callbacks();
        }
        break;
    case 4:
        if (g->unk29 != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->unkA7 = 0;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(0xC);
            stop_pad0_vibration();
            break;
        }
        if (g->unkA7 != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->unk29 = 1;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(0xC);
            stop_pad0_vibration();
            break;
        }
        func_00341B20();
        set_background_colour(0);
        g->step++;
        break;
    case 5:
        reset_room_entity_payload_and_owner_change_queue_counts();
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            CharModel_ClearSlot(i, p);
        }
        release_motion_family0();
        Room_ClearForLeaving();
        MsgPlay_End();
        D_0048BF50[0] = 0;
        if ((s8)g->unk65 != 0) {
            g->unk65 = 0;
            Players_RestoreRooms();
        } else {
            g->unk2B = 1;
        }
        if (gGame.unk37 == 0) {
            g->unk37 = 3;
        }
        Room_Reload();
        gOptions.unk18 = 0;
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            load_actor_weapon_sound_bank_sync(p);
        }
        Players_Update();
        func_006897A0();
        Npcs_PoseSkeletons();
        Enemies_PoseSkeletons();
        LevelFade_FromColour(0x10, 0xFF000000);
        GamePhase_Enter(2);
        AdxDelete__Fv();
        select_font6_reset_text_workspace();
        ItemSlot_ClearAllReservations();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        break;
    }
}
