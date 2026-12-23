/* FILE 2 ONLY | engine > drawing > ingame_f2.c */
/* SUBMAIN.BIN, File 2: angle and rotation helpers and a render callback, its own copies of File 1 functions in
   src/engine/drawing/ingame.c and src/engine/maths/geom.c. */
#include "common.h"
#include "model.h"
#include "drawcb.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"
#include "engine_drawing_decls.h"
#include "engine_drawing_f2_decls.h"
#include "enums/actor_type.h"

/* sin of an angle in eighths of a turn (as Angle_SinEighthTurns).
   File 2 only. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00249150 * (f32)(u32)a);
}

/* sin of a 16-bit angle.
   File 2 only. */
f32 Angle_Sin16F2(u16 a) {
    return flSin(kAngleToRadians * (u32)a);
}

/* cos of a 16-bit angle (as Angle_Cos16).
   File 2 only. */
f32 Angle_Cos16F2(u16 a) {
    return flCos(kAngleToRadians * (u32)a);
}

/* Rotates m by three 16-bit angles (File 2's copy of Mtx_RotAnglesZYX).
   File 2 only. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* A rotation matrix from three 16-bit angles (File 2's copy of Mtx_SetAngles).
   File 2 only. */
void Mtx_SetAnglesF2(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}

/* Draws one in-game frame, File 2's form of Ingame_RenderFrame: the shadows of players, partners and enemies (only of
   those more than 0x30 opaque), the characters and what they hold, shots, effects, the draw callbacks, the
   brightness tint and the bars and fade.
   File 2 only. */
void Ingame_RenderFrameF2(void) {
    s8 i;
    Enemy *enemy;
    Character *p;
    Npc *npc;
    s32 area;

    begin_render_pass_once();
    area = gOptions.workMemory + 0x2BF000;
    D_0023BCC4 = (u32)((u8 *)area + 0x10000);
    D_0023BCC8 = 0;
    memset((void *)D_0023BCC4, 0, 0x6000);
    D_0023BCC0 = 0;
    Lights_SetMode(0);
    Camera_SendToRenderer();
    Render_GetState(0xE);
    Lights_SetMode(1);
    flSetRenderState(0x6C, 1);
    if (D_00470090.active != 0 && D_00470090.visible != 0 && disabled_feature_query_zero(0x1C) == 0) {
        Actor_DrawByKindF2(&D_00470090);
    }
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    Lights_SetMode(2);
    flSetRenderState(0x6C, 1);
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
    Shadow_DrawQueued();
    flSetRenderState(0x63, 0);
    set_model_render_defaults();
    draw_online_players_and_shadows();
    for (i = 0; i < 8; i++) {
        draw_character_and_held_item(&gPlayers[i]);
    }
    flSetRenderState(0x6C, 1);
    Npcs_Draw();
    flSetRenderState(0x6C, 1);
    Enemies_DrawAll();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    set_model_render_defaults();
    f2_func_00564CA0();
    Camera_SendToRenderer();
    Shot_DrawAll();
    Actor_DrawSecondaryList();
    flSetRenderState(0x6C, 1);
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
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    Lights_SetMode(1);
    Effect_QueueBothListsF2();
    DrawCb_RunFrame();
    func_00344AE0();
    if (gOptions.unk15 == 0) {
        draw_brightness_overlay();
    }
    set_model_render_defaults();
    Backdrop_DrawBarsAndFade();
    flSetRenderState(0x5E, 1);
}

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

/* Draws one object by its kind, File 2's form of Actor_DrawByKind: players (between func_0068FD80 and
   publish_base_lighting_block), NPCs and enemies through their model parts with their lights, the room and items
   through their own routines, and objects with their own model (type 10) through draw_own_model_object.
   File 2 only. */
/* match: `default: return;` keeps the compiler from filling the branches' delay slots, as in the original. */
void Actor_DrawByKindF2(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    MotionEntry *anim = NULL;
    MotionEntry *tbl;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_003559A0[o->character];
        }
        func_0068FD80(o);
        Model_DrawParts(o, o->unkF4, anim, NULL, o->fadeColor);
        publish_base_lighting_block();
        break;
    case ACTOR_TYPE_NPC:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_00355A40[o->npcModel];
        }
        Model_DrawParts(o, o->unkF4, anim, NULL, -1);
        break;
    case ACTOR_TYPE_ENEMY:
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
        func_00345770(o);
        break;
    default: return;
    }
}

/* Render callback: runs Effect_Draw on the callback's argument.
   File 2 only. */
void Effect_DrawCallbackF2(DrawCb *cb) {
    Effect_Draw(cb->arg);
}
