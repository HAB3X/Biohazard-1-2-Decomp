// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | engine > drawing > ingame_f2.c */
/* SUBMAIN.BIN, File 2: the in-game frame's drawing (Ingame_RenderFrameF2, Actor_DrawByKindF2, RoomItem_DrawF2), angle
   and rotation helpers and a render callback: File 2's own copies of File 1 functions in src/engine/drawing/ingame.c
   and src/engine/maths/geom.c. Angles are the game's units (0x10000 a full turn) unless they say radians; a matrix is
   the table of numbers that turns and places a model.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "model.h"
#include "item.h"
#include "drawcb.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"
#include "engine_drawing_decls.h"
#include "engine_drawing_f2_decls.h"
#include "enums/actor_type.h"

/* Answers the sine of an angle given in eighths of a turn: D_00249150 is pi/4, an eighth of a turn in radians (a full
   turn is about 6.28 radians). The sine is how far an angle points to the side, -1 to 1. Used by the room cameras'
   light colours (effects_pools_and_room_camera.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00249150 * (f32)(u32)a);
}

/* Answers the sine (how far an angle points to the side, -1 to 1) of an angle in the game's units (0x10000 a full
   turn). File 2's copy of Angle_Sin16; no C code calls it yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
f32 Angle_Sin16F2(u16 a) {
    return flSin(kAngleToRadians * (u32)a);
}

/* Answers the cosine (how far an angle points forward, -1 to 1) of an angle in the game's units. File 2's copy of
   Angle_Cos16; no C code calls it yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
f32 Angle_Cos16F2(u16 a) {
    return flCos(kAngleToRadians * (u32)a);
}

/* Turns matrix m by three angles in the game's units (0x10000 a full turn): about the front-back line (z) first, then
   up-down (y), then left-right (x). Used to place an effect's parts (pool_place_part_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* Sets m's turn (the matrix's table of numbers that holds which way a thing faces) from three angles in the game's
   units. File 2's copy of Mtx_SetAngles; no C code calls it yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mtx_SetAnglesF2(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}

/* Draws one frame of play, every frame during a game: the room first, then the shadows of the players, partners and
   enemies (only of those more than 0x30 of 0xFF solid, and not while an event scene plays), the characters and what
   they hold, the computer characters, the enemies, the items and shots, the event scene's characters, the effects, the
   draw callbacks, the brightness tint and the black bars and fade. File 2's form of Ingame_RenderFrame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Ingame_RenderFrameF2(void) {
    s8 i;
    Enemy *enemy;
    Character *p;
    Npc *npc;
    s32 area;

    /* Start the frame: clear the sorted-parts area (24 KiB in the work memory), the camera and lights. */
    begin_render_pass_once();
    area = gOptions.workMemory + 0x2BF000;
    gSortedPartArea = (u32)((u8 *)area + 0x10000);
    gSortedPartCount = 0;
    memset((void *)gSortedPartArea, 0, 0x6000);
    gGlowPass = 0;
    Lights_SetMode(0);
    Camera_SendToRenderer();
    Render_GetState(0xE); /* reads setting 0xE (RS_COLOR) and throws the answer away */
    Lights_SetMode(1);
    flSetRenderState(RS_ZWRITE, 1);
    /* The room (D_00470090, the room's record) when it is shown. */
    if (D_00470090.active != 0 && D_00470090.visible != 0 && disabled_feature_query_zero(0x1C) == 0) {
        Actor_DrawByKindF2(&D_00470090);
    }
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_BLEND_OP, 0);
    Lights_SetMode(2);
    flSetRenderState(RS_ZWRITE, 1);
    /* Not in an event scene: the shadows of the players, the computer characters and the enemies. */
    if (D_0048BF88[0] == 0) {
        enemy = gEnemyList;
        npc = gNpcList;
        p = gPlayers;
        for (i = 0; i < 8; i++, p++) {
            if ((p->fadeColor & 0xFF000000) > 0x30000000) {
                draw_object_shadow(p);
            }
        }
        while (npc != NULL) {
            if ((npc->fadeColor & 0xFF000000) > 0x30000000) {
                draw_object_shadow(npc);
            }
            npc = npc->next;
        }
        while (enemy != NULL) {
            if (enemy->color[3] > 0x30) {
                draw_enemy_shadow(enemy);
            }
            enemy = enemy->next;
        }
    }
    /* The queued shadows, then the characters, the computer characters and the enemies. */
    Shadow_DrawQueued();
    flSetRenderState(RS_TEX_FILTER, 0);
    set_model_render_defaults();
    Scene_DrawPlayersAndShadows();
    for (i = 0; i < 8; i++) {
        draw_character_and_held_item(&gPlayers[i]);
    }
    flSetRenderState(RS_ZWRITE, 1);
    Npcs_Draw();
    flSetRenderState(RS_ZWRITE, 1);
    Enemies_DrawAll();
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    set_model_render_defaults();
    /* The items lying in the room (f2_func_00564CA0: File 2's RoomItems_DrawAll), the shots and the second list of
       things. */
    f2_func_00564CA0();
    Camera_SendToRenderer();
    Shot_DrawAll();
    Actor_DrawSecondaryList();
    flSetRenderState(RS_ZWRITE, 1);
    /* In an event scene: its 16 characters (D_360104 points at them, 0x11A0 bytes each) that are shown. */
    if (D_0048BF88[0] != 0) {
        u8 *q = D_360104[0];

        if (q != NULL) {
            for (i = 0; i < 16; i++, q += 0x11A0) {
                if (((Character *)q)->active & ((Character *)q)->visible) {
                    Actor_DrawByKindF2(q);
                }
            }
        }
    }
    flSetRenderState(RS_ZWRITE, 1);
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    Lights_SetMode(1);
    /* The effects, the draw callbacks, an empty hook (func_00344AE0, File 2's Ingame_RunEmptyHook), the brightness tint
       (unless the options byte gOptions.unk15, not named yet, is set), the bars and fade. */
    Effect_QueueBothListsF2();
    DrawCb_RunFrame();
    func_00344AE0();
    if (gOptions.unk15 == 0) {
        draw_brightness_overlay();
    }
    set_model_render_defaults();
    Backdrop_DrawBarsAndFade();
    flSetRenderState(RS_BLEND, 1);
}

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

/* Draws one thing by its type: a player (with its lights: Char_SetPulseLight, a game function not named yet, sets them
   up and publish_base_lighting_block puts them back), a computer character or an enemy through their model parts with
   the two nearest lights, the room (type 4), an item (type 8) or a thing with its own model (type 10). Enemy kinds 0x11
   (17, the flat crowd zombies) and 0x25 (37, the low-detail zombies) draw as crowds; kind 0x12 first sets its first
   material's colours (f2_func_0065B660), and 0x16 (22, the Alpha Hunter) sets each part's see-through level as it
   draws. The look-up lists are as in File 1's Actor_DrawByKind (D_003559A0 players, D_00355A40 NPCs, D_00356850 and
   D_0034F680 enemies). File 2's form of Actor_DrawByKind; the frame draw runs it for each thing shown.
   Name: worked out from what it does.

   match: `default: return;`, as the original.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_DrawByKindF2(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    MotionEntry *anim = NULL;
    MotionEntry *tbl;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        /* A player: lit where they stand (its unk82C bone, not named yet); in form 1 with their see-through parts. */
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_003559A0[o->character];
        }
        Char_SetPulseLight(o);
        Model_DrawParts(o, o->unkF4, anim, NULL, o->fadeColor);
        publish_base_lighting_block();
        break;
    case ACTOR_TYPE_NPC:
        /* An NPC: the same, without a tint. */
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_00355A40[o->npcModel];
        }
        Model_DrawParts(o, o->unkF4, anim, NULL, -1);
        break;
    case ACTOR_TYPE_ENEMY:
        /* An enemy: lit where it stands, with its kind's parts list for its form; some kinds draw their own way. */
        flmatGetTrans(m, (void *)o->model->unk828);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (disabled_feature_query_zero(0x38) != 0) {
            draw_actor_node_axes(o);
        }
        if (o->form == 1) {
            tbl = D_00356850[o->kind];
        } else {
            tbl = D_0034F680[o->kind];
        }
        anim = &tbl[((Enemy *)o)->def];
        switch (o->kind) {
        case 0x11:
            CrowdProp_DrawSwayGroup((Enemy *)o, ((Enemy *)o)->def, tbl);
            break;
        case 0x12:
            f2_func_0065B660(o);
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR((Enemy *)o));
            break;
        case 0x16:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))Char_SetPartOpacity, OBJ_COLOR((Enemy *)o));
            break;
        case 0x25:
            LowZombie_DrawCrowd((Enemy *)o, ((Enemy *)o)->def, tbl);
            break;
        default:
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR((Enemy *)o));
            break;
        }
        break;
    case 4:
        draw_room_parts(o);
        break;
    case 10:
        draw_own_model_object(o);
        break;
    case 8:
        select_top_two_eligible_lights((f32 *)o->unk200, o->unk241);
        RoomItem_DrawF2(o);
        break;
    default: return;
    }
}

#pragma push
#pragma optimization_level 4
/* Draws an item lying in the room: each of its bones into place (from the room's object model's poses, D_39B740), then
   its model. Its materials come from the item's root entry in the room's object model when that entry has a list of its
   own; else from the model's own list. File 2's form of RoomItem_Draw; runs every frame for each item shown.
   Name: worked out from what it does.

   match: built at the compiler's level 4, as File 1's RoomItem_Draw.

   Games: File 2 only.
   Versions: Japanese. */
void RoomItem_DrawF2(void *obj) {
    ItemObj *o = obj;
    Slot1468 *t;
    s16 model = o->model;
    s16 i;
    s32 j;
    s16 n;
    s32 g;
    s16 root;
    f32 v[4];
    f32 w[4];
    Mat44 m;
    Mat44 b;

    if (model == -1) {
        return;
    }
    t = (Slot1468 *)&D_39B740;
    n = D_39B740.count[model];
    root = RoomModel_FindRootF2((s16)o->id);
    flmatInit(&m);
    reset_texture_matrix();
    /* Each bone: turn it by the item's rotation, place it at the item, and hand the drawing chip its matrix. */
    for (i = 0; i < n; i++) {
        flmatMul33((f32 *)&m, (f32 *)&o->parts[i], o->mat);
        flmatGetTrans(v, &o->parts[i]);
        v[0] -= o->unk218; /* moved across by the item's unk218 (not named yet) */
        flvecApplyMat33(w, v, o->mat);
        m.m[3][0] = o->pos[0] + w[0];
        m.m[3][1] = o->pos[1] + w[1];
        m.m[3][2] = o->pos[2] + w[2];
        flmatMul(&b, &D_39B740.pose[model][i], &m);
        flSetRenderState((u8)(i + 0x1A), (u32)&b);
    }
    /* The model's materials (the root's picture set first), then draw it. */
    g = ((ModelPart *)t->buf)[model].group;
    if (g != -1 && g != 0) {
        if (D_39B740.sets[root].n != 0) {
            for (j = 0; j < D_39B740.sets[root].n; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[D_39B740.mats[root][j]]);
            }
        } else {
            for (j = 0; j < ((ModelPart *)t->buf)[model].nmats; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[model].mats[j]]]);
            }
        }
        flExecuteClay(((ModelPart *)t->buf)[model].group, 0);
    }
}
#pragma pop

/* Render callback that draws the effect it was given (Effect_Draw). The draw callbacks run it each frame for a queued
   effect.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_DrawCallbackF2(DrawCb *cb) {
    Effect_Draw(cb->arg);
}
