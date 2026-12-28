// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > drawing > ingame.c */
/* In-game drawing: the camera, the drop shadows under characters, and the drawing of the room, the characters, items
   and effects each frame. Start with Ingame_RenderFrame, which draws one in-game frame in order. Words such as matrix,
   packet, GS and VU are in docs/GLOSSARY.md. "Render state" is one of the drawing library's settings (blend, depth,
   textures); flSetRenderState changes one. "Sorted" parts are see-through or glowing parts, held back and drawn last,
   farthest first, so things behind them still show.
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
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_rooms_lights_decls.h"
#include "angles_between_points.h"
#include "enums/actor_type.h"

/* SUBMAIN.BIN: setting up the in-game screen. */

extern u32 gShadowQueueCount;           /* drop shadows queued this frame (gShadowQueue) */

/* Empties the list of drop shadows to draw this frame (a drop shadow is the dark shape a character casts on the floor).
   Runs when the in-game screen or a message screen starts drawing (Ingame_StartDrawing, MsgScreen_StartDrawing).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_shadow_queue(void) {
    gShadowQueueCount = 0;
}

extern f32 kFovWhenZero;          /* 0.001 */
extern f32 D_00239D44;          /* pi / 180 */
extern f32 kAspect4By3;          /* 4 / 3 */

void Camera_SendToRenderer(void);
void Mat_InvertRigid(Mat44 *m);

f32 flConvertStoR(u32 a);

void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* Turns the matrix m by three angles in the game's units (0x10000 is a full turn): about the left-right line, then
   up-down, then front-back. The matrix holds where a thing is and which way it faces; it is changed in place. A matrix
   is a 4 by 4 table of numbers that holds a thing's place and facing. Used across the game to turn models, bones and
   effects (31 places).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotXYZ33(m, x, y, flConvertStoR((u16)rz));
}


void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* As Mtx_RotAngles, but replaces m's turn instead of adding to it. Used across the game to set the facing of
   characters, effects and puzzle pieces (130 places).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}


#ifndef VERSION_F2
/* As Mtx_RotAngles, but turns about the front-back line first, then up-down, then left-right ("ZYX"). ZYX names the
   order of the three turns. Used to turn an effect's parts (Effect_BuildPartMatrix, Effect_SamplePartPose).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}
#endif


extern f32 kEpsilon;          /* (the least that counts) */

/* Copies the direction v to out, setting each of its three numbers to 0 when it is smaller than kEpsilon. This stops
   rounding errors leaving a tiny tilt. kEpsilon is 0.001. Rounding errors are the small mistakes left when the console
   stores a number with too few digits. Used by the collision code (Coll_SphereVsTriangle).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Vec3_ZeroTinyParts(Vec3 *out, Vec3 *v) {
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    if (flAbs(v->x) < kEpsilon) {
        out->x = 0.0f;
    }
    if (flAbs(v->y) < kEpsilon) {
        out->y = 0.0f;
    }
    if (flAbs(v->z) < kEpsilon) {
        out->z = 0.0f;
    }
}

/* Moves the camera and points it. The camera moves by its move step, turned the way it faces (angX, angY); then it
   looks at a point aimDist ahead. Last, it hands the camera to the drawing library. Runs every frame the online screens
   move their own camera (update_camera).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Camera_MoveAndAim(void) {
    Vec3 v;
    Mat44 m;

    /* Turn the move step the way the camera faces, then move the camera by it. */
    flmatInit(&m);
    Mtx_RotAngles(gCamera.angX, gCamera.angY, 0, &m);
    flvecApplyMat33(&v.x, &gCamera.move.x, m.m[0]);
    gCamera.pos.x += v.x;
    gCamera.pos.y += v.y;
    gCamera.pos.z += v.z;
    /* The point it looks at: aimDist straight ahead, turned the same way. */
    v.x = v.y = 0.0f;
    v.z = -gCamera.aimDist;
    flvecApplyMat33(&gCamera.target.x, &v.x, m.m[0]);
    gCamera.target.x += gCamera.pos.x;
    gCamera.target.y += gCamera.pos.y;
    gCamera.target.z += gCamera.pos.z;
    Camera_SendToRenderer();
}

/* Makes the view matrix (gViewMatrix): the matrix that turns the world into what the camera sees. It is built from the
   camera's place, the point it looks at, its up direction and its roll. Runs each time the camera is handed to the
   drawing library (Camera_SendToRenderer).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void build_view_matrix(void) {
    Vec3 dir;
    Mat44 look;
    Mat44 rot;

    /* The camera's roll (tilt about the line it looks along). */
    flmatInit(&rot);
    Mtx_RotAngles(0, 0, gCamera.roll, &rot);
    /* The direction from what it looks at back to the camera, with the camera's place. */
    dir.x = -(gCamera.target.x - gCamera.pos.x);
    dir.y = -(gCamera.target.y - gCamera.pos.y);
    dir.z = -(gCamera.target.z - gCamera.pos.z);
    Mat_MakeBasisZAxisZY(&look, &dir, &gCamera.up);
    look.m[3][3] = 1.0f;
    look.m[3][0] = gCamera.pos.x;
    look.m[3][1] = gCamera.pos.y;
    look.m[3][2] = gCamera.pos.z;
    /* Roll and place together, then undone (Mat_InvertRigid gives the matrix that does the opposite turn and move): the
       camera's own place, undone, turns the world into what the camera sees. */
    flmatMul(&gViewMatrix, &rot, &look);
    Mat_InvertRigid(&gViewMatrix);
}

/* Hands the camera to the drawing library: the lens (field of view, near and far limits, a 4:3 screen) and the view
   matrix. Runs whenever the camera changes, and several times a frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Camera_SendToRenderer(void) {
    /* No field of view yet: use the tiny default (kFovWhenZero, 0.001 degrees). */
    if (gCamera.fov == 0.0f) {
        gCamera.fov = kFovWhenZero;
    }
    /* The screen is 512 dots wide when the options byte gOptions.unkF (not named yet; the narrow screen setting) is
       set, else 640. */
    if (gOptions.unkF != 0) {
        gCamera.width = 0x200;
    } else {
        gCamera.width = 0x280;
    }
    /* The lens, in matrix slot 0x20 (the projection's slot): D_00239D44 (pi / 180) turns the field of view from degrees
       into radians. */
    flmatrMakeProjection(0x20, gCamera.far, gCamera.near, D_00239D44 * gCamera.fov, kAspect4By3);
    flSetRenderState(RS_ORTHO, (u32)&gCamera);
    build_view_matrix();
    flSetRenderState(RS_VIEW_MTX, (u32)&gViewMatrix);
}

#include "ingame_decls.h"
/* Puts the camera back to its starting values: 500 units back from the middle of the room, looking at it, upright, with
   a 27 degree field of view. Then hands it to the drawing library. Runs when the in-game screen starts.

   match: the values are written in an order that builds the original's bytes; the original's own order of these
   lines is not known.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Camera_SetDefaults(void) {
    /* The point it looks at, its place, its move step and its angles. */
    gCamera.target.z = 0;
    gCamera.target.y = 0;
    gCamera.target.x = 0;
    gCamera.aimDist = 500.0f;
    gCamera.pos.z = 500.0f;
    gCamera.pos.y = 0;
    gCamera.pos.x = 0;
    gCamera.move.z = 0;
    gCamera.move.y = 0;
    gCamera.move.x = 0;
    gCamera.roll = 0;
    gCamera.angY = 0;
    gCamera.angX = 0;
    /* unk48 (not named yet): a second direction set to straight up, as up is. */
    gCamera.unk48.x = 0;
    gCamera.unk48.y = 1.0f;
    gCamera.unk48.z = 0;
    gCamera.up.x = 0;
    gCamera.up.y = 1.0f;
    gCamera.up.z = 0;
    /* The lens: 27 degrees, seeing from 1 to 50000 units away. */
    gCamera.fov = 27.0f;
    gCamera.far = 50000;
    gCamera.near = 1.0f;
    /* Four camera values not named yet (unk14, unk0, unk4, unk10): 1, 0, 0 and 0. */
    gCamera.unk14 = 1.0f;
    gCamera.unk0 = 0;
    gCamera.unk4 = 0;
    gCamera.unk10 = 0;
    /* The screen: 448 pixels high, 512 or 640 wide. */
    gCamera.height = 0x1C0;
    if (gOptions.unkF != 0) {
        gCamera.width = 0x200;
    } else {
        gCamera.width = 0x280;
    }
    /* The same test and lens as Camera_SendToRenderer (D_00239D9C 0.001, D_00239DA0 4 / 3). fov was just set to 27, so
       the test never changes it. */
    if (gCamera.fov == 0.0f) {
        gCamera.fov = D_00239D9C;
    }
    flmatrMakeProjection(0x20, gCamera.far, gCamera.near, D_00239D44 * gCamera.fov, D_00239DA0);
    flSetRenderState(RS_ORTHO, (u32)&gCamera);
    Camera_SendToRenderer();
}

void register_unique_render_callback_up(void (*fn)(void));
void Ingame_RenderFrame(void);

/* Gets the in-game screen ready to draw: clears the last screen's per-frame jobs and shadows, has Ingame_RenderFrame
   run each frame, starts the message list and resets the camera. Runs when play starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Ingame_StartDrawing(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    register_unique_render_callback_up(Ingame_RenderFrame);
    start_message_queue();
    Camera_SetDefaults();
}

/* Once a frame while in game: everything is drawn from here. */

typedef struct DrawObj {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x1C - 2];
    struct DrawObj *next; /* 0x1C */
} DrawObj;

extern u32 gSortedPartArea;     /* the sorted parts held back this frame (SortedPart), in the work memory */
extern s32 gSortedPartCount;    /* how many are held back (at most 256) */
extern u8 gGlowPass;            /* the glow pass (0-7) */
extern DrawObj *gEnemyList;     /* (GAME.BIN) objects of 0xD90 bytes in use */
extern DrawObj *gNpcList;     /* (GAME.BIN) objects of 0x1170 bytes in use */
#ifdef VERSION_F1_PAL
#define PLAYER_SIZE 0x10F0
#else
#define PLAYER_SIZE 0x10E0
#endif
extern s8 D_0048BF88[];

s32 disabled_feature_query_zero(s32 slot);
void Actor_DrawByKind(void *obj);
void draw_object_shadow(void *obj);
void draw_enemy_shadow(void *obj);
void Shadow_DrawQueued(void);
void set_model_render_defaults(void);
void Scene_DrawPlayersAndShadows(void);
void draw_character_and_held_item(void *obj);
void Ingame_RunEmptyHook(void);

#include "ingame_decls.h"
#include "game_player_decls.h"
#ifdef VERSION_F1_PAL
#define SKIN_WORK_AREA 0x3BF000
#else
#define SKIN_WORK_AREA 0x2BF000
#endif
/* Draws one in-game frame, once a frame while playing: everything the player sees in a room. The order matters: the
   room first, then the shadows, then the characters, then see-through things, then the screen-wide tints on top.

   Steps: the room; the drop shadows; the characters and what they hold; NPCs (people who are not players), enemies,
   items, shots; an event scene's things; effects; the brightness tint, the black bars and the fade.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Ingame_RenderFrame(void) {
    s8 i;
    DrawObj *enemy;
    u8 *p;
    DrawObj *npc;
    s32 area;

    /* Start the frame. The sorted parts' list goes in the work memory, 64 KiB in. */
    begin_render_pass_once();
    /* match: the two offsets are added one after the other, as the original does. */
    area = gOptions.workMemory + SKIN_WORK_AREA;
    gSortedPartArea = (u32)((u8 *)area + 0x10000);
    gSortedPartCount = 0;
    memset((void *)gSortedPartArea, 0, 0x6000);
    gGlowPass = 0;
    /* Hand the camera over with the room's lights. */
    Lights_SetMode(0);
    Camera_SendToRenderer();
    Render_GetState(0xE); /* reads setting 0xE (RS_COLOR) and throws the answer away */
    Lights_SetMode(1);
    flSetRenderState(RS_ZWRITE, 1);
    /* Draw the room itself (D_00470090, the room's record; disabled_feature_query_zero is a debug switch, always
       off). */
    if (D_00470090.active != 0 && D_00470090.visible != 0 && disabled_feature_query_zero(0x1C) == 0) {
        Actor_DrawByKind(&D_00470090);
    }
    /* Normal see-through blending from here. */
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_BLEND_OP, 0);
    Lights_SetMode(2);
    flSetRenderState(RS_ZWRITE, 1);
    /* No event scene playing (D_0048BF88 is cleared when one ends): drop shadows of the 8 players, the NPCs and the
       enemies. */
    if (D_0048BF88[0] == 0) {
        enemy = gEnemyList;
        npc = gNpcList;
        p = gPlayers[0];
        for (i = 0; i < 8; i++, p += PLAYER_SIZE) {
            draw_object_shadow(p);
        }
        while (npc != NULL) {
            draw_object_shadow(npc);
            npc = npc->next;
        }
        while (enemy != NULL) {
            draw_enemy_shadow(enemy);
            enemy = enemy->next;
        }
    }
    /* Draw the shadows queued so far, then an event scene's players and their shadows. */
    Shadow_DrawQueued();
    set_model_render_defaults();
    Scene_DrawPlayersAndShadows();
    /* Each player, with what they hold. */
    for (i = 0; i < 8; i++) {
        draw_character_and_held_item(gPlayers[i]);
    }
    flSetRenderState(RS_ZWRITE, 1);
    /* Then the NPCs, the enemies, the items lying in the room and the shots. */
    Npcs_Draw();
    flSetRenderState(RS_ZWRITE, 1);
    Enemy_DrawAll();
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    set_model_render_defaults();
    RoomItems_DrawAll();
    Camera_SendToRenderer();
    Shot_DrawAll();
    Actor_DrawSecondaryList();
    flSetRenderState(RS_ZWRITE, 1);
    /* In an event scene: its 16 things (D_00360104 points at them, 0x11A0 bytes each), those in use and shown. */
    if (D_0048BF88[0] != 0) {
        p = D_00360104[0];
        if (p != NULL) {
            for (i = 0; i < 16; i++, p += 0x11A0) {
                if (((DrawObj *)p)->active & ((DrawObj *)p)->visible) {
                    Actor_DrawByKind(p);
                }
            }
        }
    }
    flSetRenderState(RS_ZWRITE, 1);
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    Lights_SetMode(1);
    /* Effects, then every draw job queued this frame (the sorted parts come out here). */
    Effect_QueueBothLists();
    DrawCb_RunFrame();
    Ingame_RunEmptyHook();
    /* The brightness setting's tint (unless the options byte gOptions.unk15, not named yet, is set), then the black
       bars and the fade. */
    if (gOptions.unk15 == 0) {
        Brightness_DrawTint();
    }
    Backdrop_DrawBarsAndFade();
    flSetRenderState(RS_BLEND, 1);
}

/* Drawing one object by its type (the player, enemies, the room...). */

#include "model.h"
#include "game_rooms_lights_decls.h"

/* A part queued for sorted drawing (0x60 bytes, gSortedPartArea, gSortedPartCount of them). */
typedef struct {
    void *obj;          /* 0x00 */
    Slot1468 *model;    /* 0x04 */
    s32 part;           /* 0x08 */
    u8 env;             /* 0x0C: environment mapped */
    u8 glow;            /* 0x0D: the glow pass (gGlowPass) */
    u8 padE[2];
    Mat44 m;            /* 0x10 */
    f32 envU;           /* 0x50 */
    f32 envV;           /* 0x54 */
    s32 unk58;          /* 0x58 */
    u8 pad5C[4];
} SortedPart;

#define SORTED (((SortedPart *)gSortedPartArea)[gSortedPartCount])

extern MotionEntry D_003559A0[];

void Model_DrawParts(void *obj, u8 *shown, MotionEntry *anim, void (*extra)(void *, s32), u32 color);
#include "crowd_draw.h"
void draw_room_parts(void *obj);
void draw_own_model_object(void *obj);
void RoomItem_Draw(void *obj);
#include "item.h"
#include "engine_models_and_animation_decls.h"
#include "game_rooms_lights_decls.h"
#include "shared_decls.h"

#include "ingame_decls.h"
#pragma push
#pragma optimization_level 4
/* Draws one item lying in the room. Each of its bones (moving parts) is placed from the item's place and turn and its
   own pose; then its model is drawn with its materials. Does nothing when the item has no model (-1). Runs every frame
   for each item shown in the room, and for the item screen's model.

   match: built at the compiler's level 4 while the file is at level 3, as the original.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RoomItem_Draw(void *obj) {
    ItemObj *o = obj;
    Slot1468 *t;
    s16 model = o->model;
    s16 i;
    s32 j;
    s16 n;
    s32 g;
    f32 v[4];
    f32 w[4];
    Mat44 m;
    Mat44 b;

    if (model == -1) {
        return;
    }
    /* D_0039A3D0: the room's object model, which holds each item's bones and poses. */
    t = (Slot1468 *)&D_0039A3D0;
    n = D_0039A3D0.count[model];
    /* Place each bone: turned the item's way, at the item's place. */
    flmatInit(&m);
    reset_texture_matrix();
    for (i = 0; i < n; i++) {
        flmatMul33((f32 *)&m, (f32 *)&o->parts[i], o->mat);
        flmatGetTrans(v, &o->parts[i]);
        v[0] -= o->unk218; /* moved across by the item's unk218 (not named yet) */
        flvecApplyMat33(w, v, o->mat);
        m.m[3][0] = o->pos[0] + w[0];
        m.m[3][1] = o->pos[1] + w[1];
        m.m[3][2] = o->pos[2] + w[2];
        flmatMul(&b, &D_0039A3D0.pose[model][i], &m);
        flSetRenderState((u8)(i + 0x1A), (u32)&b);
    }
    /* Hand over the model's materials, then draw it. */
    g = ((ModelPart *)t->buf)[model].group;
    if (g != -1 && g != 0) {
        for (j = 0; j < ((ModelPart *)t->buf)[model].nmats; j++) {
            flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[model].mats[j]]]);
        }
        flExecuteClay(((ModelPart *)t->buf)[model].group, 0);
    }
}
#pragma pop

void apply_part_render_state(RoomPart *p, s32 *a);
/* Answers where glow pass n keeps its 8 KiB of work memory (0xFF: the pass running now); 0 for pass 8 or more. A
   skinned model (one whose surface bends with its bones) keeps its bones' matrices there while it is drawn
   (flSetSkinTransMatrixList); each model drawn with glowing parts moves on to the next pass (gGlowPass), so each gets
   its own block.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Model_GetSkinWorkArea(u8 n) {
    n = n == 0xFF ? gGlowPass : n;
    if (n >= 8) {
        return 0;
    }
    return gOptions.workMemory + SKIN_WORK_AREA + (n << 13);
}

void set_model_render_defaults(void);
void get_env_map_offsets(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
void set_env_map_texture_matrix_at(f32 *pos, s16 *rot, f32 *m);
void flSetSkinTransMatrixList(s32 h, u32 a);

extern f32 D_00239CEC;
extern f32 D_00239D38;
extern f32 gFixedCameraEye[3];       /* the fixed camera's eye */
extern f32 gFixedCameraTarget[3];       /* its target */
extern f32 gFixedCameraUp[3];       /* its up */

/* Sets a fixed view: a lens of its own (D_00239CEC the field of view and D_00239D38 the screen's shape, both from the
   game's data; seeing from 1 to 50,000 units, in matrix slot 0x20) and a camera at gFixedCameraEye looking at
   gFixedCameraTarget. Runs when the item screen shows an item's model (draw_item_screen_item_model).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Camera_SetFixedView(void) {
    Mat44 m;

    flmatrMakeProjection(0x20, (f32)50000, 1.0f, D_00239CEC, D_00239D38);
    flmatMakeLookAt(&m, gFixedCameraEye, gFixedCameraTarget, gFixedCameraUp);
    flSetRenderState(RS_VIEW_MTX, (u32)&m);
}
extern u8 gMaterials[][0x4C];
void draw_sorted_part(DrawCb *cb);
void draw_sorted_skinned_part(DrawCb *cb);

#include "ingame_decls.h"
#pragma push
/* match: level 4 (the file's level 3 gives other code throughout) */
#pragma optimization_level 4
/* Draws a character's or enemy's model, part by part. Parts that are hidden or have nothing to draw are skipped.
   See-through and glowing parts (listed in anim) are not drawn here: each is noted in the sorted parts' list (at most
   256 a frame) to be drawn last, farthest first. The rest are drawn now with their materials and lighting; shiny parts
   get a reflection (an "environment map": a picture of the surroundings slid across the surface as it turns).
   In: obj, the thing; shown, one byte per part (0: hidden); anim, its see-through and glow lists, or NULL; extra, a
   function run after each part, or NULL; color, the tint. Runs every frame for each character, NPC and enemy shown
   (Actor_DrawByKind).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Model_DrawParts(void *obj, u8 *shown, MotionEntry *anim, void (*extra)(void *, s32), u32 color) {
    DrawObjFull *o = obj;
    s32 i;
    MotionEntry *an = anim;     /* a copy of anim, kept so the code builds the same bytes */
    Slot1468 *model = (Slot1468 *)o->model;
    Mat44 m;
    f32 pos[4];
    s32 h;
    u8 glowed;
    s32 k;
    FlBone *b;
    PartXf *xf;

    /* Start with no texture slide and normal blending. */
    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
    flSetRenderState(RS_BLEND, 0x32);
    glowed = 0;
    /* Hand over the bones (the skin follows them). */
    h = Model_GetSkinWorkArea(0xFF);
    /* unk818 (not named yet): a list of bone matrices for each part, 0x42 words apart; without it the model uses one
       bone set for all parts. */
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(h, *model->blocks);
    } else {
        flSetSkinTrans((FlBone *)*model->blocks);
    }
    for (i = 0; i < model->nparts; i++) {
        /* Skip parts with nothing to draw, or hidden. */
        if (((ModelPart *)model->buf)[i].group == -1) {
            continue;
        }
        if (((ModelPart *)model->buf)[i].group == 0 || shown[i] == 0) {
            continue;
        }
        /* A see-through part: note it, with its place, for later. */
        if (an != NULL && an->alpha <= i && i < an->alpha + an->nalpha) {
            if (gSortedPartCount >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            xf = an->alphaXf;
            SORTED.m = *(Mat44 *)((FlBone **)model->blocks)[xf[i - an->alpha].bone];
            flvecApplyMat33(pos, xf[i - an->alpha].v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (an->env <= i && i < an->env + an->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_part, &SORTED, pos);
            gSortedPartCount++;
            continue;
        }
        /* A glowing part: note it too, with this glow pass. */
        if (an != NULL && an->glow <= i && i < an->glow + an->nglow) {
            if (gSortedPartCount >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            b = ((FlBone **)model->blocks)[an->glowXf[i - an->glow].bone];
            flvecApplyMat33(pos, an->glowXf[i - an->glow].v, b->world[0]);
            pos[0] += b->world[3][0];
            pos[1] += b->world[3][1];
            pos[2] += b->world[3][2];
            pos[3] = 1.0f;
            SORTED.glow = gGlowPass;
            glowed = 1;
            if (an->env <= i && i < an->env + an->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_skinned_part, &SORTED, pos);
            gSortedPartCount++;
            continue;
        }
        /* A plain part: its materials, its lighting and tint. */
        for (k = 0; k < ((ModelPart *)model->buf)[i].nmats; k++) {
            flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[i].mats[k]]]);
        }
        if (((ModelPart *)model->buf)[i].lit) {
            apply_part_render_state((RoomPart *)&((ModelPart *)model->buf)[i], (s32 *)&color);
        } else {
            set_model_render_defaults();
        }
        flSetRenderState(RS_COLOR2, (u32)color);
        /* The shiny parts come together: start the reflection at the first, stop after the last. */
        if (an != NULL && an->nenv != 0) {
            if (an->env == i) {
                set_env_map_texture_matrix_at(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0]);
                flSetRenderState(RS_BLEND, 0x12);
            }
            if (i == an->env + an->nenv) {
                reset_texture_matrix();
                flSetRenderState(RS_BLEND, 0x32);
            }
        }
        if (extra != NULL) {
            extra(o, i);
        }
        if (model->unk818 != NULL) {
            flSetMatrixList(model->unk818 + i * 0x42, h);
        }
        /* Draw the part. */
        flExecuteClay(((ModelPart *)model->buf)[i].group, 0);
    }
    /* The next glowing model gets the next glow pass. */
    if (glowed) {
        gGlowPass++;
    }
}
#pragma pop


#pragma push
#pragma optimization_level 4
/* Notes each part of what a character holds (a weapon, an item) in the sorted parts' list, placed at the character's
   hand bone that anim names for it. They are drawn last, farthest first. Runs every frame for each character holding
   something (draw_character_and_held_item, Npcs_Draw).

   match: built at the compiler's level 4, as the original.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj) {
    DrawObjFull *o = obj;
    Slot1468 *model = (Slot1468 *)(held + 4);
    Slot1468 *body = (Slot1468 *)o->model;
    PartXf *xf;
    MotionEntry *anim = tbl;
    ModelPart *part;
    f32 pos[4];
    s32 i;

    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1) {
            continue;
        }
        if (part->group == 0) {
            continue;
        }
        if (gSortedPartCount < 0x100) {
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            xf = &anim->alphaXf[i];
            SORTED.m = *(Mat44 *)((FlBone **)body->blocks)[xf->bone];
            flvecApplyMat33(pos, xf->v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (anim->env <= i && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->rot[0], ((FlBone **)body->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_part, &SORTED, pos);
            gSortedPartCount++;
        }
    }
}
#pragma pop

#ifdef VERSION_F1_PAL       /* the colour sits 8 bytes further on */
#define COLOR(o) ((o)->color + 8)
#else
#define COLOR(o) ((o)->color)
#endif

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

#include "ingame_decls.h"
/* Draws one thing by its kind: players, NPCs and enemies through their models (lit by the two nearest lights), the room
   through draw_room_parts, items lying in the room, and things with their own model (kind 10). Kinds 3, 5, 6 and 13
   draw nothing here. Runs every frame for each thing shown, from the frame draw (Ingame_RenderFrame).

   The look-up lists, by form: D_003559A0 the players' see-through and glow parts (by character), D_00355A40 the NPCs'
   (by model), D_00356850 and D_0034F680 the enemies' (by kind; the first for form 1). Enemy kinds 0x11 (17, the flat
   crowd zombies) and 0x25 (37, the low-detail zombies) draw as crowds; 0x16 (22, the Alpha Hunter) and 0x1B (27, the
   Leechman) run a step of their own after each part, from the game program (D_005E4800, D_005A04C0). The room is kind
   4, an item 8 (lit at its unk200 place, unk241 its floor kind; not named yet).

   match: the kinds that draw nothing `return`, as the original does.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Actor_DrawByKind(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    MotionEntry *anim = NULL;
    MotionEntry *tbl;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        /* A player: lit where they stand; in form 1 with their see-through parts list. */
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_003559A0[o->character];
        }
        Model_DrawParts(o, o->unkF4, anim, NULL, o->fadeColor);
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
        /* An enemy: lit where it stands, with its kind's parts list for its form. */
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
        anim = &tbl[o->virusHold3];
        /* Some enemy kinds draw in their own way: crowds (0x11, 0x25), and two (0x16, 0x1B) with an extra step per
           part. */
        switch (o->kind) {
        case 0x11:
            CrowdProp_DrawSwayGroup((Enemy *)o, o->virusHold3, anim);
            break;
        case 0x16:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))D_005E4800, OBJ_COLOR(o));
            break;
        case 0x1B:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))D_005A04C0, OBJ_COLOR(o));
            break;
        case 0x25:
            LowZombie_DrawCrowd((Enemy *)o, o->virusHold3, anim);
            break;
        default:
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR(o));
            break;
        }
        break;
    case 3:
        return;
    case 4:
        draw_room_parts(o);
        break;
    case 5:
        return;
    case 6:
        return;
    case 10:
        draw_own_model_object(o);
        break;
    case 8:
        select_top_two_eligible_lights((f32 *)o->unk200, o->unk241);
        RoomItem_Draw(o);
        break;
    case 13:
        return;
    }
}

/* Drawing the room: every shown part of every group with its matrix and textures. */

extern Mat44 gIdentityTextureMatrix;

/* Stops any texture slide: sets the texture matrix to "no change". A texture matrix slides or turns the pictures on a
   model; this one leaves them where they are. Runs before rooms, items, effects and models draw.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_texture_matrix(void) {
    flmatInit(&gIdentityTextureMatrix);
    flSetRenderState(RS_UV_MTX, (u32)&gIdentityTextureMatrix);
}
/* Sets how a part of a model is drawn, from the part's own settings (unk89 to unk8F, not named yet): unk89 and unk8A
   the blend's two factors, unk8B the blend's operation, unk8D a see-through test (when set only fully solid dots, 255,
   are drawn), unk8C the texture smoothing, unk8F whether it hides what is behind it. Its tint comes from a when one is
   given, else plain white. Used for each part that carries its own settings: room parts, effects, models.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void apply_part_render_state(RoomPart *p, s32 *a) {
    flSetRenderState(RS_BLEND, (u32)(p->unk89 | (p->unk8A << 4)));
    flSetRenderState(RS_BLEND_OP, (u32)(p->unk8B << 10));
    if (p->unk8D) {
        flSetRenderState(RS_ALPHA_TEST, 2);
        flSetRenderState(RS_ALPHA_REF, 0xFF);
    } else {
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
    }
    if (a != NULL) {
        flSetRenderState(RS_COLOR2, (u32)*a);
    } else {
        flSetRenderState(RS_COLOR2, (u32)-1);
    }
    flSetRenderState(RS_TEX_FILTER, (u32)(p->unk8C << 16));
    flSetRenderState(RS_ZWRITE, (u32)p->unk8F);
}

/* A room's model slot (at 0x60 in Room): texture slots and parts, as in Slot1468. */
typedef struct {
    u8 unk0[8];
    u16 texId[0x400];   /* 0x008 */
    RoomPart *parts;    /* 0x808 */
} RoomModel;

/* Draws the room: each shown part, group by group. Each group is lit by the lights near it. Each part is drawn at its
   place (or where a moving part has been put), moved by the room's offset, with its textures. Runs every frame, from
   the frame draw (Actor_DrawByKind for the room).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_room_parts(void *obj) {
    Room *r = obj;
    RoomModel *model;
    s32 g;
    s32 j;
    s32 k;
    s32 part;
    u8 *first;
    u8 *count;
    RoomPart *p;
    Mat44 m;

    /* Nothing when the room is hidden. */
    if (r->visible == 0) {
        return;
    }
    model = (RoomModel *)&r->unk20[0x40];
    reset_texture_matrix();
    for (g = 0; g < r->nGroups; g++) {
        /* Light the group from where it is. */
        scan_sixty_four_auxiliary_lights((f32 *)&D_00470090.groupPos[g], D_00470090.groupArg[g]);
#ifdef VERSION_F2_PAL
        for (j = 0; j < r->groupCount[g]; j++) {
            part = r->groupFirst[g] + j;
#else
        first = &r->groupFirst[g];
        count = &r->groupCount[g];
        for (j = 0; j < *count; j++) {
            part = *first + j;
#endif
            /* Skip parts that are not shown (the part's flags: 1 clear, or 0x80 set) or have nothing to draw. */
            if (!(r->partFlags[part] & 1) || (r->partFlags[part] & 0x80)) {
                continue;
            }
            p = &model->parts[part];
            if (p->model == -1 || p->model == 0) {
                continue;
            }
            /* A part that moves (a door, say) has its own matrix; else its fixed one. The moving parts are marked in
               mtxOverride, one on-off digit per part, 32 to a word: part >> 5 picks the word, 1 << (part & 0x1F) the
               digit. */
            if ((r->mtxOverride[part >> 5] & (1 << (part & 0x1F))) && r->partMtxPtr[part] != NULL) {
                m = *r->partMtxPtr[part];
            } else {
                m = r->partMtx[part];
            }
            /* Move it by the room's offset, set its look (when the part has settings of its own: unk88; its tint from
               the room's unk920; both not named yet) and textures, and draw it. */
            flmatAddTrans2(&m, D_00470090.offset);
            flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
            if (model->parts[part].unk88 != 0) {
                apply_part_render_state(&model->parts[part], &r->unk920[part]);
            }
            for (k = 0; k < model->parts[part].nTex; k++) {
                flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[model->texId[model->parts[part].tex[k]]]);
            }
            flExecuteClay(model->parts[part].model, 0);
        }
    }
}

extern u8 D_003AEF74[];         /* (GAME.BIN) */
#ifdef PLATFORM_PC
s8 Zone_IsNearCamera(f32 *pos, s8 range);
#else
s32 Zone_IsNearCamera(f32 *pos, s8 range);  /* as the original declared it here (s8 in GAME.BIN) */
#endif
#ifdef VERSION_F2
s32 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, u8 alive);  /* (File 2, GAME.BIN) */
#endif

/* Queues a character's drop shadow, unless something says not to: it has no shadow, the camera hides it, or it is too
   near the camera. The room's cameras can hide (0) the character you play, (1) the other players, (3) NPCs. Runs every
   frame for each player and NPC, from the frame draw.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_object_shadow(void *obj) {
    DrawObjFull *o = obj;

    /* No shadow when it is not shown or has none. */
    if (!(o->active & o->visible) || o->castsShadow == 0) {
        goto end;
    }
    /* Debug switches 0x14, 0x15, 0x19 and 0x1A, one for each of the four player slots: always off. */
    if (disabled_feature_query_zero(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (disabled_feature_query_zero(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (disabled_feature_query_zero(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (disabled_feature_query_zero(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    /* A player: the camera switch for you (D_003AEF74, the slot of the character you play), or for the others (who also
       cast none near the camera). */
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (o->kind == D_003AEF74[0]) {
            if (gWorldState.cameraSwitch[0] != 0) {
                goto end;
            }
        } else {
            if (gWorldState.cameraSwitch[1] != 0) {
                goto end;
            }
            if (Zone_IsNearCamera(o->pos, 1) != 0) {
                goto end;
            }
        }
    } else if (gWorldState.cameraSwitch[3] != 0 || Zone_IsNearCamera(o->pos, 1) != 0) {
        /* Anyone else: camera switch 3, or near the camera. */
        goto end;
    }
    choose_actor_auxiliary_geometry(o);
end:
    return;
}

#include "enemy.h"

/* Queues an enemy's drop shadow, when it is shown, casts one, the room's camera does not hide enemies (switch 2) and it
   is not too near the camera for its kind (the reach unkC, not named yet, of its kind's form in gThingKinds). Runs
   every frame for each enemy, from the frame draw.

   How the games differ: File 2 asks Camera_IsPointInRangeLongReach, which also knows whether the enemy is alive.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_enemy_shadow(void *obj) {
    DrawObjFull *o = obj;

    if (o != NULL && o->active != 0 && o->visible != 0 && o->castsShadow != 0 && gWorldState.cameraSwitch[2] == 0 &&
#ifdef VERSION_F2
        Camera_IsPointInRangeLongReach(o->pos, gThingKinds[o->kind].defs[o->form].unkC, o->hp > 0) == 0) {
#else
        Zone_IsNearCamera(o->pos, gThingKinds[o->kind].defs[o->form].unkC) == 0) {
#endif
        choose_actor_auxiliary_geometry(o);
    }
}

#include "effect.h"
#include "collection_f2.h"
#include "dog_f1.h"
#include "engine_movies_decls.h"
#include "engine_starting_up_decls.h"

extern f32 gCameraPos[3];       /* the camera */

void build_zyx_rotation_matrix(s32 rx, s32 ry, s32 rz, Mat44 *m);

#pragma push
#pragma optimize_for_size on
/* Turns n points about center by three angles (0x10000 is a full turn). With camera set, the turn is made as the camera
   sees it (for pictures that always face the camera). Runs for each picture effect that is turned or faces the camera
   (Effect_DrawQueuedPicture).

   match: built with the compiler's optimize_for_size setting, as the original.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Points_RotateAboutCenter(Vec3 *pts, const Vec3 *center, s32 n, const f32 *angles, s32 camera) {
    f32 out[4];
    f32 d[4];
    Mat44 rot;
    Mat44 base;
    s32 i;

    /* Start from the camera's view, or from no turn. */
    if (camera != 0) {
        flmatInvert(&base, &gViewMatrix);
    } else {
        flmatInit(&base);
    }
    flmatInit(&rot);
    build_zyx_rotation_matrix((u16)(u32)angles[0], (u16)(u32)angles[1], (u16)(u32)angles[2], &rot);
    flmatMul2(&rot, &base);
    /* Each point: its offset from the centre, turned, put back. */
    for (i = 0; i < n; i++, pts++) {
        d[0] = pts->x - center->x;
        d[1] = pts->y - center->y;
        d[2] = pts->z - center->z;
        flvecApplyMat33(out, d, (f32 *)&rot);
        pts->x = out[0] + center->x;
        pts->y = out[1] + center->y;
        pts->z = out[2] + center->z;
    }
}
#pragma pop

void emit_float_screen_sprite(void *p);
void emit_float_textured_sprite(void *p);
void project_and_emit_flat_sprite(void *p);
void project_and_emit_textured_sprite(void *p);
void project_textured_triangle_packet(void *p);
void Geom_UseMovieTexture(void *p);
void SetFilterMode(s32 mode);

/* Draws one flat picture (an effect such as a spark or a glow) from the packet p. The first byte says how: flat on the
   screen or in the world, plain or with the texture tex, or a movie frame. The setting 0x20 in that byte smooths the
   texture. Runs when each picture effect's turn comes in the frame's draw list (Effect_DrawQueuedPicture).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_picture_with_texture(u8 *p, s32 tex) {
    s32 h[1];

    /* Smoothing, and the blending (p[1]: added light, else see-through). */
    SetFilterMode((p[0] & 0x20) / 32);
    if (p[1] != 0) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    /* A movie frame on a triangle. */
    if (p[0] & 4) {
        Geom_UseMovieTexture(p);
        project_textured_triangle_packet(p + 8);
        return;
    }
    switch (p[0] & 3) {
    case 0:
        /* Plain on the screen. */
        emit_float_screen_sprite(p + 8);
        break;
    case 1:
        /* Plain in the world. */
        project_and_emit_flat_sprite(p + 8);
        break;
    case 2:
        /* Textured on the screen: load the texture first. */
        h[0] = rescache_lookup_current(tex);
        if (h[0] != 0) {
            flReloadTexture(1, h);
            flSetRenderState(RS_TEXTURE, h[0]);
            emit_float_textured_sprite(p + 8);
        }
        break;
    case 3:
        /* Textured in the world: as a turned pair of triangles (bit 0x10) or a flat picture. */
        h[0] = rescache_lookup_current(tex);
        if (h[0] != 0) {
            flReloadTexture(1, h);
            flSetRenderState(RS_TEXTURE, h[0]);
            if (p[0] & 0x10) {
                project_textured_triangle_packet(p + 8);
            } else {
                project_and_emit_textured_sprite(p + 8);
            }
        }
        break;
    }
}

void Effect_DrawQueuedPicture(DrawCb *cb);
s32 DrawCb_AddByDistance(void *fn, void *arg, f32 dist);
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);

/* Queues a picture effect to be drawn later, farthest first (Effect_DrawQueuedPicture draws it). Flat-on-screen ones
   are sorted by depth; ones in the world by their distance from the camera. Flag 0x800 pushes it toward the camera by
   the effect's unk234 (not named yet), in game units. Flag 0x8000 skips it. The place it is drawn at is kept in the
   effect's unk1E4 (not named yet). Runs every frame for each picture effect in the effect lists (Effect_QueueList0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_QueuePictureDraw(Obj250L *o) {
    f32 dir[3];
    f32 pos[4];

    if (o->flags & 0x8000) {
        return;
    }
    switch (o->flags & 3) {
    case 0:
    case 2:
        o->unk1E4[0] = o->pos.x;
        o->unk1E4[1] = o->pos.y;
        o->unk1E4[2] = o->pos.z;
        DrawCb_AddByDistance(Effect_DrawQueuedPicture, o, o->pos.z);
        break;
    case 1:
    case 3:
        if (o->flags & 0x800) {
            PointToPoint(dir, gCameraPos, &o->pos.x);
            Vec3_AddScaledDirection((f32)(u32)o->unk234, dir, &o->pos.x, o->unk1E4);
            pos[0] = o->unk1E4[0];
            pos[1] = o->unk1E4[1];
            pos[2] = o->unk1E4[2];
        } else {
            pos[0] = o->unk1E4[0] = o->pos.x;
            pos[1] = o->unk1E4[1] = o->pos.y;
            pos[2] = o->unk1E4[2] = o->pos.z;
        }
        pos[3] = 1.0f;
        DrawCb_AddByCameraDistance(Effect_DrawQueuedPicture, o, pos);
        break;
    }
}

/* One frame of a picture effect's strip: its texture, size in pixels and texture corners. */
typedef struct PictureFrame {
    s32 tex;            /* 0x00 */
    s32 w;              /* 0x04 */
    s32 h;              /* 0x08 */
    f32 u0;             /* 0x0C */
    f32 v0;             /* 0x10 */
    f32 u1;             /* 0x14 */
    f32 v1;             /* 0x18 */
    u32 flags;          /* 0x1C: bits 0-1 anchor across, 2-3 anchor down, 0x10 mirrored, 0x20 upside down */
} PictureFrame;

/* What draw_picture_with_texture draws: a kind byte, then the corners in the form that kind wants. */
typedef struct PicturePacket {
    u8 kind;            /* 0x00 */
    u8 blend;           /* 0x01 */
    u16 tex;            /* 0x02 */
    f32 depth;          /* 0x04 */
    union PictureBody {
        struct {
            f32 v[8];
            u32 colour;
            f32 uv[4];
        } screen;
        struct {
            Vec3 a;
            Vec3 b;
            u32 colour;
            f32 uv[4];
        } world;
        struct {
            Vec3 p[3];
            u32 colour[3];
            f32 uv[6];
        } tri;
        u8 pad[0x48];
    } u;
} PicturePacket;

/* Draws one queued picture effect (Effect_QueuePictureDraw queued it). It works out the picture's two corners from the
   frame's size and anchor (left, middle or right; top, middle or bottom), its colour and its texture corners, then
   draws it flat, in the world, or turned about its middle as two triangles. Runs when the effect's turn comes in the
   frame's draw list; the player sees sparks, glows and flashes.

   Flags (o->flags): 0x100 stretched by velocity; 0x40 tinted; 0x80 faded; 0x200 the texture slides; 0x400 added light;
   0x800 faces the camera; 0x10 turned. The frame's flags: 0x10 mirrored, 0x20 upside down.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_DrawQueuedPicture(DrawCb *cb) {
    Vec3 a;
    Vec3 b;
    Vec3 center;
    f32 angles[3];
    Mat44 m;
    PicturePacket buf[2];
    Vec3 pts[4];
    PicturePacket *pic;
    union PictureBody *body;
    PictureFrame *fr;
    u32 colour;
    s32 n;
    s32 i;
    Obj250L *o;
    u32 frFlags;
    u32 flags;
    f32 flip;
    f32 sx;
    f32 sy;
    f32 r;
    f32 g;
    f32 bl;
    f32 al;
    s32 turned;
    s32 world;
    u8 kind;

    /* Start the packet: this frame's texture, depth, kind and blending. */
    pic = buf;
    o = cb->arg;
    /* The effect's list of picture frames (unk1F8) and the frame it shows now (unk30); both not named yet. */
    fr = (PictureFrame *)o->unk1F8;
    fr += o->unk30;
    buf[0].tex = fr->tex;
    buf[0].depth = o->pos.z;
    buf[0].kind = o->flags & 0x1F;
    buf[0].kind |= 0x20;
    n = 1;
    if (o->flags & 0x400) {
        pic->blend = 1;
    } else {
        pic->blend = 0;
    }
    kind = pic->kind;
    /* Pictures in the world (kind's first digit set) have their height flipped (-1), as the world's up is the screen's
       down; flat screen pictures keep 1. */
    if ((kind & 1) == 0) {
        flip = 1.0f;
    } else {
        flip = -1.0f;
    }
    flags = o->flags;
    /* Stretched, or at its own size. */
    if (flags & 0x100) {
        sx = o->velocity[0];
        sy = o->velocity[1];
    } else {
        sy = sx = 1.0f;
    }
    frFlags = fr->flags;
    /* Left and right edges, by where the picture is anchored across. */
    switch (frFlags & 3) {
    case 0:
    case 1:
        if (frFlags & 0x10) {
            a.x = o->unk1E4[0] - (f32)fr->w * sx;
            b.x = o->unk1E4[0];
        } else {
            a.x = o->unk1E4[0];
            b.x = a.x + (f32)fr->w * sx;
        }
        break;
    case 2: {
        f32 w = (f32)fr->w * sx;

        a.x = o->unk1E4[0] - w / 2.0f;
        b.x = a.x + w;
        break;
    }
    case 3:
        if (frFlags & 0x10) {
            a.x = o->unk1E4[0];
            b.x = a.x + (f32)fr->w * sx;
        } else {
            a.x = o->unk1E4[0] - (f32)fr->w * sx;
            b.x = o->unk1E4[0];
        }
        break;
    }
    /* Top and bottom edges, by where it is anchored down. */
    switch ((s32)(frFlags & 0xC) >> 2) {
    case 0:
    case 1:
        if (frFlags & 0x20) {
            a.y = o->unk1E4[1] + flip * (-1.0f * ((f32)fr->h * sy));
            b.y = o->unk1E4[1];
        } else {
            a.y = o->unk1E4[1];
            b.y = a.y + flip * ((f32)fr->h * sy);
        }
        break;
    case 2: {
        f32 h = (f32)fr->h * sy;

        a.y = o->unk1E4[1] + flip * (-1.0f * (h / 2.0f));
        b.y = a.y + flip * h;
        break;
    }
    case 3:
        if (frFlags & 0x20) {
            a.y = o->unk1E4[1];
            b.y = a.y + flip * ((f32)fr->h * sy);
        } else {
            a.y = o->unk1E4[1] + flip * (-1.0f * ((f32)fr->h * sy));
            b.y = o->unk1E4[1];
        }
        break;
    }
    a.z = b.z = o->unk1E4[2];
    /* Its tint and fade, as one colour: red, green, blue from unk_208, unk20C and unk210, the fade from unk214 (not
       named yet), each 0 to 1. */
    if (flags & 0x40) {
        r = o->unk_208;
        g = o->unk20C;
        bl = o->unk210;
    } else {
        bl = g = r = 1.0f;
    }
    if (flags & 0x80) {
        al = o->unk214;
    } else {
        al = 1.0f;
    }
    colour = ((u32)(255.0f * al) << 24) | ((((u32)(255.0f * r) << 16) | ((u32)(255.0f * g) << 8)) | (u32)(255.0f * bl));
    switch (kind & 3) {
    case 0: {
        /* Plain on the screen. */
        union PictureBody *q = &pic->u;

        q->screen.v[0] = truncate_float(a.x);
        q->screen.v[1] = truncate_float(a.y);
        q->screen.v[2] = a.z;
        q->screen.v[3] = 1.0f;
        q->screen.v[4] = truncate_float(b.x);
        q->screen.v[5] = truncate_float(b.y);
        q->screen.v[6] = b.z;
        q->screen.v[7] = 1.0f;
        q->screen.colour = colour;
        break;
    }
    case 1:
        /* Plain in the world. */
        pic->u.world.a = a;
        pic->u.world.b = b;
        pic->u.world.colour = colour;
        break;
    case 2: {
        /* Textured on the screen, mirrored or upside down as the frame says. */
        union PictureBody *q = &pic->u;
        f32 u0;
        f32 u1;
        f32 v0;
        f32 v1;

        q->screen.v[0] = truncate_float(a.x);
        q->screen.v[1] = truncate_float(a.y);
        q->screen.v[2] = a.z;
        q->screen.v[3] = 1.0f;
        q->screen.v[4] = truncate_float(b.x);
        q->screen.v[5] = truncate_float(b.y);
        q->screen.v[6] = b.z;
        q->screen.v[7] = 1.0f;
        q->screen.colour = colour;
        if (fr->flags & 0x10) {
            u0 = fr->u1;
            u1 = fr->u0;
        } else {
            u0 = fr->u0;
            u1 = fr->u1;
        }
        if (fr->flags & 0x20) {
            v0 = fr->v1;
            v1 = fr->v0;
        } else {
            v0 = fr->v0;
            v1 = fr->v1;
        }
        q->screen.uv[0] = u0;
        q->screen.uv[1] = v0;
        q->screen.uv[2] = u1;
        q->screen.uv[3] = v1;
        break;
    }
    case 3: {
        /* Textured in the world. */
        f32 u0;
        f32 u1;
        f32 v0;
        f32 v1;

        if (frFlags & 0x10) {
            u0 = fr->u1;
            u1 = fr->u0;
        } else {
            u0 = fr->u0;
            u1 = fr->u1;
        }
        if (frFlags & 0x20) {
            v0 = fr->v1;
            v1 = fr->v0;
        } else {
            v0 = fr->v0;
            v1 = fr->v1;
        }
        /* A sliding texture: moved across and down by the effect's slide (unk218, not named yet). */
        if (flags & 0x200) {
            u0 += ((f32 *)o->unk218)[0];
            u1 += ((f32 *)o->unk218)[0];
            v0 += ((f32 *)o->unk218)[1];
            v1 += ((f32 *)o->unk218)[1];
        }
        /* Facing the camera, and not yet turned: start it turned, at angle 0 (its three angles unk_94, unk92 and unk90,
           not named yet). */
        turned = 0;
        if ((flags & 0x800) && !(flags & 0x10)) {
            o->flags |= 0x10;
            turned = 1;
            o->unk_94 = 0;
            o->unk92 = 0;
            *(s16 *)o->unk90 = 0;
        }
        /* Turned: the four corners turned about the middle, sent as two triangles. */
        if ((o->flags & 0x10) || turned) {
            body = &pic->u;
            center.x = o->unk1E4[0];
            center.y = o->unk1E4[1];
            center.z = o->unk1E4[2];
            pts[0] = a;
            pts[1] = b;
            pts[1].y = a.y;
            pts[2] = a;
            pts[2].y = b.y;
            pts[3] = b;
            world = o->flags & 0x800;
            angles[0] = *(s16 *)o->unk90;
            angles[1] = o->unk92;
            angles[2] = o->unk_94;
            Points_RotateAboutCenter(pts, &center, 4, angles, world);
            body->tri.p[0] = pts[0];
            body->tri.p[1] = pts[1];
            body->tri.p[2] = pts[2];
            body->tri.colour[0] = body->tri.colour[1] = body->tri.colour[2] = colour;
            body->tri.uv[0] = u0;
            body->tri.uv[1] = v0;
            body->tri.uv[2] = u1;
            body->tri.uv[3] = v0;
            body->tri.uv[4] = u0;
            body->tri.uv[5] = v1;
            memcpy(pic + 1, pic, sizeof(PicturePacket));
            pic++;
            n++;
            pic->u.tri.p[0] = pts[1];
            pic->u.tri.p[1] = pts[2];
            pic->u.tri.p[2] = pts[3];
            pic->u.tri.uv[0] = u1;
            pic->u.tri.uv[1] = v0;
            pic->u.tri.uv[2] = u0;
            pic->u.tri.uv[3] = v1;
            pic->u.tri.uv[4] = u1;
            pic->u.tri.uv[5] = v1;
        } else {
            /* Not turned: a flat picture. */
            pic->u.world.a = a;
            pic->u.world.b = b;
            pic->u.world.colour = colour;
            pic->u.world.uv[0] = u0;
            pic->u.world.uv[1] = v0;
            pic->u.world.uv[2] = u1;
            pic->u.world.uv[3] = v1;
        }
        break;
    }
    }
    /* Draw each packet, then put the blending and smoothing back. */
    flmatInit(&m);
    flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
    for (i = 0; i < n; i++) {
        draw_picture_with_texture((u8 *)&buf[i], pic->tex);
    }
    set_blend_mode(4, 5);
    SetFilterMode(1);
}

/* Screen effects: a GS packet built in the frame's scratch area and sent straight to the GS. */

typedef struct {
    s32 obj;
    f32 x;
    f32 y;
    f32 z;
} EffectReq;

extern s16 gShadowAreaTop;
extern s16 gShadowAreaLeft;
extern s16 gShadowAreaBottom;
extern s16 gShadowAreaRight;
extern u32 D_0023BCF0;
extern u32 gShadowPacketStart;          /* the packet's start */
extern u32 gShadowPacketPos;          /* where the packet ends so far */
extern EffectReq gShadowQueue[];
extern f32 gShadowLightPos[4];
extern u32 flSystemRenderOperation;

void open_shadow_packet(void);
s32 draw_drop_shadow(DrawObjFull *o);
void Shadow_LayBufferOverScreen(u32 a);
extern u16 gSceneShadowAlpha[];          /* (Scene) */

void compute_shadow_normals(void *obj);
extern f32 gSceneShadowLightPos[3];       /* (Scene) */

#ifndef VERSION_F2
/* Works out a character's shadow shape, then queues its drop shadow, cast from gSceneShadowLightPos. Answers 1 when
   queued, 0 when the queue is full (16). Runs every frame for each character casting a drop shadow
   (choose_actor_auxiliary_geometry).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 queue_drop_shadow(void *obj) {
    compute_shadow_normals(obj);
    if (gShadowQueueCount < 0x10) {
        gShadowQueue[gShadowQueueCount].obj = (s32)obj;
        gShadowQueue[gShadowQueueCount].x = gSceneShadowLightPos[0];
        gShadowQueue[gShadowQueueCount].y = gSceneShadowLightPos[1];
        gShadowQueue[gShadowQueueCount].z = gSceneShadowLightPos[2];
        gShadowQueueCount++;
        return 1;
    }
    return 0;
}
#endif

/* The drop shadows queued this frame, each drawn for its object at its point. */
#define DRAW_EFFECT_REQS()                          \
    for (i = 0; i < gShadowQueueCount; i++) {              \
        e = &gShadowQueue[i];                         \
        obj = e->obj;                               \
        if (obj != 0) {                             \
            e->obj = 0;                             \
            gShadowLightPos[0] = e->x;                   \
            gShadowLightPos[1] = e->y;                   \
            gShadowLightPos[2] = e->z;                   \
            gShadowLightPos[3] = 1.0f;                   \
            draw_drop_shadow((DrawObjFull *)obj);      \
        }                                           \
    }

/* Ends the packet begun at start (a DMA tag, VIF NOPs and a GIF tag over what was added) and queues it. */
#define SEND_EFFECT_PACKET()                                                            \
    if (gShadowPacketStart < gShadowPacketPos) {                                                      \
        n = (s32)(gShadowPacketPos - gShadowPacketStart) / 16 - 1;                                    \
        ((u64 *)gShadowPacketStart)[0] = (u32)((n + 0x70000000) | 0x80000000);                  \
        ((u32 *)gShadowPacketStart)[2] = 0x13000000;                                            \
        ((u32 *)gShadowPacketStart)[3] = n | 0x50000000;                                        \
        ((u64 *)gShadowPacketStart)[2] = (u32)(n - 1) | (0x8000 | ((u64)0x10000000 << 32));     \
        ((u64 *)gShadowPacketStart)[3] = 0xE;                                                   \
        flPS2DmaAddQueue(start & 0x0FFFFFFF, &flPs2VIF1Control);                        \
        flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);                         \
    }

#ifdef VERSION_F2
extern s32 D_002821A4[];        /* (nonzero: nothing is drawn) */
extern s32 D_0024B004;          /* which of File 2's two packet areas this frame builds in */

/* Draws this frame's queued drop shadows, once a frame. It builds a packet for the graphics chip: the shadows are drawn
   into a separate picture (open_shadow_packet), which is then laid over the frame (Shadow_LayBufferOverScreen). File 2
   builds in one of two memory areas in turn, and in game state 2 lays the picture even with no shadows queued.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shadow_DrawQueued(void) {
    s16 i;
    u32 start;
    EffectReq *e;
    s32 obj;
    s32 n;

    /* Only when drop shadows are on (the options byte gOptions.unk45, not named yet, is 1) and drawing is not held
       (D_002821A4, not named yet, is 0). */
    if (gOptions.unk45 == 1 && D_002821A4[0] == 0) {
        /* A movie is set up (the options byte gOptions.unk10[2], not named yet): start the areas again and free the
           movie's slots. */
        if (gOptions.unk10[2] != 0) {
            D_0024B004 = 0;
            Movie_ClearSlots();
            return;
        }
        /* Game state 2, or shadows queued; and not the first two steps (0 and 1) of game state 4 (the game's states and
           steps are numbered in gGame; what 2 and 4 are is not named yet). D_0023BCF0 keeps a copy of where the packet
           starts. */
        if (gGame.state == 2 || gShadowQueueCount != 0) {
            if (gGame.state != 4 || (u32)gGame.step > 1) {
                /* The shadow area covers the screen; the packet starts in this frame's memory area. */
                flSetRenderState(RS_TEX_FILTER, 0x10000);
                gShadowAreaBottom = 0x1C0;
                gShadowAreaLeft = 0;
                gShadowAreaTop = 0;
                gShadowAreaRight = flPs2State.width;
                gShadowPacketPos = D_0023BCF0 = gShadowPacketStart = gOptions.workMemory + ((u32)D_0024B004 << 18);
                start = gShadowPacketStart;
                /* Draw each queued shadow, then lay them over the frame. */
                if (gShadowQueueCount != 0) {
                    open_shadow_packet();
                    DRAW_EFFECT_REQS();
                    gShadowQueueCount = 0;
                    Shadow_LayBufferOverScreen(gSceneShadowAlpha[0]);
                } else if (gGame.state == 2) {
                    open_shadow_packet();
                    Shadow_LayBufferOverScreen(gSceneShadowAlpha[0]);
                }
                /* Close the packet and send it. */
                SEND_EFFECT_PACKET();
            }
            /* Use the other area next frame. */
            D_0024B004 ^= 1;
            gShadowQueueCount = 0;
        }
    }
}
#else
/* Draws this frame's queued drop shadows, once a frame. It builds a packet for the graphics chip: the shadows are drawn
   into a separate picture (open_shadow_packet), which is then laid over the frame (Shadow_LayBufferOverScreen).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Shadow_DrawQueued(void) {
    s16 i;
    u32 start;
    EffectReq *e;
    s32 obj;
    s32 n;

    /* Only when drop shadows are on. */
    if (gOptions.unk45 != 1) {
        return;
    }
    /* The shadow area covers the screen; the packet starts in the memory of the picture on show. */
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    gShadowAreaBottom = 0x1C0;
    gShadowAreaLeft = 0;
    gShadowAreaTop = 0;
    gShadowAreaRight = flPs2State.width;
    /* match: the shift is written unsigned, as the original, so the code builds the same bytes. */
    gShadowPacketPos = D_0023BCF0 = gShadowPacketStart = gOptions.workMemory + ((u32)flPs2State.dispBuffer << 18);
    start = gShadowPacketStart;
    /* Draw each queued shadow, then lay them over the frame. */
    if (gShadowQueueCount != 0) {
        open_shadow_packet();
        DRAW_EFFECT_REQS();
        gShadowQueueCount = 0;
        Shadow_LayBufferOverScreen(gSceneShadowAlpha[0]);
    }
    /* Close the packet and send it. */
    SEND_EFFECT_PACKET();
}
#endif

extern u16 gOptionsVramBlock[];        /* a GS buffer's address (movie.c) */

/* Adds one setting for the graphics chip (a value and the number of the setting it goes in: the chip's "register") to
   the end of the shadow packet. Used for every setting the drop shadows send.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void PutGsReg(u64 data, u64 reg) {
    ((u64 *)gShadowPacketPos)[0] = data;
    ((u64 *)gShadowPacketPos)[1] = reg;
    gShadowPacketPos += 0x10;
}

/* Starts the shadow packet: has the graphics chip draw into the shadow picture (at gOptionsVramBlock) and clears it to
   mid grey with one screen-sized rectangle. The packet's first 32 bytes are left for SEND_EFFECT_PACKET to fill. Runs
   once a frame when the drop shadows are drawn (Shadow_DrawQueued).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void open_shadow_packet(void) {
    s32 w;
    s32 x0;
    s32 x1;

#ifdef VERSION_F2
    /* File 2 first checks that the shadow picture has a place in the chip's memory (gOptionsVramBlock, read through
       gOptions 0x66 bytes in, as the original does). */
    if (((u16 *)&gOptions)[0x66 / 2] == 0) {
        return;
    }
#endif
    w = flPs2State.width;
    gShadowPacketPos += 0x20;
    /* The settings, by their numbers: 0x45 dithering off, 0x46 colours kept to 0 to 255, 0x4C draw into the shadow
       picture (its place, its width in 64-dot steps, dot format 0xA), 0x4E the depth buffer with writing off (1 << 32),
       0x47 every dot passes the tests, 0 a sprite (one rectangle), 1 its colour (mid grey 0x80), 4 its two corners in
       sixteenths of a dot (0x7200 and 0x8E00 are the screen's top and bottom: 448 dots centred on the chip's 2048),
       then 0x47 the depth test back. */
    PutGsReg(0, 0x45);                  /* DTHE */
    PutGsReg(1, 0x46);                  /* COLCLAMP */
    PutGsReg((u64)((u32)gOptionsVramBlock[0] >> 5) | ((u64)(w / 64) << 16) | (0xA << 24), 0x4C);  /* FRAME_1 */
    PutGsReg((u64)(flPs2State.zbp >> 5) | (0x30 << 24) | ((u64)1 << 32), 0x4E);            /* ZBUF_1 */
    PutGsReg(0x30000, 0x47);            /* TEST_1 */
    PutGsReg(6, 0);                     /* PRIM: a sprite */
    PutGsReg(0x80808080 | ((u64)0x80 << 32), 1);                                           /* RGBAQ */
    x0 = (0x800 - w / 2) * 16;
    x1 = (0x800 + w / 2) * 16;
    PutGsReg(x0 | (((u64)0x7200 << 16) | ((u64)0x80000000 << 32)), 4);                     /* XYZF2 */
    PutGsReg(x1 | (((u64)0x8E00 << 16) | ((u64)0x80000000 << 32)), 4);
    PutGsReg(0x70000, 0x47);            /* TEST_1 */
}
#ifdef VERSION_F2_PAL
extern u8 D_0034363E[];     /* not 0: the picture is always drawn into the second buffer */
#endif

/* Lays the shadow picture over the frame. It first darkens and lightens the shadow area with two grey rectangles (one
   blend each way), then draws the shadow picture over the frame on screen, blended by alpha (how dark the shadows are).
   In 16-bit colour it smooths the steps (dithering). Last, it puts the depth settings back. Runs once a frame after the
   drop shadows are drawn (Shadow_DrawQueued); the player sees the shadows darken the floor.

   The blends, as the chip's blend settings (see GS_ALPHA in gfxstate.c): 0x68 adds the fixed grey to what is on screen
   (lightens), 0xA1 takes it away (darkens), and 0x62 takes the shadow picture, times alpha / 128, away from the frame,
   which darkens it where the shadows are. PRIM 0x46 is a blended sprite, 0x156 a blended sprite with a picture given by
   dot places (UV); 0x720 (1824) is the screen's top line in the chip's 4096-dot drawing space.

   match: the sums and locals are written as the original's code needs them to build the same bytes.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Shadow_LayBufferOverScreen(u32 alpha) {
    s32 w;
    s32 psm;
    s32 tw;
    s32 half;
    u64 xy1;
    u32 fbp;
    u64 xy0;
    s32 y0;
    s32 y1;
    s32 x1;
    s64 tbw;

#ifdef VERSION_F2
    if (((u16 *)&gOptions)[0x66 / 2] == 0) {
        return;
    }
#endif
    /* The screen's colour depth: 32-bit when 512 wide, else 16-bit. */
    w = flPs2State.width;
    tw = 10;
    if (w == 512) {
        tw = 9;
        psm = 0;
    } else {
        psm = 10;
    }
    /* Two grey rectangles over the shadow area, blended opposite ways. */
    PutGsReg(0x30000, 0x47);            /* TEST_1 */
    PutGsReg(0x46, 0);                  /* PRIM: a blended sprite */
    PutGsReg(1, 0x46);                  /* COLCLAMP */
    PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);   /* ALPHA_1 */
    PutGsReg(0x404040, 1);              /* RGBAQ */
    half = w / 2;
    xy0 = ((u64)(((y0 = gShadowAreaBottom) + 0x720) * 16) << 16) | ((0x800 - half + gShadowAreaRight) * 16)
          | ((u64)0x80000000 << 32);
    PutGsReg(xy0, 4);                   /* XYZF2 */
    x1 = gShadowAreaLeft;
    y1 = gShadowAreaTop;
    xy1 = ((0x800 - (half - 1) + x1) * 16) | ((u64)((y1 + 0x721) * 16) << 16) | ((u64)0x80000000 << 32);
    PutGsReg(xy1, 4);
    PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
    PutGsReg(0xC0C0C0, 1);
    PutGsReg(xy0, 4);
    PutGsReg(xy1, 4);
#ifdef VERSION_F2_PAL
    if (D_0034363E[0] == 0) {
        if (flPs2State.dispBuffer == 0) {
            fbp = flPs2State.fbp[0];
        } else {
            fbp = flPs2State.fbp[1];
        }
    } else {
        fbp = flPs2State.fbp[1];
    }
#else
    /* Draw into the frame on show. */
    if (flPs2State.dispBuffer == 0) {
        fbp = flPs2State.fbp[0];
    } else {
        fbp = flPs2State.fbp[1];
    }
#endif
    tbw = w / 64;
    PutGsReg((fbp >> 5) | (tbw << 16) | ((u64)psm << 24), 0x4C);     /* FRAME_1 */
    /* The shadow picture as a texture, over the same rectangle. */
    PutGsReg(0x156, 0);                 /* PRIM: a textured, blended sprite */
    /* TEX0_1 */
    PutGsReg((u64)gOptionsVramBlock[0] | (tbw << 14) | ((u64)10 << 20) | ((u64)tw << 26) | ((u64)9 << 30)
             | ((u64)1 << 34) | ((u64)1 << 35), 6);
    PutGsReg(0, 0x14);                  /* TEX1_1 */
    PutGsReg(0, 0x3F);                  /* TEXFLUSH */
    if (psm == 10) {
        PutGsReg(1, 0x45);              /* DTHE */
    }
    PutGsReg(0x62 | ((u64)alpha << 32), 0x42);  /* ALPHA_1 */
    PutGsReg((gShadowAreaRight * 16 + 8) | ((u64)(y0 * 16 + 8) << 16), 3); /* UV */
    PutGsReg(xy0, 4);
    PutGsReg((x1 * 16 + 8) | ((u64)(y1 * 16 + 8) << 16), 3);
    PutGsReg(((0x800 - w / 2 + x1) * 16 + 8) | ((u64)((y1 + 0x720) * 16 + 8) << 16) | ((u64)0x80000000 << 32), 4);
    if (psm == 10) {
        PutGsReg(1, 0x45);
    }
    /* Put the depth buffer and its test back. */
    PutGsReg((u64)(flPs2State.zbp >> 5) | 0x30000000, 0x4E);    /* ZBUF_1 */
    PutGsReg(0x7000F, 0x47);            /* TEST_1 */
}

/* One of a model's 19 drop shadow parts: its bone, and its strips of 13 points in the model's table. */
typedef struct {
    u16 bone;           /* 0x0 */
    u16 nstrips;        /* 0x2 */
    u16 first;          /* 0x4 */
} ShadowPart;

/* A point of a shadow strip. */
typedef struct {
    f32 v[3];
} ShadowPoint;

/* A model, as far as its drop shadow reads it. */
typedef struct {
    u8 unk0[0x820];
    FlBone *bone[(0x1460 - 0x820) / 4];     /* 0x0820 */
    ShadowPart *parts;                      /* 0x1460 */
    ShadowPoint *points;                    /* 0x1464 */
} ShadowModel;

extern f32 D_0035D150[4];       /* the face's normal */
extern f32 D_0035D160[4];       /* its edges */
extern f32 D_0035D170[4];
extern f32 D_0035D2D0[4];       /* its corners */
extern f32 D_0035D2E0[4];
extern f32 D_0035D2F0[4];
void sceVu0OuterProduct(f32 *d, f32 *a, f32 *b);
void sceVu0Normalize(f32 *d, f32 *s);

/* Works out the sides of a character's shadow shape, from its model's 19 shadow parts. Each part is strips of 13 points
   (four at the bottom, four at the top, then room for four side directions and the middle). For each strip's four sides
   it works out the direction the side faces (its "normal") and keeps it 8 points on. Runs every frame for each
   character casting a drop shadow (queue_drop_shadow).

   How the games differ: File 2 stops when the model has no shadow parts.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void compute_shadow_normals(void *obj) {
    DrawObjFull *o = obj;
    s32 i;              /* match: declared in this order, as the original needs. */
    ShadowPart *parts;
    s32 j;
    s32 k;
    s32 n;
    s32 base;
#ifdef VERSION_F2_PAL
    ShadowPoint *points;
    ShadowPart *part;
#else
    u16 *nstrips;
    ShadowPoint *points;
#endif
    ShadowPoint *a;
    ShadowPoint *b;

    parts = (*(ShadowModel **)&o->model)->parts;
    points = (*(ShadowModel **)&o->model)->points;
#ifdef VERSION_F2
    if (parts == NULL || points == NULL) {
        return;
    }
#endif
    /* Each part, each strip, each of its four sides. */
    for (i = 0; i < 19; i++) {
#ifdef VERSION_F2_PAL
        part = &parts[i];
        if (part->nstrips != 0) {
            base = part->first;
            for (j = 0; j < part->nstrips; base += 0xD, j++) {
#else
        nstrips = &parts[i].nstrips;
        if (*nstrips != 0) {
            base = parts[i].first;
            for (j = 0; j < *nstrips; base += 0xD, j++) {
#endif
                n = 0;
                for (k = 0; k < 4; k++) {
                    n++;
                    if (n == 4) {
                        n = 0;
                    }
                    a = &points[base + k];
                    b = &points[base + n];
                    /* Three corners of the side: this bottom point, the top point above it, the next bottom point.
                       D_0035D2D0, D_0035D2E0 and D_0035D2F0 hold the corners, D_0035D160 and D_0035D170 two edges, and
                       D_0035D150 the answer: fixed work space in memory (not named yet). */
                    D_0035D2D0[0] = a->v[0];
                    D_0035D2D0[1] = a->v[1];
                    D_0035D2D0[2] = a->v[2];
                    D_0035D2E0[0] = a[4].v[0];
                    D_0035D2E0[1] = a[4].v[1];
                    D_0035D2E0[2] = a[4].v[2];
                    D_0035D2F0[0] = b->v[0];
                    D_0035D2F0[1] = b->v[1];
                    D_0035D2F0[2] = b->v[2];
                    D_0035D160[0] = D_0035D2E0[0] - D_0035D2D0[0];
                    D_0035D160[1] = D_0035D2E0[1] - D_0035D2D0[1];
                    D_0035D160[2] = D_0035D2E0[2] - D_0035D2D0[2];
                    D_0035D170[0] = D_0035D2F0[0] - D_0035D2E0[0];
                    D_0035D170[1] = D_0035D2F0[1] - D_0035D2E0[1];
                    D_0035D170[2] = D_0035D2F0[2] - D_0035D2E0[2];
                    D_0035D160[3] = 1.0f;
                    D_0035D170[3] = 1.0f;
                    /* The side's facing direction (its normal): the cross product of the two edges, a direction at
                       right angles to both, made one unit long. */
                    sceVu0OuterProduct(D_0035D150, D_0035D160, D_0035D170);
                    sceVu0Normalize(D_0035D150, D_0035D150);
                    a[8].v[0] = D_0035D150[0];
                    a[8].v[1] = D_0035D150[1];
                    a[8].v[2] = D_0035D150[2];
                }
            }
        }
    }
}


extern u8 *D_0023BD00;
extern u8 *D_0023BD10;
extern u8 gShadowBackFaces[4];
extern f32 gShadowHeightScale;
extern f32 D_00239E0C;          /* what a zero height counts as */
extern u8 flPS2VIEWPROJ[];
extern f32 gShadowMatrix[4][4];    /* the shadow matrix */
extern f32 gShadowPartBone[4][4];    /* the part's bone */
s32 Shadow_DrawStripVolume(ShadowPoint *p);
void sceVu0DropShadowMatrix(f32 sm[4][4], f32 lv[4], f32 a, f32 b, f32 c, s32 mode);

/* Draws one character's drop shadow into the shadow packet: the shadow from the light point (gShadowLightPos),
   flattened onto the floor 200 units below the character's root bone, part by part. Always answers 1. Runs once a frame
   for each queued shadow (Shadow_DrawQueued).

   How the games differ: File 2 stops when the model has no shadow parts.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 draw_drop_shadow(DrawObjFull *o) {
    s32 i;
    s32 j;
    s32 k;
    ShadowPart *parts;
    f32 h;
    ShadowPoint *points;
#ifdef VERSION_F2_PAL
    ShadowPart *part;
#endif
    ShadowModel **model;

    parts = (*(ShadowModel **)&o->model)->parts;
    points = (*(ShadowModel **)&o->model)->points;
#ifdef VERSION_F2
    if (parts == NULL || points == NULL) {
        return 1;
    }
#endif
    /* Start with the shadow colour and the matrix that flattens shapes onto the floor. D_0023BD10 (not named yet)
       points at the camera's view matrix in the scratchpad (0x70003F40) and D_0023BD00 at the combined lens and screen
       matrix (flPS2VIEWPROJ). The blend 0x68 adds a fixed grey; the colour 0x383838 is a dark grey (0x38 of 0x80
       each). */
    D_0023BD10 = (u8 *)0x70003F40;
    D_0023BD00 = flPS2VIEWPROJ;
    gShadowBackFaces[0] = 1;
    ((u64 *)gShadowPacketPos)[0] = 0x68 | ((u64)0x80 << 32);
    ((u64 *)gShadowPacketPos)[1] = 0x42;
    gShadowPacketPos += 0x10;
    ((u64 *)gShadowPacketPos)[0] = 0x383838;
    ((u64 *)gShadowPacketPos)[1] = 1;
    gShadowPacketPos += 0x10;
    h = (*(ShadowModel **)&o->model)->bone[0]->world[3][1] - 200.0f;
    model = (ShadowModel **)&o->model;
    if (h == 0.0f) {
        h = D_00239E0C; /* a height from the game's data, so the scale below never divides by 0 */
    }
    gShadowHeightScale = 1.0f / h;
    sceVu0DropShadowMatrix(gShadowMatrix, gShadowLightPos, 0.0f, gShadowHeightScale, 0.0f, 0);
    /* Each shadow part, at its bone: draw each strip. */
    for (i = 0; i < 19; i++) {
#ifdef VERSION_F2_PAL
        part = &parts[i];
        if (part->nstrips != 0) {
            k = part->first;
            flmatCopy((Mat44 *)gShadowPartBone, (Mat44 *)(*model)->bone[part->bone]);
            for (j = 0; j < part->nstrips; j++) {
#else
        u16 *n = &parts[i].nstrips;

        if (*n != 0) {
            k = parts[i].first;
            flmatCopy((Mat44 *)gShadowPartBone, (Mat44 *)(*model)->bone[parts[i].bone]);
            for (j = 0; j < *n; j++) {
#endif
                Shadow_DrawStripVolume(&points[k]);
                k += 13;
            }
        }
    }
    return 1;
}

#include "shadow_volume.h"

#pragma push
#pragma optimization_level 4
/* Draws the shadow of one strip of 13 points (four at the bottom, four at the top, four side directions, the middle).
   It picks the outline from the sides that face the light, drops its points onto the floor, and sends the shape's sides
   and ends to the graphics chip. Front and back faces are blended opposite ways, so only the shadow stays dark. Answers
   0, drawing nothing, when a point is behind the camera or off the screen; else 1. Runs for each strip of each queued
   shadow (draw_drop_shadow).

   The points are worked on in fixed work space in memory (D_0035C840, D_0035CFD0, D_0035CCD0, D_0035CE50, D_0035D150
   and the others; not named yet). A point is off the screen when its place is below 0 or above 0xFFFF (65,535: the most
   the chip's screen place holds, in sixteenths of a dot).

   match: built at the compiler's level 4 (the file is at level 3), with the locals and tests laid out as the
   original's code needs.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Shadow_DrawStripVolume(ShadowPoint *p) {
    s32 i;
    s32 bits;
    s32 v[4][4];
    u32 n;
    s8 *list;
    s8 *caps;
    s32 far;
    s8 k;
    u8 back;
    s32 d;
    s32 dx;
    s32 dy;

    /* Turn the side directions and the middle by the part's bone. */
    far = -2;
    for (i = 0; i < 4; i++) {
        D_0035C840[i][0] = p[i + 8].v[0];
        D_0035C840[i][1] = p[i + 8].v[1];
        D_0035C840[i][2] = p[i + 8].v[2];
        D_0035C840[i][3] = 0.0f;
    }
    D_0035D2D0[0] = p[12].v[0];
    D_0035D2D0[1] = p[12].v[1];
    D_0035D2D0[2] = p[12].v[2];
    D_0035D2D0[3] = 0.0f;
    sceVu0MulMatrix(D_0035C840, gShadowPartBone, D_0035C840);
    sceVu0ApplyMatrix(D_0035D2D0, gShadowPartBone, D_0035D2D0);
    /* One bit for each side that faces the light: they pick the outline from the table. */
    bits = 0;
    for (i = 0; i < 4; i++) {
        bits *= 2;
        if (sceVu0InnerProduct(D_0035C840[3 - i], gShadowLightPos) > 0.0f) {
            bits++;
        }
    }
    if (sceVu0InnerProduct(D_0035D2D0, gShadowLightPos) > 0.0f) {
        list = D_00358D80[bits].lit;
    } else {
        list = D_00358D80[bits].unlit;
    }
    caps = D_00358D80[bits].caps;
    n = D_00358D80[bits].count;
    /* Each outline point, in the world and dropped onto the floor, as the camera sees them. */
    for (i = 0; i < n; i++) {
        D_0035D2E0[0] = p[*list].v[0];
        D_0035D2E0[1] = p[*list].v[1];
        D_0035D2E0[2] = p[*list++].v[2];
        D_0035D2E0[3] = 1.0f;
        sceVu0ApplyMatrix(D_0035CB50[i], gShadowPartBone, D_0035D2E0);
        sceVu0ApplyMatrix(D_0035C9D0[i], gShadowMatrix, D_0035CB50[i]);
        sceVu0ApplyMatrix(((f32 (*)[4])D_0035D150)[i], (f32 (*)[4])D_0023BD10, D_0035CB50[i]);
        sceVu0ApplyMatrix(D_0035CE50[i], (f32 (*)[4])D_0023BD10, D_0035C9D0[i]);
        if (far < ((f32 (*)[4])D_0035D150)[i][2]) {
            far = ((f32 (*)[4])D_0035D150)[i][2];
        }
        if (far < D_0035CE50[i][2]) {
            far = D_0035CE50[i][2];
        }
    }
    /* A point behind the camera: draw nothing. */
    if (far > -2.0f) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        /* Onto the screen; a point off the screen: draw nothing. */
        sceVu0RotTransPers(D_0035CFD0[i], (f32 (*)[4])D_0023BD00, ((f32 (*)[4])D_0035D150)[i], 1);
        sceVu0RotTransPers(D_0035CCD0[i], (f32 (*)[4])D_0023BD00, D_0035CE50[i], 1);
        if (D_0035CFD0[i][0] < 0 || D_0035CFD0[i][0] > 0xFFFF) {
            return 0;
        }
        if (D_0035CFD0[i][1] < 0 || D_0035CFD0[i][1] > 0xFFFF) {
            return 0;
        }
        if (D_0035CCD0[i][0] < 0 || D_0035CCD0[i][0] > 0xFFFF) {
            return 0;
        }
        if (D_0035CCD0[i][1] < 0) {
            return 0;
        }
        if (D_0035CCD0[i][1] > 0xFFFF) {
            return 0;
        }
    }
    /* The sides, as strips of triangles. */
    for (i = 0; i < n; i += 2) {
        v[0][0] = D_0035CFD0[i][0];
        v[0][1] = D_0035CFD0[i][1];
        v[0][2] = D_0035CFD0[i][2];
        v[0][3] = D_0035CFD0[i][3];
        v[1][0] = D_0035CCD0[i][0];
        v[1][1] = D_0035CCD0[i][1];
        v[1][2] = D_0035CCD0[i][2];
        v[1][3] = D_0035CCD0[i][3];
        v[2][0] = D_0035CFD0[i + 1][0];
        v[2][1] = D_0035CFD0[i + 1][1];
        v[2][2] = D_0035CFD0[i + 1][2];
        v[2][3] = D_0035CFD0[i + 1][3];
        v[3][0] = D_0035CCD0[i + 1][0];
        v[3][1] = D_0035CCD0[i + 1][1];
        v[3][2] = D_0035CCD0[i + 1][2];
        v[3][3] = D_0035CCD0[i + 1][3];
        dx = v[0][0] - v[1][0];
        dy = v[0][1] - v[1][1];
        d = dx * (v[0][1] - v[2][1]) - dy * (v[0][0] - v[2][0]);
        PutGsReg(0x44, 0);                  /* PRIM: triangle strip */
        if (gShadowBackFaces[0] != (back = d < 0)) {
            gShadowBackFaces[0] = back;
            if (gShadowBackFaces[0] != 0) {
                PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);   /* ALPHA_1 */
                PutGsReg(0x383838, 1);                      /* RGBAQ */
            } else {
                PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            }
        }
        PutGsReg(v[0][0] | ((u64)v[0][1] << 16) | ((u64)v[0][2] << 32) | ((u64)0x80000000 << 32), 4); /* XYZF2 */
        PutGsReg(v[1][0] | ((u64)v[1][1] << 16) | ((u64)v[1][2] << 32) | ((u64)0x80000000 << 32), 4);
        PutGsReg(v[2][0] | ((u64)v[2][1] << 16) | ((u64)v[2][2] << 32) | ((u64)0x80000000 << 32), 4);
        PutGsReg(v[3][0] | ((u64)v[3][1] << 16) | ((u64)v[3][2] << 32) | ((u64)0x80000000 << 32), 4);
    }
    /* The two ends, as triangles. */
    PutGsReg(0x43, 0);                      /* PRIM: triangles */
    n = *caps++;
    for (i = 0; i < n; i++) {
        for (k = 0; k < 3; k++) {
            v[k][0] = D_0035CFD0[*caps][0];
            v[k][1] = D_0035CFD0[*caps][1];
            v[k][2] = D_0035CFD0[*caps++][2];
        }
        dx = v[0][0] - v[1][0];
        dy = v[0][1] - v[1][1];
        back = dx * (v[0][1] - v[2][1]) - dy * (v[0][0] - v[2][0]) < 0;
        if (gShadowBackFaces[0] != back) {
            gShadowBackFaces[0] = back;
            if (gShadowBackFaces[0] != 0) {
                PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            } else {
                PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            }
        }
        for (k = 0; k < 3; k++) {
            PutGsReg(v[k][0] | ((u64)v[k][1] << 16) | ((u64)v[k][2] << 32) | ((u64)0x80000000 << 32), 4);
        }
    }
    return 1;
}
#pragma pop

/* Sets the drawing library's usual settings for models: normal blending (RS_BLEND 0x32: by the dots' see-through
   level), the see-through test 5 with level 0 (fully clear dots are skipped), no tint, texture smoothing on
   (RS_TEX_FILTER 0: blended between neighbouring dots), and hiding what is behind. Runs several times each frame before
   models are drawn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_model_render_defaults(void) {
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_COLOR2, (u32)-1);
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 1);
}

extern u8 D_0023BCBC;
extern u8 *D_00360100[];        /* [0]: 8 objects of 0x10E0 bytes (online: the other players) */

/* In an event scene (D_0048BF88 set), draws the scene's 8 players with their drop shadows, and the NPCs' and enemies'
   shadows. The players are the 8 records D_00360100 points at (online, the other players). Nothing happens while
   D_0023BCBC (not named yet) is set. Runs from the frame draw (Ingame_RenderFrame), while a scene plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scene_DrawPlayersAndShadows(void) {
    s32 i;
    u8 *p;
    DrawObj *o;

    if (D_0048BF88[0] != 0 && D_0023BCBC == 0) {
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            draw_object_shadow(p);
        }
    }
    for (o = gNpcList; o != NULL; o = o->next) {
        draw_object_shadow(o);
    }
    for (o = gEnemyList; o != NULL; o = o->next) {
        draw_enemy_shadow(o);
    }
    Shadow_DrawQueued();
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            draw_character_and_held_item(p);
        }
    }
    }
}

extern s8 D_003BB520[][0x824];  /* (GAME.BIN) per character: what they hold */
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj);

/* Draws a character, then notes what they hold to be drawn later. Nothing is drawn when the character is hidden, or the
   room's camera hides them (0: the character you play; 1: the others, who also hide when near the camera). o->drawn
   says whether it was drawn. Runs every frame for each of the 8 player slots, from the frame draw.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_character_and_held_item(void *obj) {
    DrawObjFull *o = obj;
    s8 *held;

    flSetRenderState(RS_TEX_FILTER, 0); /* texture smoothing on */
    o->drawn = 0;
    if (!(o->active & o->visible)) {
        goto end;
    }
    if (disabled_feature_query_zero(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (disabled_feature_query_zero(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (disabled_feature_query_zero(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (disabled_feature_query_zero(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    /* D_003AEF74: the slot of the character you play. */
    if (o->kind == D_003AEF74[0]) {
        if (gWorldState.cameraSwitch[0] != 0) {
            goto end;
        }
    } else if (gWorldState.cameraSwitch[1] != 0 || Zone_IsNearCamera(o->pos, 1) != 0) {
        goto end;
    }
    o->draw(o);
    o->drawn = 1;
    held = D_003BB520[o->kind]; /* D_003BB520: what each character holds (its model) */
    if (held[0] != 0) {
        Character_QueueHeldItemParts(held, &D_003559A0[o->character], o);
    }
end:
    return;
}


/* Runs func_001CF590, which is empty in the release (a leftover of the developers' tools). Runs every frame, from the
   frame draw (Ingame_RenderFrame).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Ingame_RunEmptyHook(void) {
    func_001CF590();
}


/* The square root of x, or 0 for 0. Used by the enemies' and characters' movement code for distances (83 places).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Math_SafeSqrt(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flSqrt(x);
}


/* The square root of x's size, sign dropped: -3 and 3 both give the square root of 3; 0 gives 0. Used by the angle
   helpers (get_yaw_between_points, get_pitch_between_points, get_matrix_yaw).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 sqrt_abs(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flAbsSqrt(x);
}

#include "drawcb.h"
#include "hit_shapes.h"
#include "effect_draw.h"

/* Draws an effect when its turn comes in the frame's draw jobs. Called when the effect's turn comes in the frame's draw
   list (from code not yet in C).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_DrawCallback(DrawCb *cb) {
    Effect_Draw(cb->arg);
}

void Character_DrawBlobShadow(DrawCb *cb);
#include "neptune_shark.h"
#include "ingame_decls.h"
#include "crow_actions.h"
/* Draws a character's round shadow: a dark disc model laid on the floor under the character, stretched to its size and
   length and turned its way. A draw job, run late in the frame. The player sees a dark round shape under characters on
   floors that have no drop shadow.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Character_DrawBlobShadow(DrawCb *cb) {
    DrawObjFull *o = cb->arg;
    Mat44 m;
    f32 p[3];
    u8 kind;
    s16 size;
    s16 id;
    Slot1468 *t;
    s32 k;
    f32 a;
    f32 b;

    /* Find the floor under the shadow's point, and sit 3 units above it. */
    set_shadow_from_shadow_def(o);
    p[0] = o->shadowX;
    p[2] = o->shadowZ;
    p[1] = 50.0f + o->pos[1]; /* the floor search starts 50 units above the character's feet */
    p[1] = 3.0f + Coll_GetFloorHeight(p, &kind, 0xFF);
    flmatInit(&m);
    /* Stretch the disc by the character's size (the second number of its unk1A8 record, not named yet) and the shadow's
       length, each divided by 100, plus 0.4. */
    size = ((s16 *)o->unk1A8)[1];
    a = 2.0f * (f32)size / 100.0f;
    b = (u32)o->shadowLength;
    b = (b + 2.0f * size) / 100.0f;
    a += 0.4f;
    b += 0.4f;
    flmatScaleFactor33(&m, a, 1.0f, b);
    Mtx_RotAngles(0, (u16)o->shadowHeading, 0, &m);
    m.m[3][0] = p[0];
    m.m[3][1] = p[1];
    m.m[3][2] = p[2];
    reset_texture_matrix();
    /* The effects' shadow model (model 5): its materials, then draw it without hiding what is behind. */
    t = &D_00389750; /* the effects' model slot */
    id = D_0038A774[Effect_FindModelIndex(5)][0]; /* D_0038A774: each effect model's first part */
    flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
    if (((ModelPart *)D_00389750.buf)[id].group != -1 && ((ModelPart *)t->buf)[id].group != 0) {
        for (k = 0; k < ((ModelPart *)t->buf)[id].nmats; k++) {
            flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[id].mats[k]]]);
        }
        if (((ModelPart *)t->buf)[id].lit != 0) {
            apply_part_render_state((RoomPart *)&((ModelPart *)t->buf)[id], NULL);
        } else {
            set_model_render_defaults();
        }
        flSetRenderState(RS_ZWRITE, 0);
        flExecuteClay(((ModelPart *)t->buf)[id].group, 0);
        flSetRenderState(RS_ZWRITE, 1);
    }
}

#include "effect.h"
#include "collection_f2.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_starting_up_decls.h"
#include "game_rooms_lights_decls.h"
#include "crow_actions.h"
#include "neptune_shark.h"
#include "cnf_work_f2_externs.h"
#include "game_player_decls.h"
#include "ingame_decls.h"
s32 flReloadTexture(s32 n, s32 *handles);

/* One part of an effect queued for sorted drawing (a DrawCb's arg). */
typedef struct {
    u8 unk0;
    u8 part;            /* 0x01: its part within the frame */
    u16 frame;          /* 0x02 */
    u32 flags;          /* 0x04 */
    EffDraw *eff;       /* 0x08 */
    f32 col[3];         /* 0x0C */
    u8 unk18[4];
    f32 uv[2];          /* 0x1C */
    u8 unk24[0x50 - 0x24];
    f32 alpha[0x20];    /* 0x50: per material */
} EffPart;

void Effect_BuildPartMatrix(EffDraw *e, EffPart *p, u32 flags, Mat44 *m);

/* Draws one queued part of a 3D effect (fire, smoke, a burst) when its turn comes in the frame's draw jobs: its texture
   slide, its materials (with the part's own fade and tint when its flags say so), its matrix and its lighting. Flags
   (p->flags): 0x400 added light; 0x8000 shown; 0x80 its own fade; 0x40 its own tint; 0x10000 does not hide what is
   behind. Called from code not yet in C; the player sees fire, smoke and bursts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_DrawQueuedPart(DrawCb *cb) {
    EffDraw *e;
    EffPart *p;
    EffDef *def;
    u8 *md;
    s16 k;
    s32 i;
    Mat44 m;
    Mat44 m2;
    Mat44 m3;
    EffMat mat;

    Lights_SetMode(1);
    p = cb->arg;
    e = p->eff;
    reset_texture_matrix();
    def = e->def;
    md = def->model;
    flmatInit(&m);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, (u32)NULL);
    /* The texture slide, then the blending. */
    flmatMakeTrans(&m3, p->uv[0], p->uv[1], 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m3);
    if (p->flags & 0x400) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    /* Only when the effect is in use, shown and the part is on. The effect's model record (md) is read by place, as the
       effect's model slot lays it out: at 8 bytes in its list of texture numbers, at 0x808 where its parts list is, at
       0x1024 the part numbers for each frame (16 a frame). A part with its own drawing settings (unk88) applies them;
       unk90[0] picks its lights; e->unk238 is the effect's light set (all not named yet). */
    if (e->active != 0 && e->visible != 0 && (p->flags & 0x8000)) {
        k = ((s16 (*)[16])(def->model + 0x1024))[p->frame][p->part];    /* the frame's part numbers */
        if ((*(RoomPart **)(md + 0x808))[k].model != -1 && (*(RoomPart **)(md + 0x808))[k].model != 0) {
            if ((*(RoomPart **)(md + 0x808))[k].unk88 != 0) {
                apply_part_render_state(&(*(RoomPart **)(md + 0x808))[k], NULL);
            }
            /* Each material, with the part's own fade and tint. */
            for (i = 0; i < (*(RoomPart **)(md + 0x808))[k].nTex; i++) {
                memcpy(&mat, gMaterials[*(u16 *)(md + 8 + (*(RoomPart **)(md + 0x808))[k].tex[i] * 2)], 0x4C);
                if (p->flags & 0x80) {
                    mat.col[3] = p->alpha[i];
                }
                if (p->flags & 0x40) {
                    mat.col[0] = p->col[0];
                    mat.col[1] = p->col[1];
                    mat.col[2] = p->col[2];
                }
                flSetRenderState((u8)(i + 0x3A), (u32)&mat);
            }
            /* Its place, then its lighting, by the part's light kind (2 or not). */
            Effect_BuildPartMatrix(e, p, p->flags, &m2);
            flSetRenderState(RS_MTX_SLOT(0), (u32)&m2);
            if ((*(RoomPart **)(md + 0x808))[k].unk90[0] == 2) {
                route_global_light_publication(e->unk238, 1);
            } else {
                route_global_light_publication(e->unk238, 0);
            }
            /* Draw it. */
            if (p->flags & 0x10000) {
                flSetRenderState(RS_ZWRITE, (u32)NULL);
                flExecuteClay((*(RoomPart **)(md + 0x808))[k].model, 0);
                flSetRenderState(RS_ZWRITE, 1);
            } else {
                flSetRenderState(RS_ZWRITE, 1);
                flExecuteClay((*(RoomPart **)(md + 0x808))[k].model, 0);
            }
        }
    }
}


/* Lets go of the movie an effect was showing. Runs when a room or scene is left and its memory let go
   (Room_ClearForLeaving, release_scene_subsystems).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_ReleaseMovie(void) {
    release_effect_movie();
}


/* A turn matrix from three angles (0x10000 is a full turn), turned front-back first, then up-down, then left-right.
   Used when shadows and turned pictures are built (draw_enemy_shadow, Points_RotateAboutCenter).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void build_zyx_rotation_matrix(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* Slides the textures drawn next by pos (a texture slide moves the picture across a surface). Used when held-back
   see-through parts are drawn (draw_sorted_part, draw_sorted_skinned_part).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_texture_matrix_translation(f32 *pos) {
    Mat44 m;

    flmatMakeTrans(&m, pos[0], pos[1], pos[2]);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
}

/* Works out how far to slide a shiny surface's reflection (u across, v down), from which way the surface and the camera
   face, so the reflection moves as you look around. The two calls whose answers are thrown away (the angles from pos to
   the camera) do nothing; the original makes them too. The turn is multiplied by four (<< 2), so the reflection slides
   four times as fast as the surface turns. Runs for each shiny part drawn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void get_env_map_offsets(f32 *pos, s16 *rot, f32 *mat, f32 *u, f32 *v) {
    u16 a;
    f32 x;
    f32 y;
    f32 c;
    f32 d;
    f32 ofs;

    a = get_matrix_yaw(mat);
    x = (f32)(u32)(u16)(0x10000 - rot[1]) / 65536.0f;
    y = (f32)(u32)(u16)(0x10000 - rot[0]) / 65536.0f;
    c = (f32)(u32)get_yaw_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    d = (f32)(u32)get_pitch_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    get_yaw_between_points(pos, gCameraPos);
    get_pitch_between_points(pos, gCameraPos);
    ofs = (f32)(s32)(u16)((0x10000 - a) << 2) / 65536.0f;
    *u = flFraction(ofs + (x + c));
    ofs = 0.0f;
    *v = flFraction(ofs + (y + d));
}

/* Slides the textures drawn next for a shiny surface facing rot, seen by the camera; the slide is five times as fast as
   get_env_map_offsets's. Runs for each shiny part of a thing with its own model (draw_object_model).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_env_map_texture_matrix(f32 *pos, s16 *rot) {
    f32 x;
    f32 c;
    f32 y;
    f32 d;
    f32 u;
    Mat44 m;

    x = (f32)(u32)(u16)(0x10000 - rot[1]) / 65536.0f;
    y = (f32)(u32)(u16)(0x10000 - rot[0]) / 65536.0f;
    c = (f32)(u32)get_yaw_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    d = (f32)(u32)get_pitch_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    x *= 5.0f;
    c *= 5.0f;
    y *= 5.0f;
    d *= 5.0f;
    u = flFraction(x + c);
    flmatMakeTrans(&m, u, flFraction(y + d), 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
}

/* Slides the textures drawn next by the reflection offsets of get_env_map_offsets. Runs for each shiny part of a
   character or enemy (Model_DrawParts).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_env_map_texture_matrix_at(f32 *pos, s16 *rot, f32 *mat) {
    Mat44 m;
    f32 u;
    f32 v;

    get_env_map_offsets(pos, rot, mat, &u, &v);
    flmatMakeTrans(&m, u, v, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
}

#pragma push
#pragma optimization_level 4
/* Draws one held-back see-through part when its turn comes, farthest first. It is lit from where its owner is (players
   and NPCs by a bone, others 100 units above where they stand), then drawn with its materials at its noted place. Runs
   late in the frame, from the draw list, for each held-back part.

   match: built at the compiler's level 4, as the original.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_sorted_part(DrawCb *cb) {
    Slot1468 *model;
    SortedPart *s;
    DrawObjFull *o;
    ModelPart *part;
    s32 off;
    f32 pos[4];
    s32 i;

    Lights_SetMode(2);
    s = cb->arg;
    o = s->obj;
    model = s->model;
    /* Light it from where its owner is. */
    switch (o->type) {
    case 0:
    case 1:
        /* Lit from where the thing is: a player or NPC (types 0, 1) at its unk82C bone (not named yet), an enemy (2)
           100 units above its feet. */
        flmatGetTrans(pos, (void *)o->model->unk82C);
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    case 2:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        pos[1] += 100.0f;
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    }
    /* Its lighting and blending (added light when shiny), its slide and materials, then draw it. match: the part's
       offset is a local of its own, as the original. */
    off = s->part * sizeof(ModelPart);
    part = (ModelPart *)model->buf;
    part = (ModelPart *)(off + (s32)part);
    if (part->lit != 0) {
        apply_part_render_state((RoomPart *)part, NULL);
    } else {
        set_model_render_defaults();
    }
    flSetRenderState(RS_COLOR2, -1);
    if (s->env != 0) {
        /* RS_BLEND 0x12 adds the part's light to what is behind (a glow); 0x32 is the normal see-through blend. */
        flSetRenderState(RS_BLEND, 0x12);
    } else {
        flSetRenderState(RS_BLEND, 0x32);
    }
    set_texture_matrix_translation(&s->envU);
    for (i = 0; i < ((ModelPart *)model->buf)[s->part].nmats; i++) {
        flSetRenderState((u8)(i + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[s->part].mats[i]]]);
    }
    flSetRenderState(RS_MTX_SLOT(0), (u32)&s->m);
    flSetRenderState(RS_ZWRITE, 1);
    flExecuteClay(((ModelPart *)model->buf)[s->part].group, 0);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* As draw_sorted_part, for a glowing part: it is drawn with its bones from its glow pass's work memory instead of one
   matrix. Runs late in the frame, from the draw list, for each held-back skinned part.

   match: built at the compiler's level 4, as the original.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_sorted_skinned_part(DrawCb *cb) {
    Slot1468 *model;
    SortedPart *s;
    DrawObjFull *o;
    ModelPart *part;
    s32 off;
    f32 pos[4];
    s32 i;

    Lights_SetMode(2);
    s = cb->arg;
    o = s->obj;
    model = s->model;
    /* Light it from where its owner is. */
    switch (o->type) {
    case 0:
    case 1:
        /* Lit from where the thing is: a player or NPC (types 0, 1) at its unk82C bone (not named yet), an enemy (2)
           100 units above its feet. */
        flmatGetTrans(pos, (void *)o->model->unk82C);
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    case 2:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        pos[1] += 100.0f;
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    }
    /* Its lighting, blending, slide and materials, then draw it with its bones. */
    off = s->part * sizeof(ModelPart);
    part = (ModelPart *)model->buf;
    part = (ModelPart *)(off + (s32)part);
    if (part->lit != 0) {
        apply_part_render_state((RoomPart *)part, NULL);
    } else {
        set_model_render_defaults();
    }
    flSetRenderState(RS_COLOR2, -1);
    if (s->env != 0) {
        /* RS_BLEND 0x12 adds the part's light to what is behind (a glow); 0x32 is the normal see-through blend. */
        flSetRenderState(RS_BLEND, 0x12);
    } else {
        flSetRenderState(RS_BLEND, 0x32);
    }
    set_texture_matrix_translation(&s->envU);
    for (i = 0; i < ((ModelPart *)model->buf)[s->part].nmats; i++) {
        flSetRenderState((u8)(i + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[s->part].mats[i]]]);
    }
    /* The part's own bone matrix list: unk818 (not named yet), 0x42 (66) words a part. */
    flSetMatrixList(model->unk818 + s->part * 0x42, Model_GetSkinWorkArea(s->glow));
    flExecuteClay(((ModelPart *)model->buf)[s->part].group, 0);
}
#pragma pop

typedef struct {
    s16 v[4];
} Quad16;

/* An object drawn from a model of its own, kept inside it. */
typedef struct {
    u8 unk0;
    s8 active;          /* 0x01 */
    u8 unk2[6];
    u8 shown[0x10];     /* 0x08: per part */
    s16 rot[4];         /* 0x18: the angles its surfaces face (for the environment map) */
    f32 pos[3];         /* 0x20 */
    u8 unk2C[0x70 - 0x2C];
    u8 slot[0x820];     /* 0x70: a model slot's header (Slot1468) */
    FlBone *bones[4];   /* 0x890: its skeleton blocks (Slot1468.unk820) */
} OwnModelObj;

void draw_object_model_cb(DrawCb *cb);
void draw_object_model(void *obj);

void flSetSkinTransMatrixList(s32 h, u32 a);

/* Draws a thing that carries its own model (kind 10). When one of its shown parts is lit, the whole thing waits to be
   drawn in order of distance; else it is drawn now. "lit" here is the part's flag for having drawing settings of its
   own (apply_part_render_state), not light. Runs every frame for each such thing, from Actor_DrawByKind.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_own_model_object(void *obj) {
    OwnModelObj *o = obj;
    f32 pos[3];
    ModelPart *part;
    Slot1468 *m;
    s32 sorted;
    s32 i;

    if (o->active == 0) {
        return;
    }
    m = (Slot1468 *)o->slot;
    sorted = 0;
    for (i = 0; i < ((Slot1468 *)o->slot)->nparts; i++) {
        part = &((ModelPart *)m->buf)[i];
        if (part->group != -1 && part->group != 0 && o->shown[i] != 0 && part->lit != 0) {
            sorted = 1;
        }
    }
    if (sorted) {
        if (o->bones[0]->nbones >= 2) {
            flmatGetTrans(pos, o->bones[2]);
        } else {
            *(Vec3 *)pos = *(Vec3 *)o->pos;
        }
        DrawCb_AddByCameraDistance(draw_object_model_cb, o, pos);
    } else {
        draw_object_model(o);
    }
}

/* Draws a thing's own model: each shown part with its materials and bones. Lit parts get a reflection (an environment
   map) that follows the thing's turn. Runs every frame for each thing with its own model (draw_own_model_object), or
   late from the draw list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_object_model(void *obj) {
    OwnModelObj *o = obj;
    ModelPart *part;
    Slot1468 *m;
    s16 rot[4];
    f32 pos[3];
    Mat44 mat;
    s32 i;
    s32 h;
    s32 j;

    Lights_SetMode(2);
    m = (Slot1468 *)o->slot;
    if (o->bones[0]->nbones >= 2) {
        flmatGetTrans(pos, o->bones[2]);
    } else {
        *(Vec3 *)pos = *(Vec3 *)o->pos;
    }
    /* Light it from where it is. */
    sample_position_sector(pos);
    /* No texture slide, normal blending, no tint, then hand over its bones. */
    flmatMakeTrans(&mat, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&mat, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&mat);
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_COLOR2, -1);
    h = Model_GetSkinWorkArea(0xFF);
    flSetSkinTransMatrixList(h, *m->blocks);
    *(Quad16 *)rot = *(Quad16 *)o->rot;
    rot[1] = get_matrix_yaw((f32 *)o->bones[2]);
    /* Each shown part: its materials and look, its bones, its reflection, then draw it. */
    for (i = 0; i < m->nparts; i++) {
        part = &((ModelPart *)m->buf)[i];
        if (part->group != -1 && part->group != 0 && o->shown[i] != 0) {
            for (j = 0; j < ((ModelPart *)m->buf)[i].nmats; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[m->ids[((ModelPart *)m->buf)[i].mats[j]]]);
            }
            if (((ModelPart *)m->buf)[i].lit != 0) {
                apply_part_render_state((RoomPart *)&((ModelPart *)m->buf)[i], NULL);
            } else {
                set_model_render_defaults();
            }
            /* The part's own bone matrix list: unk818 (not named yet), 0x42 (66) words a part. */
            flSetMatrixList(m->unk818 + i * 0x42, h);
            if (((ModelPart *)m->buf)[i].lit != 0) {
                flmatGetTrans(pos, o->bones[2]);
                set_env_map_texture_matrix(pos, rot);
            }
            flExecuteClay(((ModelPart *)m->buf)[i].group, 0);
        }
    }
}

/* draw_object_model_cb: cb stands for callback. Draws a thing's own model when its turn comes in the frame's draw jobs.
   Runs late in the frame, from the draw list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_object_model_cb(DrawCb *cb) {
    draw_object_model(cb->arg);
}
