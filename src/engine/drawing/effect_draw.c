// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > drawing > effect_draw.c */
/* The drawing of one effect (a visual effect: a spark, a splash of blood, smoke, a flash). It stands in a file of its
   own because the original compiled it with no prototype (the line that tells the compiler a function's types) for
   get_pitch_between_points and get_yaw_between_points in sight: Effect_Draw uses their answers as plain whole numbers,
   with no mask, while every caller that sees the prototypes (ingame.c, through angles_between_points.h) masks the
   16-bit angles they return. So this file must not include that header.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "world_state.h"
#include "options.h"
#include "camera.h"
#include "room.h"
#include "object.h"
#include "system.h"
#include "game.h"
#include "drawcb.h"
#include "vu0.h"
#include "effect.h"
#include "collection_f2.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_starting_up_decls.h"
#include "game_rooms_lights_decls.h"
#include "ingame_decls.h"
#include "effect_draw.h"

#pragma push
/* match: level 4 (it keeps 0.0f in a saved float register across the calls, as the original) */
#pragma optimization_level 4
/* Draws one effect, each frame it is on screen: the right part of its model (for its current animation frame, or a
   fixed part when flag 0x4000 is set), with its colour and see-through level, its picture's scrolling, and its place,
   turn and size. The effect drawing callbacks (Effect_DrawCallback, and File 2's own and room items) run it.

   Flags (e->flags): 0x40 own colour; 0x80 own see-through level; 0x200 its picture scrolls; 0x400 another blend (how
   its colours mix with what is behind); 0x800 always faces the camera (0x1000: turns only round the upright line, so it
   stays standing); 0x4000 a fixed part, placed in the room's space; 0x8000 drawn; 0x10000 does not hide what is drawn
   behind it later (no depth write: the depth note is the distance the graphics chip keeps per dot to hide what is
   behind). 0x10000 counts only for parts without 0x4000: fixed room parts are drawn as they are.

   Step map: set up the lights, the picture's scrolling and the blend; pick the model part; its colour and materials
   (the surface settings of each picture); work out its matrix (the numbers that place, turn and size it), facing the
   camera when asked; then draw it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_Draw(void *e0) {
    EffDraw *e = e0;
    EffDef *def;
    s16 k;
    s32 i;
    EffModel *md;
    s32 rx;
    s32 ry;
    s32 turn;           /* the second turn's angle; kept apart from rx and ry so the code builds the same bytes */
    s32 col;
    f32 p[3];
    f32 cam[3];
    f32 w[3];
    f32 d[3];
    f32 v[4];
    Mat44 m;
    Mat44 m2;
    Mat44 m3;
    EffMat mat;

    /* Lights on; no picture scrolling yet; see-through pixels are left out. */
    Lights_SetMode(1);
    reset_texture_matrix();
    def = e->def;
    md = (EffModel *)def->model;
    flmatInit(&m);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, (u32)NULL);
    /* A scrolling picture: move, turn and size the picture on the model (0x200). */
    if (e->flags & 0x200) {
        flmatMakeTrans(&m3, e->uv[0] + e->uvOfs[0], e->uv[1] + e->uvOfs[1], 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, e->uvRot);
        flmatScaleFactor33(&m3, e->uvScale[0], e->uvScale[1], 1.0f);
    } else {
        flmatMakeTrans(&m3, 0.0f, 0.0f, 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, 0.0f);
    }
    flSetRenderState(RS_UV_MTX, (u32)&m3);
    /* How its colours mix with what is behind it. */
    if (e->flags & 0x400) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    /* Only an effect that is on, seen and marked to draw (0x8000). */
    if (e->active != 0 && e->visible != 0 && (e->flags & 0x8000)) {
        if (e->flags & 0x4000) {
            k = e->part;
        } else {
            /* The frame's part numbers (a table of 16 per frame). match: read through the cast, as the original
               adds the places in that order. */
            k = ((s16 (*)[16])((EffModel *)def->model)->frameParts)[e->frame][e->part];
        }
        /* The part has a model: its colour (its own with 0x4000 and 0x40, else full white). */
        if (md->parts[k].model != -1 && md->parts[k].model != 0) {
            if ((e->flags & 0x4000) && (e->flags & 0x40)) {
                col = (u32)(255.0f * e->col[3]) << 24;
                col |= (u32)(255.0f * e->col[0]) << 16;
                col |= (u32)(255.0f * e->col[1]) << 8;
                col |= (u32)(255.0f * e->col[2]);
            } else {
                col = -1;
            }
            /* A part with its own drawing settings (unk88, not named yet) applies them now. */
            if (md->parts[k].unk88 != 0) {
                apply_part_render_state(&md->parts[k], &col);
            }
            /* Each picture's material, with the effect's own see-through level (0x80) and colour (0x40). */
            for (i = 0; i < md->parts[k].nTex; i++) {
                memcpy(&mat, gMaterials[md->materialIds[md->parts[k].tex[i]]], 0x4C);
                if (e->flags & 0x80) {
                    mat.col[3] = e->col[3];
                }
                if (e->flags & 0x40) {
                    mat.col[0] = e->col[0];
                    mat.col[1] = e->col[1];
                    mat.col[2] = e->col[2];
                }
                flSetRenderState((u8)(i + 0x3A), (u32)&mat);
                if (mat.tex != 0) {
                    bind_render_resource_in_arrays(md->parts[k].model, i, mat.tex);
                }
            }
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            if (e->flags & 0x4000) {
                /* Room-space part: facing the camera (0x800), upright (0x1000), or following what it is tied to. */
                if (e->flags & 0x800) {
                    if (e->flags & 0x1000) {
                        flmatGetTrans(p, e->mtx);
                        flmatCopy(&m2, e->mtx);
                        flmatSetTrans(&m2, 0.0f, 0.0f, 0.0f);
                    } else {
                        if (e->mtx != NULL) {
                            flmatGetTrans(p, e->mtx);
                        }
                        flmatInit(&m2);
                        cam[0] = gCameraPos[0];
                        cam[1] = gCameraPos[1];
                        cam[2] = gCameraPos[2];
                        /* The angles up and round from the effect to the camera (0x10000 a full turn). match: the
                           two angle functions are used without their declarations, as in the original. */
                        rx = 0x10000 - get_pitch_between_points(p, cam);
                        ry = get_yaw_between_points(p, cam);
                        flmatRotX33(&m2, flConvertStoR((u16)rx));
                        flmatRotY33(&m2, flConvertStoR((u16)ry));
                    }
                } else if (e->mtx != NULL) {
                    flmatCopy(&m2, e->mtx);
                    flmatGetTrans(p, &m2);
                    flmatSetTrans(&m2, 0.0f, 0.0f, 0.0f);
                } else {
                    flmatInit(&m2);
                }
                /* Its size, turn and place, then the place of what it follows. */
                flmatInit(&m);
                flmatScaleVector33((f32 *)&m, e->scale);
                Mtx_RotAngles(e->rot[0], e->rot[1], e->rot[2], &m);
                flmatMul33_2(&m, &m2);
                add_matrix_translation_xyz(&m, e->pos[0], e->pos[1], e->pos[2]);
                add_matrix_translation_xyz(&m, p[0], p[1], p[2]);
                /* Upright and facing the camera: turn it round the upright line only, towards the camera. */
                if ((e->flags & 0x800) && (e->flags & 0x1000)) {
                    flmatInvert(&m3, &m);
                    flmatGetTrans(v, &m);
                    /* The direction from the effect to the camera. match: written through a cast so the code builds
                       the same bytes as the original. */
                    ((f32 *)d)[0] = gCameraPos[0] - v[0];
                    ((f32 *)d)[1] = gCameraPos[1] - v[1];
                    ((f32 *)d)[2] = gCameraPos[2] - v[2];
                    flvecApplyMat33(w, d, (f32 *)&m3);
                    d[0] = d[1] = d[2] = 0.0f;     /* from the origin */
                    turn = get_yaw_between_points(d, w);
                    flmatInit(&m3);
                    flmatRotY33(&m3, flConvertStoR((u16)turn));
                    flmatGetTrans(d, &m);
                    flmatMul33_2(&m3, &m);
                    flmatCopy(&m, &m3);
                    flmatSetTrans(&m, d[0], d[1], d[2]);
                }
            } else {
                /* Not a room-space part: facing the camera (the view turned back), or following its matrix. */
                flmatInit(&m);
                if (e->flags & 0x800) {
                    flmatInvert(&m2, (Mat44 *)&gViewMatrix);
                    if (e->mtx != NULL) {
                        flmatGetTrans(p, e->mtx);
                    }
                } else if (e->mtx == NULL) {
                    flmatInit(&m2);
                } else {
                    flmatCopy(&m2, e->mtx);
                    flmatGetTrans(p, &m2);
                }
                flmatScaleVector33((f32 *)&m, e->scale);
                Mtx_RotAngles(e->rot[0], e->rot[1], e->rot[2], &m);
                flmatMul33_2(&m, &m2);
                add_matrix_translation_xyz(&m, e->pos[0], e->pos[1], e->pos[2]);
                add_matrix_translation_xyz(&m, p[0], p[1], p[2]);
            }
            /* Room-space parts are moved by the room's offset (D_00470910: the room's own place in the world). */
            if (e->flags & 0x4000) {
                flmatAddTrans2(&m, D_00470910);
            }
            flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
            /* The lights it takes, for the effect's light set (e->unk238, not named yet); the second value is 1 for a
               part whose unk90[0] (not named yet) is 2, else 0. Then draw it (with no depth write for 0x10000). */
            if (md->parts[k].unk90[0] == 2) {
                route_global_light_publication(e->unk238, 1);
            } else {
                route_global_light_publication(e->unk238, 0);
            }
            if (!(e->flags & 0x4000)) {
                if (e->flags & 0x10000) {
                    flSetRenderState(RS_ZWRITE, (u32)NULL);
                    flExecuteClay(md->parts[k].model, 0);
                    flSetRenderState(RS_ZWRITE, 1);
                } else {
                    flSetRenderState(RS_ZWRITE, 1);
                    flExecuteClay(md->parts[k].model, 0);
                }
            } else {
                flExecuteClay(md->parts[k].model, 0);
            }
        }
    }
}
#pragma pop
