// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > avatar_scene_f1.c */
/* NETWK.BIN, File 1: the 3D lobby where eight avatars stand and walk.
   AvatarScene_StepStart sets the scene up: Avatar_LoadAll loads the eight models (Avatar_LoadModelFile), and
   AvatarScene_LoadLights and AvatarScene_LoadFog read the scene's files. Each frame Avatar_StickToButtons turns the
   stick into walking, AvatarGrid_CheckPosition says what the fifty-unit grid holds where an avatar steps (the hit
   tests are in hit_geometry_f1.c), Avatar_SetMotion changes its motion, Avatar_HoldAction keeps an action going and
   Avatar_ShowTextLines shows its text. AvatarScene_MoveDebugCamera is a developer camera on
   the pad. Times are frames at 30 a second; distances are game units.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/render_state.h"
#include "capcom/types_4.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "netwk_f2_screens.h"
#include "room_change_decls.h"
#include "cam_height_step.h"
#include "engine_files_and_disc_decls.h"
#include "engine_models_and_animation_decls.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_decls.h"
#include "shared_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_drawing_decls.h"
#include "avatar_scene_f1_decls.h"
#include "lobby_lights_and_grid_f1_decls.h"

/* The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position.
   Called every frame while a lobby figure slides along the floor grid.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 AvatarGrid_CheckPosition(s32 *cell, f32 *pos, NetGridMap *g) {
    s8 r = 0;

    if (cell == 0 || pos == 0) {
        return -1;
    }
    if ((s8)xz_to_grid_coords(cell, pos, g) != 0) {
        if (g->blocked[cell[0]][cell[1] >> 5] & (1 << (cell[1] & 0x1F))) {
            r = 1;
        }
    } else {
        r = 2;
    }
    return r;
}

typedef struct {
    s32 pad0;
    f32 color[4];       /* 0x4 */
    f32 pad14[8];
    f32 dir[3];         /* 0x34 */
    f32 pad40[11];
} NetFogState;


/* Loads a lobby scene's light file (data/rom/netwk/ followed by the name scene holds; the function's name says fog, but
   the code sets a light) and makes its first record the scene's main light, the one that lights the 3D lobby and its
   figures: its colour, and the direction it shines from (a fixed starting direction turned by the record's two
   angles). The lobby's scene loading (load_lobby_scene_files) runs it when the 3D lobby is set up; the player sees
   the lobby's lighting. Name: worked out
   from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AvatarScene_LoadFog(s32 scene) {
    Vec3 axis = D_005DE368;
    char name[64];
    NetSceneFogHead *head = gOptionsWorkMemory[0];
    Mat44 mat;
    NetFogState fog;
    u8 *rec;
    s32 count;

    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        count = head->count;
        /* Only a file of type 2 with at least one record. */
        if (head->type != 2 || count == 0) {
            return;
        }
        {
            u8 *data = (u8 *)((u32)gOptionsWorkMemory[0] + (u32)head->offset);

            memset(&fog, 0, 0x68);
            rec = data + 0x24;
        }
        /* The colour (four numbers), then the direction: the fixed starting direction turned by the record's two
           angles. */
        memcpy(fog.color, rec, 0x10);
        Mtx_SetAngles(*(s32 *)(rec + 0x30), *(s32 *)(rec + 0x34), 0, &mat);
        flvecApplyMat33(fog.dir, &axis.x, &mat);
        flSetRenderState(RS_LIGHT(0), (u32)&fog);
    }
}

/* The avatar scene's step state: the step at 0x11 and the delay counter at 0x16. */
typedef struct {
    u8 pad0[0x11];
    s8 step;
    u8 pad12[4];
    s16 delay;
} AvatarSceneStep;

void Avatar_LoadAll(void);

/* One step of the 3D lobby's start-up, once a frame as the login finishes (LoginFinish_RunStep); the player sees the
   music fade, the screen fade in, a loading picture, and then the lobby with its figures. Answers 1 once the last step
   ran. With the second kind of account (the kind chosen at the start; no 3D lobby) it answers 1 at once.
   Steps: 0 fade the music out over 10 frames, wait 11 (10 down to below 0); 1 clear the screen's widgets, run
   func_34AAE0 (not named yet), stop the music, wait 11 frames more; 2 fade in; 3 draw the loading picture; 4 load the
   eight figures (Avatar_LoadAll), fade out, done.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 AvatarScene_StepStart(AvatarSceneStep *s) {
    switch (s->step) {
    case 0:
        /* The second kind of account: done at once. */
        if (D_008B90A3[0] == 0) {
            s->delay = 10;
            s->step++;
            configure_stream_channel_level_ramp(0, 0, 10);
            break;
        }
        return 1;
    case 1:
        if (--s->delay < 0) {
            clear_overlay_callback_pool();
            s->step++;
            func_34AAE0();
            stop_music();
            s->delay = 0; /* stored again at once, as in the original */
            s->delay = 10;
        }
        break;
    case 2:
        if (--s->delay < 0) {
            fade_screen_in(0, 1);
            s->step++;
        }
        break;
    case 3:
        Loading_DrawPictureThrice();
        s->step++;
        break;
    case 4:
        Avatar_LoadAll();
        fade_screen_out(0, 1);
        return 1;
    }
    return 0;
}

/* Returns where a lobby avatar's record is (the eight records are 4,320 bytes each).
   Called whenever the lobby's figures are set up, cleared or drawn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Avatar_Get(s32 slot) {
    s32 record = gScreenWorkMem[0];
    record += slot * 0x10E0;
    return record;
}
typedef struct {
    f32 a[4];           /* 0x0 */
    f32 b[4];           /* 0x10 */
    f32 c[3];           /* 0x20 */
    f32 d;              /* 0x2C */
    f32 e;              /* 0x30 */
} NetSceneLightRec;

typedef struct {
    s32 type;
    s32 count;
    s32 offset;
    u8 pad[0x68];
    NetSceneLightRec recs[1];   /* 0x74 */
} NetSceneLightHead;

void *NodePool_AddRecord(void *src, u8 a, u8 b, void *pool);

/* Loads a scene's light file and adds each of its records (a light: two colours, a direction and two more numbers) to
   the pool, which it first clears (448 bytes). The lobby's scene loading (load_lobby_scene_files) runs it when the 3D
   lobby is set up; the player sees the lobby's lights.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AvatarScene_LoadLights(void *pool, s32 scene) {
    NetSceneLightHead *head;
    char name[64];
    NetSceneLightRec rec;
    u32 i;
    NetSceneLightHead *base;
    NetSceneLightRec *src;
    s32 count;

    memset(pool, 0, 0x1C0);
    head = (NetSceneLightHead *)gOptionsWorkMemory[0];
    gNodePoolCount = 0;
    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        count = head->count;
        if (head->type != 4 || count == 0) {
            return;
        }
        /* Where the records start in the loaded file. Code note: both sides of the sum are unsigned, as the original
           has it. */
        base = (NetSceneLightHead *)((u32)gOptionsWorkMemory[0] + (u32)head->offset);
        for (i = 0; i < base->count; i++) {
            src = &base->recs[i];
            memcpy(rec.a, src->a, 0x10);
            memcpy(rec.b, src->b, 0x10);
            memcpy(rec.c, src->c, 0xC);
            rec.d = src->d;
            rec.e = src->e;
            NodePool_AddRecord(&rec, 0, 1, pool);
        }
    }
}

/* Adds two numbers. Code note: Avatar_LoadAll needs it to rebuild the original's instructions. Name: worked out from
   what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline s32 Sum(s32 a, s32 b) {
    return a + b;
}

/* Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row along the x
   line, 100 game units apart from -400. AvatarScene_StepStart runs it in its last step; a mark keeps it from running
   twice.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_LoadAll(void) {
    s32 i;
    s32 j;
    DrawObjFull *o;
    Slot1468 *m;

    if (D_008B90EC[0] == 0) {
        o = (DrawObjFull *)gScreenWorkMem[0];
        for (i = 0; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
            load_avatar_model_resources((u8 *)o);
            load_mp80_motion_table((u8 *)o);
            /* The model slots follow the eight avatars' records. */
            m = &((Slot1468 *)Sum(gScreenWorkMem[0], 8 * 0x10E0))[((u8 *)o)[3]];
            o->model = (ObjModel *)m;
            o->unk30 = o->character;
            for (j = 0; j < ((Slot1468 *)o->model)->nparts; j++) {
                o->unkF4[j] = 1;
            }
            o->scale[2] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[0] = 1.0f;
            flmatInit(o->mtx);
            o->pos[0] = -400.0f + 100.0f * i;
            o->moveScale = 1.0f;
        }
        D_008B90EC[0] = 1;
    }
}

typedef struct {
    s32 unk0;
    s32 tex;            /* 0x04: offset of the textures ({size, LZ data}...) */
    s32 unk8;
    s32 ntex;           /* 0x0C */
    s32 unk10;
    s32 model;          /* 0x14 */
    s32 unk18[3];
    s32 motion;         /* 0x24 */
    s32 unk28[22];
} NbdHeader;

/* Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC),
   unpacks its textures and builds its model and motions.
   Runs when a lobby figure's model loads.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_LoadModelFile(s32 slot, DrawObjFull *obj, Slot1468 *m) {
    NbdHeader hdr;
    s32 *motion;
    s32 i;
    char name[256];
    u8 *buf;
    u8 *out;
    s32 n;
    s32 size;
    u8 *p;
    s32 id;
    s32 tex;
    s32 count;
    s32 *model;

    /* A figure of kind 20 and up: clear two of its model's parts first (what they hold is not named yet). */
    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    /* The file's name: a computer-run character (npcModel) by its model number, a player's character by character and
       costume (form 1: the high detail model). */
    buf = (u8 *)gOptionsWorkMemory[0];
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, D_005ED840, D_005ED850, obj->character);
            break;
        default:
            if (obj->npcModel - 1 < 10) {
                sprintf(name, D_005ED860, D_005ED850, obj->npcModel - 1);
            } else {
                sprintf(name, D_005ED870, D_005ED850, obj->npcModel - 1);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, D_005ED840, D_005ED850, obj->character);
            break;
        case 0:
            sprintf(name, D_005ED880, D_005ED850, obj->character, obj->costume);
            break;
        default:
            sprintf(name, D_005ED8A0, D_005ED850, obj->character, obj->costume);
            break;
        }
    }
    /* Read the file; its header says where the textures, model and motions are. */
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    /* The key its textures are filed under in the picture store: 8 a figure, from 0x1000 (0x1100 for the high detail
       model), so each figure's pictures can be found and freed together. */
    if (obj->form == 1) {
        id = slot * 8 + 0x1100;
    } else {
        id = slot * 8 + 0x1000;
    }
    set_current_asset_registry_key(id);
    tex = hdr.tex;
    count = hdr.ntex;
    if (tex == 0) {
        return;
    }
    p = buf + tex;
    out = (u8 *)((s32)gOptionsWorkMemory[0] + 0x180000);
    /* Unpack each texture and file it under the avatar's asset key. */
    for (i = 0; i < count; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((s32)p + 4 + size);
    }
    flCompact();
    /* Build the model and its motions. */
    model = (s32 *)&hdr.model;
    if (*model == 0) {
        return;
    }
    motion = (s32 *)&hdr.motion;
    if (*motion == 0) {
        return;
    }
    set_model_load_render_state();
    build_model_from_raw_sections(m, 2, buf + *model, buf + *motion, NULL);
    flCompact();
}

/* A developer camera: with the camera pad's buttons it moves and turns the lobby camera. It moves 20 game units a step
   (100 with button 0x400 held) and turns 256 (of 0x10000 a full turn) a step; with the developer switch 0x4B on, it
   is slower (2 or 10, and 128). Button 0x4000 held sets 5 a step and changes the view's angle instead. One button
   combination (0x330) puts it back where it started. Which pad buttons the bits are has not been checked; the bits
   come from the developer pad's held word and the pad's button word.
   Its values: three moves for this frame (side, up and down, forward), the two turn angles, the view's angle (27 to
   start), the distance to the target (500 to start) and a far limit (200,000).
   Called every frame by the lobby's camera (update_camera), for the developers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AvatarScene_MoveDebugCamera(void) {
    f32 step;
    f32 turn;

    D_00306358[0] = 0.0f;
    D_00306354[0] = 0.0f;
    D_00306350[0] = 0.0f;
    /* That button combination: put the camera back where it started. */
    if (D_00306508[0] == 0x330) {
        gCameraTarget[2] = 0.0f;
        gCameraTarget[1] = 0.0f;
        gCameraTarget[0] = 0.0f;
        D_00306374[0] = 500.0f;
        gCameraPos[2] = 500.0f;
        D_0030636C[0] = 1.0f;
        D_00306380[0] = 27.0f;
        gCameraPos[1] = 0.0f;
        gCameraPos[0] = 0.0f;
        D_00306384[0] = 0;
        D_00306388[0] = 0;
        D_0030638C[0] = 0;
        D_00306368[0] = 0.0f;
        D_00306370[0] = 0.0f;
        D_00306378[0] = (f32)200000;
    }
    /* How fast it moves and turns: button 0x400 faster; the developer switch slower. */
    if (disabled_feature_query_zero(0x4B) == 0) {
        if (D_00306508[0] & 0x400) {
            step = 100.0f;
        } else {
            step = 20.0f;
        }
        turn = 256.0f;
    } else {
        if (D_00306508[0] & 0x400) {
            step = 10.0f;
        } else {
            step = 2.0f;
        }
        turn = 128.0f;
    }
    /* With button 0x4000 held: the view's angle (27 to start) goes up or down a step a frame, and buttons 0x800 and
       0x400 move the camera up and down. */
    if (D_00306508[0] & 0x4000) {
        step = 5.0f;
        if (D_00306500[0] == NET_PAD_BACK) {
            D_00306380[0] = 27.0f;
        }
        if (D_00306508[0] & 2) {
            D_00306380[0] = D_00306380[0] + 1.0f;
        }
        if (D_00306508[0] & 1) {
            D_00306380[0] = D_00306380[0] - 1.0f;
        }
        if (D_00306508[0] & 0x800) {
            D_00306354[0] = step;
        }
        if (D_00306508[0] & 0x400) {
            D_00306354[0] = -step;
        }
    }
    step /= 2.0f;
    /* Other buttons of the pad turn and move the camera. */
    if (gPadInputPorts->buttons & 0x100000) {
        D_00306384[0] += (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x200000) {
        D_00306384[0] -= (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x800000) {
        D_00306388[0] -= (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x400000) {
        D_00306388[0] += (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x20000) {
        D_00306358[0] = step;
    }
    if (gPadInputPorts->buttons & 0x10000) {
        D_00306358[0] = -step;
    }
    if (gPadInputPorts->buttons & 0x80000) {
        D_00306350[0] = step;
    }
    if (gPadInputPorts->buttons & 0x40000) {
        D_00306350[0] = -step;
    }
    if (D_00306508[0] & 0x2000) {
        D_00306354[0] = step;
    }
    if (D_00306508[0] & 0x1000) {
        D_00306354[0] = -step;
    }
}

/* Puts the lobby avatar's five animation layers on a new motion. A figure's body is moved by up to five motions at
   once (layers, for example the legs and the upper body); all five start the same motion here, from the motion table
   of the figure's character, at frame, blended in by blend. The lobby's figures call it when their motion changes
   (change_avatar_anim): the player sees the figure start walking, talking or standing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_SetMotion(u8 *avatar, s16 track, f32 frame, f32 blend) {
    /* Layers 1 and 0 from the figure's motion table (picked by its character), then note the motion in two places of
       the figure's record. */
    Avatar_StartMotionTrack(avatar, gAvatarMotions[avatar[0xB98]], track, frame, 1, blend);
    Avatar_StartMotionTrack(avatar, gAvatarMotions[avatar[0xB98]], track, frame, 0, blend);
    *(s16 *)(avatar + 0x212) = track;
    *(s16 *)(avatar + 0x1F2) = track;
    /* Clear what layers 2 to 4 were linked to in the model, and their notes, then start them too. */
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 2);
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 3);
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 4);
    memset(avatar + 0x224, 0, 0x20);
    memset(avatar + 0x244, 0, 0x20);
    memset(avatar + 0x264, 0, 0x20);
    Avatar_StartMotionTrack(avatar, gAvatarMotions[avatar[0xB98]], track, frame, 2, blend);
    Avatar_StartMotionTrack(avatar, gAvatarMotions[avatar[0xB98]], track, frame, 3, blend);
    Avatar_StartMotionTrack(avatar, gAvatarMotions[avatar[0xB98]], track, frame, 4, blend);
}

typedef struct { u8 unk0[3]; s8 unk3; s8 unk4; s8 unk5; u8 unk6[2]; s8 unk8; u8 unk9[7]; void *unk10; } NetBubble;

/* Keeps an avatar's action going for at least 30 frames (1 second): a new request starts it, with sound 0 on its
   figure; the 1-second timer starts over whenever the request changes; when it runs out the action ends, with sound
   1. (Its notes' type is called a bubble; what the player sees of the action has not been checked.) Its notes: unk5
   the request, unk3 the one showing, unk4 its state (0 idle, 1
   showing), unk8 the timer. create_avatar_hold_task starts it as a task; it runs every frame for each avatar in the
   3D lobby. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_HoldAction(NetBubble *b) {
    switch (b->unk4) {
    case 0:
        /* Idle: start a new request. */
        if (b->unk5 != 0) {
            b->unk3 = b->unk5;
            b->unk5 = 0;
            b->unk4 = 1;
            b->unk8 = 0x1E;
            if (b->unk10 != 0) {
                play_actor_sound_unless_dialog(b->unk10, 0);
            }
        }
        break;
    case 1:
        /* Running: count down, start over on a change, end at 0. */
        if (b->unk3 != b->unk5) {
            b->unk8 = 0x1E;
        }
        if (--b->unk8 < 0) {
            b->unk4 = 0;
            b->unk5 = 0;
            if (b->unk10 != 0) {
                play_actor_sound_unless_dialog(b->unk10, 1);
            }
        }
        break;
    }
}

/* Turns the stick into walking buttons for an avatar in the 3D lobby: the stick's heading, taken from the camera's
   view, against the avatar's facing picks a sector from a table of five angle ranges; every sector presses forward,
   and all but the first also left or right by which side the turn is. Then it works out the newly pressed and
   released buttons. update_lobby_avatars runs it every frame while the player walks their avatar. Angles: 0x10000 is
   a full turn (the turn's top bit, 0x8000, says which side). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_StickToButtons(DrawObjFull *o) {
    u32 buttons = 0;
    u16 i;
    u16 d;
    u16 sector;

    if (o->ctrl.rmag != 0) {
        s32 heading = o->ctrl.rangle + (s16)Geom_HeadingTo(gCameraPos, gCameraTarget);
        d = heading - o->unk92;
        o->stickHeading = heading;
        /* Find the sector the turn falls in. */
        for (i = 0; i < 5; i++) {
            if (d >= D_005D61C0[i][0] || d <= D_005D61C0[i][1]) {
                sector = i;
                break;
            }
        }
        switch (sector) {
        case 0:
            buttons |= 1;
            break;
        case 1:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        case 2:
        case 3:
        case 4:
        default:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        }
        /* Replace the direction buttons with these, and work out what changed since last frame. */
        o->ctrl.cur &= 0xFFF0FFF0;
        o->ctrl.cur |= buttons;
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
    }
}

/* A lobby avatar, as this file's two action steps read it. */
typedef struct {
    u8 pad0[3]; u8 unk3; u8 unk4; u8 pad5[5]; u8 unkA; s16 unkC; u8 pad1[0x28 - 0xE]; s32 unk28; LobbyTextLine *unk2C;
    u8 pad30[8];
    f32 pos[3];                     /* 0x38: where it stands */
    u8 pad44[0x92 - 0x44]; s16 unk92; u8 pad94[6]; s16 unk9A; u8 pad9C[0x1F1 - 0x9C]; s8 unk1F1;
    u8 pad1F2[0xB98 - 0x1F2]; u8 unkB98; u8 padB99[2]; s8 unkB9B; u8 padB9C[0xBB4 - 0xB9C]; u16 unkBB4;
    u8 padBB6[0xC34 - 0xBB6];
    f32 target[3];                  /* 0xC34: where it walks to */
    u8 padC40[0xF78 - 0xC40]; s32 unkF78;
} LobbyAvatar;
void change_avatar_anim_default(void *, s32);

/* An avatar's talking action: plays its text lines one after another, each drawn centred near the bottom of the screen
   (350 down, 20 dots high) until its frame count runs out, or at once when the figure's "skip" mark is set (bit 0x20
   of its flags, unkF78); after the last line the action ends. A line's "last" field is 0 on the last line (despite
   its name; any other value says more lines follow). The figures' action steps
   (dispatch_eight_lobby_avatar_action_modes) run it every frame while the avatar talks. Name: worked out from what it
   does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_ShowTextLines(LobbyAvatar *a) {
    LobbyTextLine *line;
    LobbyTextSet *set;
    s32 n;
    s32 idx;

    switch (a->unkA) {
    case 0:
        /* Start: take the avatar's lines from the scene's text set, start the talking motion (motion 100). */
        set = D_0062EAF8[0];
        idx = a->unkB98;
        line = set->unk10[idx];
        line += a->unkBB4;
        a->unk28 = set->unkC;
        a->unk2C = line;
        a->unkC = line->frames;
        a->unkA++;
        latch_anim_target_frame_cross((u8 *)a, 30.0f);
        change_avatar_anim_default(a, 0x64);
        break;
    case 1:
        /* Each frame: next line when the time is up; else draw this line, centred by its length (10 dots a letter). */
        if (a->unkF78 & 0x20) {
            a->unkC = 0;
        }
        line = a->unk2C;
        if (--a->unkC < 0) {
            if (line->last == 0) {
                a->unkA++;
                a->unkB9B = 0;
            } else {
                a->unk2C = line + 1;
                a->unkC = line[1].frames;
            }
        } else {
            ui_draw_set_color(0);
            {
                char *text = line->text; /* Code note: a copy of its own, as the original has it */
                for (n = 0;; n++) {
                    if (text[n] == 0 || text[n] == 0xA) {
                        break;
                    }
                }
            }
            ui_draw_set_size(0x14);
            draw_lobby_text(0x140 - n * 10 / 2, 0x15E, 2, line->text);
        }
        break;
    case 2:
        /* Done: end the action. */
        a->unkB9B = 0;
        set_avatar_action((s8 *)a, 0);
        break;
    }
}

/* An avatar's entry action in the 3D lobby. When it is to appear at once (its walk-in mark, unk4, clear) it is put at
   its place (the scene's point for its place number, unk3, counting after the first point) facing the camera, and the
   action ends. Otherwise it starts at the scene's first point, waits 9 frames (8 down to below 0), walks to its place
   (motion 101), and once within 10 game units turns to face the camera over 17 frames, about half a second; then the
   action ends. The figures' action steps (dispatch_eight_lobby_avatar_action_modes) run it every frame while the
   avatar enters. Name: worked out from what it does (first given by a fan's
   label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_WalkToPlace(LobbyAvatar *a) {
    f32 *p;

    switch (a->unkA) {
    case 0:
        /* Start: put it at its place at once, or at the first point with its place as the target. */
        p = D_0062EAF8[0]->unk8;
        if (a->unk4 == 0) {
            p += (a->unk3 + 1) * 3;
            a->pos[0] = p[0];
            a->pos[1] = p[1];
            a->pos[2] = p[2];
            a->unk92 = func_005469A0(a->pos, gCameraPos);
            set_avatar_action((s8 *)a, 0);
        } else {
            a->pos[0] = p[0];
            a->pos[1] = p[1];
            a->pos[2] = p[2];
            p += (a->unk3 + 1) * 3;
            a->target[0] = p[0];
            a->target[1] = p[1];
            a->target[2] = p[2];
            a->unkA++;
            a->unkC = 8;
            request_avatar_hold((s32)a);
        }
        break;
    case 1:
        /* Wait 9 frames, then walk, facing the target. */
        if (--a->unkC < 0) {
            a->unkA++;
            a->unkC = 0;
            change_avatar_anim_default(a, 0x65);
            a->unk92 = func_005469A0(a->pos, a->target);
        }
        break;
    case 2:
        /* Near the place: work out the turn to the camera, a sixteenth a frame. */
        if (distance_between_points_ignoring_y(a->pos, a->target) < 10.0f) {
            a->unkC = 0x10;
            a->unk9A = func_005469A0(a->pos, gCameraPos);
            a->unk9A = (f32)(a->unk92 - a->unk9A) / (f32)a->unkC;
            a->unkA++;
            a->unk1F1 |= 1;
            change_avatar_anim((u8 *)a, 0x65, 60.0f, 15.0f);
        }
        break;
    case 3:
        /* Turn, then end the action. */
        if (--a->unkC < 0) {
            set_avatar_action((s8 *)a, 0);
        } else {
            a->unk92 -= a->unk9A;
        }
        break;
    }
}
