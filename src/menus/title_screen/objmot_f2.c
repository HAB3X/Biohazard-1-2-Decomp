/* FILE 2 ONLY | menus > title screen > objmot_f2.c */
/* File 2's COLLECTION 3D viewer: the screen that shows the characters and other models you have unlocked, turning them
   and playing their motions. Its code is File 2's own copy of character code from GAME.BIN (motions and movement) and
   SUBMAIN.BIN (ingame.c and skel.c), pointed at this program's own data; "As GAME's X" in an opening names the function
   it copies. A motion track is one motion playing on a character; tracks can blend into each other.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "motion.h"
#include "vu0.h"
#include "collection.h"
#include "actor_step.h"
#include "cam_height_step.h"
#include "engine_starting_up_decls.h"
#include "menus_collection_decls.h"
#include "menus_title_screen_decls.h"
#include "shared_decls.h"
#include "shared_types.h"
#include "game_enemies_shared_types.h"
#include "sce.h"
#include "enemy_splash.h"
#include "engine_drawing_decls.h"
#include "menus_title_screen_f2_decls.h"
#include "game_player_decls.h"
#include "objmot_f2_decls.h"
#include "scene.h"
#include "game_rooms_lights_decls.h"
#include "enums/actor_type.h"

#define R(o) ((f32 *)(o)->unk4E4)

void set_motion_tracks_to_loop(DrawObjFull *o);

/* Makes every motion track of character o start over when it reaches its end. A motion track is one motion (a
   recorded movement, such as standing or walking) playing on the character. The character holds two sets of tracks
   (from byte 0x1E4 and from byte 0x364 of its record, 0x20 bytes per track); this sets each track's loop switch (its
   byte 0xC) to 1 in both. The viewer calls it each time it starts a character's motion, so the motion repeats while
   the player looks at the model.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_motion_tracks_to_loop(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->layerCount; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* Moves a motion track (one motion playing on a character) on by speed frames. GAME.BIN, the main game program, has
   the same code as Actor_AdvanceTrackFrame. In: l, the track; speed, frames to move (below 0 plays it backwards). Out:
   0 still playing, 1 reached the end, 2 looped back round, 3 the motion has no length. The track's flags byte holds
   marks: 0x40 "the end was reached this frame", 0x20 "it looped this frame", 0x10 "held still". The track's length is
   unk4 (in frames), its loop frame unk8 (where a loop starts again) and its loop switch unkC (not 0: it repeats).
   step_motion_track calls it for each track, every frame the COLLECTION's 3D viewer plays a motion.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 advance_motion_track(ActorMotionTrack *l, f32 speed) {
    f32 over;

    /* Clear last frame's end and loop marks; a held track does not move. */
    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    /* A motion with no length (end frame 0): it ends at once. */
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    /* Forwards: past the end, a looping track goes back to its loop frame (unk8) plus what ran over; else it stops at
       the end. */
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        /* Exactly at the end, or the next step would pass it: the end is reached. */
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        /* Backwards: at frame 0 or below, go round to the end. */
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}


void Anim_PoseLayer(void *anim, f32 frame, u16 layer);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, MotionRoot *root);
u8 blend_motion_track(DrawObjFull *o, u16 layer);
void Viewer_TakeRootDelta(DrawObjFull *o, ModelMotion *a);

/* Gives x back unchanged. It changes nothing in the game; it exists only so the rebuilt code reads values in the
   original's order (step_motion_track uses it).
   Name: worked out from what it does.
   Code note: reading a value through it makes the compiler load it first, as the original does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Value(f32 x) {
    return x;
}

void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);

/* Mixes a motion track (one motion playing on the character) from the pose saved when its motion started into the new
   motion's pose, a little more each frame, so the character changes motion smoothly. GAME.BIN has the same code as
   blend_actor_motion_track. On track 0 it also mixes the root's movement (the root is the body's centre bone, which
   carries the whole model when it walks). In: o, the character; layer, the track. Out: the blend frames left (0 when
   not blending). It runs every frame a track plays (step_motion_track) and once as a motion starts
   (start_track_motion).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 blend_motion_track(DrawObjFull *o, u16 layer) {
    void **m;
    ActorMotionTrack *l;
    f32 w;
    f32 inv;

    /* Not blending (the track's "blending" mark, 8, is clear) or no frames left: nothing to do. */
    if (!(((ActorMotionTrack *)&o->motionTracks[0].frame)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    /* Move the mix on, eased along a smooth curve that changes slowly at the start and end; w is the new pose's share
       (0 to 1). */
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    inv = 1.0f - w;
#else
    inv = 1.0 - w;
#endif
    /* Mix the bones. */
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ModelMotion *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    /* Track 0: mix the root's movement too, from the saved values (when the track's mark 0x10, "blend from the saved
       movement", is set) or the current ones. */
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    /* One frame less; at 0 the blend is over. */
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}

/* Plays a motion track on by speed frames and poses the character's bones to match. GAME.BIN has the same code as
   advance_track_and_extract_motion. On track 0 it keeps the root's movement for the frame (how far the body's centre
   bone moved). In File 2's viewer, track 0 running past its end while the viewer's "back to start" switch
   (gCollectionWork->unkD5) is on puts the character back at its starting place. In: o, the character; layer, the
   track; speed, frames. Out: advance_motion_track's answer. step_motion_tracks calls it for each track, every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 step_motion_track(DrawObjFull *o, u16 layer, f32 speed) {
    f32 end;
    ModelMotion **m;
    ActorMotionTrack *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((ObjLayers *)o)->l[layer];
    m = (ModelMotion **)o->model;

    /* At 30 frames a second each frame moves twice as far. */
    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    /* Past the end with the switch on: back to the start, 110 game units down (y -110). */
    end = l->start + speed;
    if (end >= l->unk4 && layer == 0 && gCollectionWork->unkD5 != 0 && end > l->unk4) {
        o->pos[2] = 0.0f;
        o->pos[0] = 0.0f;
        o->pos[1] = -110.0f;
        R(o)[0] = 0.0f;
        R(o)[1] = 0.0f;
        R(o)[2] = 0.0f;
    }
    prev = l->start;
    /* Move the track on. */
    r = advance_motion_track(l, speed);
    /* Track 0 looped: this frame's movement is two pieces added together: from where the track was to the motion's
       end, then from the loop frame to where it is now. */
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            Anim_PoseLayer((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_motion_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    Anim_PoseLayer((*m)->anim, l->start, layer);
    if (layer == 0) {
        /* Track 0: take the root's movement for the frame. */
        Viewer_TakeRootDelta(o, *m);
    }
    blend_motion_track(o, layer);
    return r;
}

/* Plays all of o's motion tracks on by speed frames, track 0 last. GAME.BIN has the same code as
   Actor_AdvanceMotionTracks, without its first call. A track whose hold switch is on (value 1 in its byte 0x1A; byte
   0x1FE + 0x20 per track in the character's record) is held still. For a player it also notes in motionPassed whether
   the motion has passed its mark frame (value 0x80) and, for this console's player, whether any button in 0xF3F is
   held (value 0x40). Out: track 0's answer, -1 when it is held. step_viewer_character calls it every frame the viewer
   plays the character's motion.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 step_motion_tracks(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    /* Tracks 1 and up first. */
    for (i = 1; i < (u8)o->layerCount; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            step_motion_track(o, i, speed);
        }
    }
    /* Then track 0. */
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = step_motion_track(o, 0, speed);
    }
    /* A player: note the mark frame and held buttons. */
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (o->motionMark != 0) {
            o->motionPassed = (o->motionTracks[0].frame >= (f32)(u32)o->motionMark) ? 0x80 : 0;
            if (o->kind == gGame.playerNo) {
                o->motionPassed |= (u8)((o->ctrl.cur & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->motionPassed = 0;
        }
    }
    return r;
}

/* Takes how far the root bone (the body's centre bone) moved since last frame into the character's movement for the
   frame (the first three numbers of its movement store, R(o)), keeps the new total, and clears the bone's count.
   GAME.BIN has the same code as consume_model_root_translation_delta. It runs every frame a track 0 motion plays, and
   when one starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_TakeRootDelta(DrawObjFull *o, ModelMotion *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

#pragma push
#pragma optimization_level 4
/* Keeps a copy of the bones that a motion track (one motion playing on the character) moves: the pose
   blend_motion_track mixes from. GAME.BIN has the same code as Char_CopyMotionTrackBones. start_track_motion calls it
   just before a blended motion starts. In: o, the character; layer, the track (only its bones are copied).
   Name: worked out from what it does.
   match: built with the compiler's level 4 of tidying (optimization_level 4), as the original was.
   Games: File 2 only.
   Versions: Japanese. */
void save_track_pose_for_blend(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->blocks;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}
#pragma pop

extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */
typedef struct {
    s16 a, b, c, d;
} ObjmotAngles4;

f32 D_005687A0[5][5] = {
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, -50.0f, 0.0f, -50.0f, 0.0f },
};
f32 D_00568810[8][3] = {
    { 1.04999995f, 1.04999995f, 1.04999995f },
    { 1.10000002f, 1.10000002f, 1.10000002f },
    { 1.00999999f, 1.00999999f, 1.00999999f },
    { 1.01999998f, 1.01999998f, 1.01999998f },
    { 1.05999994f, 1.05999994f, 1.05999994f },
    { 1.01999998f, 1.01999998f, 1.01999998f },
    { 0.949999988f, 0.949999988f, 0.949999988f },
    { 1.00999999f, 1.00999999f, 1.00999999f },
};
void flSetSkinTransMatrixList(s32 h, u32 a);
s32 disabled_feature_query_zero(s32 flag);
void start_track_motions(DrawObjFull *o, s32 motion, f32 start, f32 blend);
s8 step_motion_tracks(DrawObjFull *o, f32 speed);
s32 get_viewer_skin_work_area(u8 n);
void update_viewer_character(DrawObjFull *o);
void step_viewer_character(DrawObjFull *o);
void draw_viewer_model_parts(DrawObjFull *o, u8 *shown, s32 a, s32 b, s32 color);
void update_viewer_matrix(DrawObjFull *o);
void aim_viewer_camera(void);
void scale_viewer_first_block(DrawObjFull *o);

char D_0056BC90[] = "data/edit/test/mp%03d_tbl.bin";       /* the model files' path formats */
char D_0056BCB0[] = "data/rom/motion/player/pl%02d_pc_%03d.bin";
char D_0056BCE0[] = "data/rom/motion/player/pc_%03d.bin";
char D_0056BD10[] = "data/edit/test/pl%02d_pc_%03d.bin";
char D_0056BD40[] = "data/rom/motion/player/sm_%03d.bin";
char D_0056BD70[] = "data/rom/motion/player/pl%02d_sm_%03d.bin";
char D_0056BDA0[] = "data/rom/motion/npc/rn%02d_tbl.bin";
char D_0056BDD0[] = "data/edit/test/e%02d/mp%03d_tbl.bin";
char D_0056BE00[] = "data/rom/motion/enemy/e%02d_%03d.bin";
void release_char_motion_record(void *p);
void decode_motion_groups_20(void *file, void *out, void *data, s32 size, s32 base);
void decode_motion_file_8_groups(void *file, void *out, s32 size, s32 per, s32 base);
void place_viewer_characters(s32 all);
void format_motion_file_name(s32 k);
void pick_motion_file_kind(void);
s32 load_motion_file(void);

/* Starts the COLLECTION's 3D viewer, the part of the COLLECTION (File 2's gallery of unlocked extras) that shows a
   character or other model turning on screen. Runs with all 0 when the COLLECTION opens and when a movie played from
   it ends; with all 1 when the player opens an entry's 3D preview. With all 1 it only resets the drawing, camera,
   lights and the characters' turn. With 0 it also clears the viewer's choices, gives it the model slots (the
   characters' model memory) and the eight character records (the memory the in-game players' records use), and loads
   the first motion file.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_Start(s32 all) {
    s32 i;
    DrawObjFull *o;

    if (gCollectionWork != NULL) {
        /* Reset: clear the drawing state, camera and lights, face every character forward, place them. */
        if (all == 1) {
            reset_packet_groups_in_use();
            reset_memory_handles_in_use();
            NodeBlocks_Reset();
            Materials_Clear();
            Camera_SetDefaults();
            Viewer_SetUpLights();
            for (o = gCollectionWork->objs, i = 0; i < 8; i++, o++) {
                o->rot[1] = 0;
            }
            place_viewer_characters(all);
        } else {
            /* Open: clear the choices. The NPC motion table number (unkE2), unkDA and the sub-motion file number
               (unkE4) start at 1; format_motion_file_name puts these numbers in file names. */
            gCollectionWork->unkCC = 0;
            gCollectionWork->unkCD = 0;
            gCollectionWork->unkCE = 0;
            gCollectionWork->unkCF = 0;
            gCollectionWork->unkD0 = 0;
            gCollectionWork->unkD3 = 0;
            gCollectionWork->unkDE = 0;
            gCollectionWork->unkD1 = 0;
            gCollectionWork->unkD2 = 0;
            gCollectionWork->unkD4 = 0;
            gCollectionWork->unkD5 = 0;
            gCollectionWork->unkD6 = 0;
            gCollectionWork->unkD7 = 0;
            gCollectionWork->unkD8 = 0;
            gCollectionWork->unkD9 = 0;
            gCollectionWork->unkE2 = 1;
            gCollectionWork->unkDA = 1;
            gCollectionWork->unkE4 = 1;
            Collection_ResetView();
            /* Clear the model slots and characters, then place them and load the motions. */
            gCollectionWork->slots = (ModelSlot *)gCharacterModelSlots;
            memset(gCollectionWork->slots, 0, 0xA340);          /* 41,792 bytes */
            zero_motion_stores_reset_id_map();
            reset_packet_groups_in_use();
            reset_memory_handles_in_use();
            NodeBlocks_Reset();
            Materials_Clear();
            Camera_SetDefaults();
            Viewer_SetUpLights();
            gCollectionWork->objs = (DrawObjFull *)gPlayers;
            memset(gCollectionWork->objs, 0, 0x8800);           /* 34,816 bytes: eight records */
            place_viewer_characters(all);
            load_motion_file();
        }
    }
}

/* Sets up the 3D viewer's lights: three lights with their colours and places, black fog from 100 to 4300 game units
   from the eye, and the ambient light (the dim light that reaches every side), then light mode 2. Viewer_Start calls
   it each time the viewer opens or is reset.
   Steps: light 0 is a soft white (0.5 of full) shining down (direction -1 on z), with a faint 0.1 glow; lights 1 and 2
   are placed at 425, 560, 250 and -575, -340, -250 (game units), half and 0.3 bright, fading over distance (0.001 a
   game unit). The rest are zeros and the fog and ambient settings.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_SetUpLights(void) {
    gSceneLights.b[0].w[7] = 0;
    gSceneLights.b[0].w[6] = 0;
    gSceneLights.b[0].w[3] = 0.5f;
    gSceneLights.b[0].w[2] = 0.5f;
    gSceneLights.b[0].w[1] = 0.5f;
    gSceneLights.b[0].w[5] = 0;
    gSceneLights.b[0].w[13] = 0;
    gSceneLights.b[0].w[14] = 0;
    gSceneLights.b[0].w[15] = -1.0f;
    gSceneLights.b[0].w[0] = 0;
    gSceneLights.b[1].w[16] = 425;
    gSceneLights.b[1].w[17] = 560.0f;
    gSceneLights.b[1].w[18] = 250.0f;
    gSceneLights.b[2].w[16] = -575;
    gSceneLights.b[2].w[17] = -340.0f;
    gSceneLights.b[2].w[18] = -250.0f;
    gSceneLights.enable[3] = 1;
    gSceneLights.b[1].w[11] = 0;
    gSceneLights.b[1].w[10] = 0;
    gSceneLights.b[1].w[9] = 0;
    gSceneLights.b[1].w[3] = 0.5f;
    gSceneLights.b[1].w[2] = 0.5f;
    gSceneLights.b[1].w[1] = 0.5f;
    gSceneLights.b[1].w[7] = 0;
    gSceneLights.b[1].w[6] = 0;
    gSceneLights.b[1].w[5] = 0;
    gSceneLights.b[1].w[13] = 0;
    gSceneLights.b[1].w[14] = 0;
    gSceneLights.b[1].w[15] = -1.0f;
    gSceneLights.b[2].w[15] = -1.0f;
    gSceneLights.b[1].w[0] = 0;
    gSceneLights.a[1].w[19] = 0;
    gSceneLights.a[1].w[21] = 0;
    gSceneLights.b[2].w[11] = 0;
    gSceneLights.b[2].w[10] = 0;
    gSceneLights.b[2].w[9] = 0;
    gSceneLights.b[2].w[7] = 0;
    gSceneLights.b[2].w[6] = 0;
    gSceneLights.b[2].w[5] = 0;
    gSceneLights.b[2].w[13] = 0;
    gSceneLights.b[2].w[14] = 0;
    gSceneLights.b[2].w[0] = 0;
    gSceneLights.b[2].w[19] = 0;
    gSceneLights.b[2].w[21] = 0;
    gSceneLights.enable[5] = 2;
    gSceneLights.enable[4] = 2;
    gSceneLights.b[0].w[11] = 0.1f;
    gSceneLights.b[0].w[10] = 0.1f;
    gSceneLights.b[0].w[9] = 0.1f;
    gSceneLights.b[1].w[20] = 0.001f;
    gSceneLights.b[2].w[20] = 0.001f;
    gSceneLights.b[2].w[3] = 0.3f;
    gSceneLights.b[2].w[2] = 0.3f;
    gSceneLights.b[2].w[1] = 0.3f;
    flSetRenderState(RS_COLOR, 0xFF808080);
    gSceneLights.fogColor[0] = 0;
    gSceneLights.unk31D = -1;
    gSceneLights.fogNear = 100.0f;
    gSceneLights.fogFar = 4300;
    gSceneLights.fogColor[1] = 0;
    gSceneLights.fogColor[2] = 0;
    gSceneLights.ambient[0] = 7;
    gSceneLights.ambient[1] = 0xA;
    gSceneLights.ambient[2] = 0x14;
    gSceneLights.ambient[3] = 0x80;
    gSceneLights.color1[0] = 0xFF;
    gSceneLights.color1[1] = 0xFF;
    gSceneLights.color1[2] = 0xFF;
    gSceneLights.color1[3] = 0xFF;
    gSceneLights.color2[3] = 0xFF;
    gSceneLights.color2[0] = 0x80;
    gSceneLights.color2[1] = 0x80;
    gSceneLights.color2[2] = 0x80;
    memset(&gSceneLights.offset1, 0, sizeof(gSceneLights.offset1));
    memset(&gSceneLights.offset2, 0, sizeof(gSceneLights.offset2));
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    memset(&gSceneLights.offset0, 0, sizeof(gSceneLights.offset0));
    gSceneLights.unk328 = 0;
    gSceneLights.unk31E = -1;
    gSceneLights.mode = 2;
    gSceneLights.unk32C = 1;
    gSceneLights.unk324 = 0;
    gSceneLights.unk320 = 0;
    gSceneLights.flags = 0;
}

/* Puts the viewer's characters at their places, as the viewer starts. In: all, 0 for five places with only the first
   shown; else every model of the entry (gCollectionWork->unk3E of them) is shown. The places come from one row of
   two tables: D_00568730 (left-right) and D_005687A0 (front-back), row "count - 1"; a count over 6 uses row 4. From
   the sixth character on, each stands at the first place. Every character stands at full size with no height offset
   (gravity 0). Characters past the count are hidden.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void place_viewer_characters(s32 all) {
    DrawObjFull *o = gCollectionWork->objs;
    s32 n = gCollectionWork->unk3E;
    f32 *x;
    f32 *z;
    s32 k;
    s32 i;
    s32 j;

    k = n - 1;
    if (k > 5) {
        k = 4;
    }
    if (k < 0) {
        k = 0;
    }
    x = D_00568730[k];
    z = D_005687A0[k];
    if (all == 0) {
        n = 5;
    }
    for (i = 0; i < n; i++, o++) {
        j = i;
        if (i >= 5) {
            j = 0;
        }
        o->active = 1;
        if (all == 0 && i != 0) {
            o->active = 0;
        }
        o->kind = i;
        o->model = (ObjModel *)gCharacterModelSlots[i];
        o->motions[0] = gCollectionWork->motionMem;
        o->pos[0] = x[j];
        o->pos[1] = 0.0f;
        o->pos[2] = z[j];
        o->moveScale = 1.0f;
        o->scale[0] = 1.0f;
        o->scale[1] = 1.0f;
        o->scale[2] = 1.0f;
        o->gravity = 0.0f;
    }
    for (; i < 8; i++, o++) {
        o->active = 0;
    }
}

/* Writes the motion file's name for file kind k into the viewer's name, as the viewer picks a file to load. The
   numbers in the names come from the viewer's choices:
     0, 1   data/edit/test/mpNNN_tbl.bin           a model test table
     2      data/rom/motion/player/plNN_pc_NNN.bin  one character's own motions
     3, 4   data/rom/motion/player/pc_NNN.bin       motions every character shares
     5      data/edit/test/plNN_pc_NNN.bin          a test copy of kind 2
     6, 7   data/rom/motion/player/sm_NNN.bin       sub motions (a second set)
     8      data/rom/motion/player/plNN_sm_NNN.bin  one character's sub motions
     10     data/rom/motion/npc/rnNN_tbl.bin        a non-player character's table
     11     data/edit/test/eNN/mpNNN_tbl.bin        an enemy's test table
     12     data/rom/motion/enemy/eNN_NNN.bin       an enemy's motions
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void format_motion_file_name(s32 k) {
    char *name = gCollectionWork->name;

    switch (k) {
    case 0:
    case 1:
        sprintf(name, D_0056BC90, gCollectionWork->unkDC);
        break;
    case 2:
        {
            s32 other = gCollectionWork->unkD2 == 1 || gCollectionWork->unkD2 == 4;

            sprintf(name, D_0056BCB0, other ? (s32)gCollectionWork->unkD0 : (s32)gCollectionWork->unkCF,
                    gCollectionWork->unkDE);
        }
        break;
    case 3:
    case 4:
        sprintf(name, D_0056BCE0, gCollectionWork->unkDE);
        break;
    case 5:
        sprintf(name, D_0056BD10, gCollectionWork->unkCF, gCollectionWork->unkDE);
        break;
    case 6:
    case 7:
        sprintf(name, D_0056BD40, gCollectionWork->unkE4);
        break;
    case 8:
        sprintf(name, D_0056BD70, gCollectionWork->unkCF, gCollectionWork->unkE4);
        break;
    case 10:
        sprintf(name, D_0056BDA0, gCollectionWork->unkE2);
        break;
    case 11:
        sprintf(name, D_0056BDD0, gCollectionWork->unkCF, gCollectionWork->unkDC);
        break;
    case 12:
        sprintf(name, D_0056BE00, gCollectionWork->unkCF, gCollectionWork->unkDE);
        break;
    }
}

/* Picks which kind of motion file to load (modelFile, the kinds format_motion_file_name lists) from two of the
   viewer's choices, then writes the file's name. The first choice (gCollectionWork->unkD2, 0 to 4) is a group; the
   second (unkD3) the file kind within it. Second choices 0 to 5 give kinds 0 to 5. In groups 1 and 4, second choice 6
   gives the NPC table (10); in groups 0 and 3 it leaves the earlier pick. Groups other than 0, 1, 3 and 4 load
   nothing (no name is written). load_motion_file calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void pick_motion_file_kind(void) {
    CollectionWork *w;

    gCollectionWork->name[0] = 0;
    w = gCollectionWork;
    switch (w->unkD2) {
    case 0:
    case 3:
        switch (w->unkD3) {
        case 0:
            w->modelFile = 0;
            break;
        case 1:
            w->modelFile = 1;
            break;
        case 2:
            w->modelFile = 2;
            break;
        case 3:
            w->modelFile = 3;
            break;
        case 4:
            w->modelFile = 4;
            break;
        case 5:
            w->modelFile = 5;
            break;
        }
        break;
    case 1:
    case 4:
        switch (w->unkD3) {
        case 0:
            w->modelFile = 0;
            break;
        case 1:
            w->modelFile = 1;
            break;
        case 2:
            w->modelFile = 2;
            break;
        case 3:
            w->modelFile = 3;
            break;
        case 4:
            w->modelFile = 4;
            break;
        case 5:
            w->modelFile = 5;
            break;
        case 6:
            w->modelFile = 10;
            break;
        }
        break;
    default:
        return;
    }
    format_motion_file_name(gCollectionWork->modelFile);
}

/* Loads the picked motion file and gives the first five characters its motions (the viewer has five places).
   Viewer_Start calls it when the viewer opens. Out: 1 when it is already in, else the file's size in bytes (0 when
   nothing loaded).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 load_motion_file(void) {
    DrawObjFull *o;
    s32 size;
    s32 i;
    s32 *head;
#ifdef VERSION_F2_PAL
    s32 *data;
#endif

    if (gCollectionWork->motionLoaded != 0) {
        return 1;
    }
    size = 0;
    /* Pick the file and load it into the load buffer. */
    pick_motion_file_kind();
    if (gCollectionWork->name[0] != 0) {
        /* 0x10001: the loader's settings for this file (the same as other motion loads use). */
        size = gfx_decode_image_dispatch(gCollectionWork->name, gCollectionWork->loadBuffer, 0x10001, 0);
        if (size > 0) {
            /* Free the old motions and tidy the memory. */
            release_char_motion_record(gCollectionWork->motionMem);
            flCompact();
            /* For each of the five characters: the motion set's first layer and layer count (a layer is one motion
               track: one body part's motion that plays alongside the others), then its motions, read in the file
               kind's layout. Kinds 1, 4 and 7 have 0x2A words (168 bytes) of header before the motions; kinds 11 and
               12 hold 0xC8 (200) motions in eight groups. */
            for (i = 0, o = gCollectionWork->objs; i < 5; i++, o++) {
                head = (s32 *)gCollectionWork->loadBuffer;
#ifdef VERSION_F2_PAL
                data = head;
                ((u8 *)o->motions[0])[0] = *data++;
                ((u8 *)o->motions[0])[1] = *data++;
#else
                ((u8 *)o->motions[0])[0] = head[0];
                ((u8 *)o->motions[0])[1] = head[1];
#endif
                o->layerCount = ((u8 *)o->motions[0])[1];
                switch (gCollectionWork->modelFile) {
                case 0:
                case 2:
                case 3:
                case 5:
                case 6:
                case 8:
                case 10:
#ifdef VERSION_F2_PAL
                    decode_motion_groups_20(head, o->motions[0], data, size, 0);
#else
                    decode_motion_groups_20(head, o->motions[0], head + 2, size, 0);
#endif
                    break;
                case 1:
                case 4:
                case 7:
#ifdef VERSION_F2_PAL
                    data += 0x28;
                    decode_motion_groups_20(head, o->motions[0], data, size, 0);
#else
                    decode_motion_groups_20(head, o->motions[0], head + 0x2A, size, 0);
#endif
                    break;
                case 11:
                case 12:
                    decode_motion_file_8_groups(head, o->motions[0], size, 0xC8, 0);
                    break;
                }
            }
            gCollectionWork->motionLoaded = 1;
        }
    }
    return size;
}

/* A viewer character's size (D_00567EA0 by kind, D_005674C0 by file until -1). */
typedef struct {
    s32 id;
    f32 scale;
    f32 unk8;
} ViewSize;

ViewSize D_00567EA0[8] = {
    { 0, 1.04999995f, 0.0f },
    { 1, 1.10000002f, -5.0f },
    { 2, 1.00999999f, 0.0f },
    { 3, 1.01999998f, 0.0f },
    { 4, 1.05999994f, 0.0f },
    { 5, 1.01999998f, 0.0f },
    { 6, 0.949999988f, 0.0f },
    { 7, 1.00999999f, 0.0f },
};
ViewSize D_005674C0[210] = {
    { 0, 1.03999996f, 0.0f },
    { 1, 1.0f, 0.0f },
    { 2, 1.02999997f, 0.0f },
    { 3, 1.03999996f, 0.0f },
    { 4, 1.03999996f, 0.0f },
    { 5, 1.03999996f, 0.0f },
    { 6, 1.0f, 0.0f },
    { 7, 1.0f, 0.0f },
    { 8, 1.0f, 0.0f },
    { 9, 1.05999994f, 0.0f },
    { 10, 1.01999998f, 0.0f },
    { 11, 1.04999995f, 0.0f },
    { 12, 1.05999994f, -2.20000005f },
    { 13, 1.05999994f, -2.20000005f },
    { 14, 1.05999994f, -2.79999995f },
    { 15, 1.0f, 0.0f },
    { 16, 1.04999995f, -7.5f },
    { 17, 1.05999994f, 0.0f },
    { 18, 1.04999995f, 0.0f },
    { 19, 1.03999996f, 0.0f },
    { 20, 1.05999994f, 0.0f },
    { 21, 1.03999996f, 0.0f },
    { 22, 1.03999996f, -6.4000001f },
    { 23, 1.03999996f, -6.4000001f },
    { 24, 1.04999995f, 0.0f },
    { 25, 1.04999995f, 0.0f },
    { 26, 1.02999997f, 0.0f },
    { 27, 1.03999996f, -2.79999995f },
    { 28, 1.03999996f, 0.0f },
    { 29, 1.0f, -9.80000019f },
    { 30, 1.0f, 0.0f },
    { 31, 1.04999995f, 0.0f },
    { 32, 1.02999997f, 0.0f },
    { 33, 1.0f, 0.0f },
    { 34, 1.02999997f, -2.25f },
    { 35, 1.02999997f, -2.25f },
    { 36, 1.04999995f, 0.0f },
    { 37, 1.0f, 0.0f },
    { 38, 1.07000005f, 0.0f },
    { 39, 1.04999995f, 0.0f },
    { 40, 1.0f, 0.0f },
    { 41, 1.0f, 0.0f },
    { 42, 1.04999995f, -2.0999999f },
    { 43, 1.02999997f, 0.0f },
    { 44, 1.03999996f, -4.30000019f },
    { 45, 0.949999988f, -2.5f },
    { 46, 0.949999988f, -2.5f },
    { 47, 1.02999997f, -2.75f },
    { 48, 1.02999997f, -2.75f },
    { 49, 1.02999997f, -2.75f },
    { 50, 1.03999996f, 0.0f },
    { 51, 0.600000024f, -2.79999995f },
    { 52, 1.0f, -2.5f },
    { 53, 1.0f, -2.5f },
    { 54, 1.0f, 0.0f },
    { 55, 1.01999998f, 0.0f },
    { 56, 1.00999999f, -2.5f },
    { 57, 1.0f, 0.0f },
    { 58, 1.00999999f, -4.5f },
    { 59, 1.01999998f, 0.0f },
    { 60, 1.0f, 0.0f },
    { 61, 1.0f, 0.0f },
    { 62, 1.03999996f, -3.0f },
    { 63, 1.03999996f, -3.0f },
    { 64, 1.05999994f, -5.9000001f },
    { 65, 1.05999994f, -5.9000001f },
    { 66, 1.0f, 0.0f },
    { 67, 1.0f, 0.0f },
    { 68, 1.0f, 0.0f },
    { 69, 1.0f, 0.0f },
    { 70, 1.0f, 0.0f },
    { 71, 1.0f, 0.0f },
    { 72, 1.0f, 0.0f },
    { 73, 1.05999994f, -2.29999995f },
    { 74, 1.0f, 0.0f },
    { 75, 1.00999999f, -7.0f },
    { 76, 1.00999999f, -7.0f },
    { 77, 1.0f, 0.0f },
    { 78, 1.03999996f, 0.0f },
    { 79, 1.07000005f, 0.0f },
    { 80, 1.02999997f, 0.0f },
    { 81, 1.02999997f, 0.0f },
    { 82, 1.02999997f, 0.0f },
    { 83, 1.02999997f, -2.75f },
    { 84, 1.0f, 0.0f },
    { 85, 1.01999998f, 0.0f },
    { 86, 1.0f, -3.0f },
    { 87, 1.0f, 0.0f },
    { 88, 1.0f, 0.0f },
    { 89, 1.0f, 0.0f },
    { 90, 0.949999988f, 0.0f },
    { 91, 1.0f, 0.0f },
    { 92, 1.0f, 0.0f },
    { 93, 1.0f, 0.0f },
    { 94, 1.0f, 0.0f },
    { 95, 1.0f, 0.0f },
    { 96, 1.00999999f, 0.0f },
    { 97, 1.00999999f, -3.0f },
    { 98, 1.0f, 0.0f },
    { 99, 1.0f, -11.1999998f },
    { 100, 1.02999997f, 0.0f },
    { 101, 1.03999996f, 0.0f },
    { 102, 1.09000003f, -2.79999995f },
    { 103, 1.04999995f, -1.79999995f },
    { 104, 1.05999994f, -2.70000005f },
    { 105, 1.03999996f, -1.79999995f },
    { 106, 1.02999997f, -2.5999999f },
    { 107, 1.0f, -11.1999998f },
    { 108, 1.0f, -11.1999998f },
    { 109, 1.0f, -11.1999998f },
    { 110, 1.0f, -11.1999998f },
    { 111, 1.0f, -11.1999998f },
    { 112, 1.03999996f, 0.0f },
    { 113, 1.03999996f, 0.0f },
    { 114, 1.03999996f, 0.0f },
    { 115, 1.0f, 0.0f },
    { 116, 1.0f, -10.5f },
    { 117, 1.0f, -10.5f },
    { 118, 1.0f, -10.5f },
    { 119, 1.03999996f, -3.0f },
    { 120, 1.02999997f, 0.0f },
    { 121, 1.02999997f, 0.0f },
    { 122, 1.0f, 0.0f },
    { 123, 1.0f, 0.0f },
    { 124, 1.02999997f, 0.0f },
    { 125, 1.02999997f, 0.0f },
    { 126, 1.0f, 0.0f },
    { 127, 1.02999997f, 0.0f },
    { 128, 1.0f, 0.0f },
    { 129, 1.0f, 0.0f },
    { 130, 1.04999995f, -2.29999995f },
    { 131, 1.04999995f, -2.29999995f },
    { 132, 1.03999996f, -2.29999995f },
    { 133, 1.03999996f, -2.29999995f },
    { 134, 1.05999994f, -2.29999995f },
    { 135, 1.05999994f, -2.29999995f },
    { 136, 1.0f, 0.0f },
    { 137, 1.0f, 0.0f },
    { 138, 1.00999999f, 0.0f },
    { 139, 1.00999999f, 0.0f },
    { 140, 1.02999997f, 0.0f },
    { 141, 1.0f, 0.0f },
    { 142, 1.0f, 0.0f },
    { 143, 1.0f, 0.0f },
    { 144, 1.0f, 0.0f },
    { 145, 0.949999988f, -2.5f },
    { 146, 0.949999988f, -2.5f },
    { 147, 1.02999997f, -2.75f },
    { 148, 1.10000002f, -3.0f },
    { 149, 1.0f, 0.0f },
    { 150, 1.03999996f, 0.0f },
    { 151, 0.699999988f, 0.0f },
    { 152, 1.0f, -2.53999996f },
    { 153, 1.0f, 0.0f },
    { 154, 1.0f, 0.0f },
    { 155, 1.0f, 0.0f },
    { 156, 1.0f, 0.0f },
    { 157, 1.0f, 0.0f },
    { 158, 1.00999999f, 0.0f },
    { 159, 1.0f, 0.0f },
    { 160, 1.0f, 0.0f },
    { 161, 1.0f, 0.0f },
    { 162, 1.03999996f, -3.0f },
    { 163, 1.03999996f, -3.0f },
    { 164, 1.15999997f, 6.5f },
    { 165, 1.15999997f, 6.5f },
    { 166, 1.0f, 0.0f },
    { 167, 1.0f, 0.0f },
    { 168, 1.0f, 0.0f },
    { 169, 1.0f, 0.0f },
    { 170, 1.0f, 0.0f },
    { 171, 1.0f, 0.0f },
    { 172, 1.0f, 0.0f },
    { 173, 1.0f, 0.0f },
    { 174, 1.0f, 0.0f },
    { 175, 1.00999999f, -7.0f },
    { 176, 1.00999999f, -7.0f },
    { 177, 1.0f, 0.0f },
    { 178, 1.03999996f, 0.0f },
    { 179, 1.0f, 0.0f },
    { 180, 1.0f, 0.0f },
    { 181, 1.0f, 0.0f },
    { 182, 1.0f, 0.0f },
    { 183, 1.0f, 0.0f },
    { 184, 1.0f, 0.0f },
    { 185, 1.0f, 0.0f },
    { 186, 1.00999999f, -3.0f },
    { 187, 1.0f, 0.0f },
    { 188, 1.0f, 0.0f },
    { 189, 1.0f, 0.0f },
    { 190, 1.0f, 0.0f },
    { 191, 1.0f, 0.0f },
    { 192, 1.0f, 0.0f },
    { 193, 1.0f, 0.0f },
    { 194, 1.0f, 0.0f },
    { 195, 1.0f, 0.0f },
    { 196, 1.00999999f, 0.0f },
    { 197, 1.0f, 0.0f },
    { 198, 1.0f, 0.0f },
    { 199, 1.0f, 0.0f },
    { 200, 1.04999995f, 0.0f },
    { 201, 1.10000002f, -5.0f },
    { 202, 1.00999999f, 0.0f },
    { 203, 1.01999998f, 0.0f },
    { 204, 1.05999994f, 0.0f },
    { 205, 1.01999998f, 0.0f },
    { 206, 0.930000007f, 0.0f },
    { 207, 1.00999999f, 0.0f },
    { 208, 0.930000007f, 0.0f },
    { -1, 0.0f, 0.0f },
};
void Viewer_StepMotion(s32 d, DrawObjFull *o);

/* Gives a viewer character the picked model and size, then its first motion. CollectionPreview_Run calls it once for
   each model of the entry, a model a frame, as a 3D preview opens. The pick is the character (gCollectionWork->unkA8),
   a costume (unkA9[0]) and a model file (unkA9[1], 0xFF for the character's own). Sizes come from two tables:
   D_00567EA0 for each character's own model, D_005674C0 for other model files, found by number (the list ends with
   -1). Out: always 0. The code tests unkD2 (the viewer's motion group) for -1 and a "motion 1 for group 6" start, but
   both branches above set unkD2 to 0 first, so it never gives -1 and always starts from motion 101.
   @bug: when a model file is not in D_005674C0, e is set to nothing (NULL) inside the search and the next test reads
   memory at address 0; every model the COLLECTION offers is in the list, so it does not happen in play.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Viewer_SetUpCharacter(DrawObjFull *o) {
    ViewSize *e;
    Slot1468 *m;
    s32 file;
    s32 id;
    u8 *shown;
    s32 i;

    /* Each character's models are kept under their own key. */
    id = (o->kind << 3) + 0x1000;
    o->costume = gCollectionWork->unkA9[0];
    /* The character's own model: its size from D_00567EA0. */
    if (gCollectionWork->unkA9[1] == 0xFF) {
        o->npcModel = 0;
        o->unk30 = gCollectionWork->unkA8;
        file = o->unk30;
        gCollectionWork->unkD2 = 0;
        e = &D_00567EA0[gCollectionWork->unkA8];
    } else {
        /* Another model file: its size from D_005674C0, found by id (the list ends with -1). */
        file = gCollectionWork->unkA9[1] | 0x8000;
        o->unk30 = gCollectionWork->unkA8;
        o->npcModel = gCollectionWork->unkA9[1] + 1;
        gCollectionWork->unkD2 = 0;
        for (e = D_005674C0; e->id != gCollectionWork->unkA9[1];) {
            e++;
            if (e->id == -1) {
                e = NULL;
            }
        }
    }
    /* Size and height offset. */
    if (e != NULL) {
        o->scale[0] = e->scale;
        o->scale[1] = e->scale;
        o->scale[2] = e->scale;
        o->gravity = e->unk8;
    }
    /* The model slot's tables, and the drawing settings. */
    m = (Slot1468 *)&gCollectionWork->slots[o->kind];
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)((Slot1468 *)&gCollectionWork->slots[o->kind])->unkA20;
    m->unk818 = ((Slot1468 *)&gCollectionWork->slots[o->kind])->unkC20;
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_CULL, 0);
    flSetRenderState(RS_SPECULAR, 0);
#ifdef VERSION_F2_PAL
    switch (gCollectionWork->unkD2) {
    case 0:
        break;
    default:
#else
    if (gCollectionWork->unkD2 != 0) {
#endif
#ifdef VERSION_F2_PAL
        goto failed;
#else
        return -1;
#endif
    }
    /* Load the model, clear the motion tracks (0x180 bytes, 384, from byte 0x1E4: twelve tracks of 32 bytes) and show
       every part but part 1. */
    o->form = 0;
    set_current_asset_registry_key(id);
    Viewer_LoadCharacterNbd(file, o);
    gCollectionWork->unkCC = 0;
    gCollectionWork->unkCC = 0;
    memset((u8 *)o + 0x1E4, 0, 0x180);
    for (shown = o->unkF4, i = 0; i < ((Slot1468 *)o->model)->nparts; i++) {
        *shown++ = 1;
    }
    o->partShown[1] = 0;
    /* Start at motion 101 (the test for group 6 never passes: unkD2 is 0 here); Viewer_StepMotion then steps down to
       the first motion the model has. */
    gCollectionWork->motion = gCollectionWork->unkD2 == 6 ? 1 : 0x65;
    Viewer_StepMotion(-1, o);
#ifdef VERSION_F2_PAL
    flCompact();
    return 0;
failed:
    flCompact();
    return -1;
#else
    return 0;
#endif
}

/* Raises a value to low when it is below it. Viewer_UpdateCamera uses it to stop the camera at its limits.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void ClampLow(f32 *v, f32 low) {
    if (*v < low) {
        *v = low;
    }
}

/* Lowers a value to high when it is above it. Viewer_UpdateCamera uses it to stop the camera at its limits.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void ClampHigh(f32 *v, f32 high) {
    if (!(*v <= high)) {
        *v = high;
    }
}

/* Moves the 3D viewer's camera as the player holds the stick or the direction buttons. CollectionPreview_Run calls it
   every frame while a 3D preview is open (the COLLECTION runs at 60 frames a second). The stick's up and down move it
   in and out by 2 game units a frame, from 200 to 900 game units away. The held direction buttons (up 1, down 2, right
   8, left 4, as include/ctrl_bits.h numbers them) shift it by 1 game unit a frame: up to 65, down to -75, right and
   left to 50.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_UpdateCamera(void) {
    if (gCollectionWork->stick & 1) {
        gCollectionWork->dist -= 2.0f;
        ClampLow(&gCollectionWork->dist, 200.0f);
    }
    if (gCollectionWork->stick & 2) {
        gCollectionWork->dist += 2.0f;
        ClampHigh(&gCollectionWork->dist, 900.0f);
    }
    if (gCollectionWork->held & 1) {
        gCollectionWork->cameraOffset[1] += 1.0f;
        ClampHigh(&gCollectionWork->cameraOffset[1], 65.0f);
    }
    if (gCollectionWork->held & 2) {
        gCollectionWork->cameraOffset[1] -= 1.0f;
        ClampLow(&gCollectionWork->cameraOffset[1], -75.0f);
    }
    if (gCollectionWork->held & 8) {
        gCollectionWork->cameraOffset[0] += 1.0f;
        ClampHigh(&gCollectionWork->cameraOffset[0], 50.0f);
    }
    if (gCollectionWork->held & 4) {
        gCollectionWork->cameraOffset[0] -= 1.0f;
        ClampLow(&gCollectionWork->cameraOffset[0], -50.0f);
    }
}

/* Puts a viewer character back to a plain state, runs its frame and aims the camera. CollectionPreview_Run calls it
   every frame for each model shown, and once as each model is set up. It clears the in-game marks a character can
   carry (what it can bump into, the item it holds, its timers and status marks; the masks 0xFBFF77FF and 0xFA9DFFFF
   clear a few status and flag bits), runs its frame, sizes its skeleton, takes
   the root bone's place and aims the camera. D_00491359 is cleared; its use is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_ResetCharacter(DrawObjFull *o) {
    o->collMask = 0x1FFFF;
    *(s32 *)o->unk194 = 0;
    o->usedSlot = 0;
    o->itemEvents = 0;
    o->unkBB5[1] = 0;
    o->moveFlags = 0;
    o->headAngleSet[0] = 0;
    o->headAngleSet[1] = 0;
    o->status &= 0xFBFF77FF;
    o->flags &= ~0x40;
    o->castsShadow = 0;
    o->noHitTimer = 0;
    gGamePlayerNo[0] = 0;
    o->flags &= 0xFA9DFFFF;
    update_viewer_character(o);
    o->hasTarget = 0;
    o->pushedBack = 0;
    o->status |= 0x10000000;
    D_00491359[0] = 0;
    scale_viewer_first_block(o);
    flCalcTransSI(((ModelMotion *)((u8 *)o->model + 0x820))->anim, (f32 *)o->unk50);
    aim_viewer_camera();
}

/* A viewer character's frame: keeps where it was and how it was turned, clears two status marks of the last frame
   (0x2000, and 0x10100 in its flags), runs its motion step, then works out where it stands and faces
   (update_viewer_matrix). Viewer_ResetCharacter calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_viewer_character(DrawObjFull *o) {
    *(Vec3f *)o->prevPos = *(Vec3f *)o->pos;
    *(ObjmotAngles4 *)o->prevRot = *(ObjmotAngles4 *)&o->rot[0];
    o->status &= ~0x2000;
    o->flags &= ~0x10100;
    step_viewer_character(o);
    update_viewer_matrix(o);
}

/* The viewer character's motion step, every frame (update_viewer_character calls it). Its step number is act[2]:
   step 0 starts motion 100 (0x64) looping and goes to step 99 (0x63); step 99 plays it on one frame each time, unless
   the viewer's pause switch (gCollectionWork->unkCC) is on or the game's debug switch 0x37 is on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void step_viewer_character(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0;
        o->startingMotion = 0;
        o->vel[0] = 0.0f;
        o->vel[1] = 0.0f;
        o->vel[2] = 0.0f;
        o->motionSpeed = 1.0f;
        o->act[2] = 0x63;
        start_track_motions(o, 0x64, 0.0f, 0.0f);
        set_motion_tracks_to_loop(o);
        break;
    case 0x63:
        if (disabled_feature_query_zero(0x37) == 0 && gCollectionWork->unkCC == 0) {
            step_motion_tracks(o, 1.0f);
        }
        break;
    }
}

/* The draw buffers: eight passes of 0x2000 bytes a block. */
typedef u8 PassBlock[8][0x2000];

/* Draws the 3D viewer's characters, every frame a preview is open (CollectionPreview_Draw calls it, and it is taken
   off the drawing list when the preview closes). It starts a drawing pass (one round of drawing into memory), sends
   the camera (35 degrees of view), sets the drawing settings and draws every model of the entry, up to the count
   (gCollectionWork->unk3E); parts the player has hidden are skipped by draw_viewer_model_parts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_DrawCharacters(void) {
    f32 pos[4];
    DrawObjFull *o;
    s32 i;

    gCollectionWork->drawPass = 0;
    gCollectionWork->unk20C0 = 0;
    /* The drawing memory: the second 8 KB block after the skin areas (see get_viewer_skin_work_area).
       Code note: written this way so the compiler does not join the two distances, as the original keeps them. */
    gCollectionWork->drawBuffer = (s32)&((PassBlock *)(gOptionsWorkMemory[0] + 0x2BF000))[1];
    begin_render_pass_once();
    publish_secondary_scene_color();
    D_00313590[0] = 35.0f;
    Camera_SendToRenderer();
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_COLOR2, -1);
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 1);
    for (i = 0, o = gCollectionWork->objs; i < gCollectionWork->unk3E; i++, o++) {
        flmatGetTrans(pos, (void *)o->model->unk82C);
        draw_viewer_model_parts(o, o->unkF4, 0, 0, -1);
    }
}

/* Draws o's shown model parts, for Viewer_DrawCharacters every frame. SUBMAIN.BIN (the in-game program) has the same
   code as Model_DrawParts, without its parts drawn back to front for see-through and its shiny reflection parts. In:
   shown, a byte per part (0 hidden); a, b and color, not read. Parts in group -1 or 0 belong to no drawing group and
   are skipped.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_viewer_model_parts(DrawObjFull *o, u8 *shown, s32 a, s32 b, s32 color) {
    Mat44 m;
    s32 i;
    s32 h;
    Slot1468 *model = (Slot1468 *)o->model;
    ModelPart *part;
    s32 k;

    /* No texture movement. */
    flmatMakeTrans((f32 *)&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
    flSetRenderState(RS_BLEND, 0x32);
    /* The skin's work area for this pass: the memory where the bones' positions go so the model's skin (its surface)
       bends with them. */
    h = get_viewer_skin_work_area(0xFF);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(h, *model->blocks);
        part = (ModelPart *)model->buf;
    } else {
        flSetSkinTrans(*model->blocks);
        part = (ModelPart *)model->buf;
    }
    /* Each part in a group and shown: its materials, the drawing settings, its bone matrices, then draw it. */
    for (i = 0; i < model->nparts; i++, part++, shown++) {
        if (part->group != -1 && part->group != 0 && *shown != 0) {
            for (k = 0; k < part->nmats; k++) {
                flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[model->ids[part->mats[k]]]);
            }
            flSetRenderState(RS_BLEND, 0x32);
            flSetRenderState(RS_BLEND_OP, 0);
            flSetRenderState(RS_ALPHA_TEST, 5);
            flSetRenderState(RS_ALPHA_REF, 0);
            flSetRenderState(RS_COLOR2, -1);
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 1);
            if (model->unk818 != NULL) {
                flSetMatrixList(model->unk818 + i * 0x42, h);
            }
            flExecuteClay(part->group, 0);
        }
    }
}

void lift_viewer_root(DrawObjFull *o);

/* Gives the memory where drawing pass n keeps its bone positions for bending the model's skin: 8 KB a pass, eight
   passes, starting 0x2BF000 bytes into the options screen's spare memory. n 0xFF is the current pass; 8 or more gives
   none (0). SUBMAIN.BIN has the same code as Model_GetSkinWorkArea. draw_viewer_model_parts calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_viewer_skin_work_area(u8 n) {
    n = n == 0xFF ? (u8)gCollectionWork->drawPass : n;
    if (n >= 8) {
        return 0;
    }
    return gOptionsWorkMemory[0] + 0x2BF000 + (n << 13);
}

/* Poses a shown character's skeleton for drawing: keeps a copy of its place (unk80), sizes it, lifts the root when
   needed and poses the bones. SUBMAIN.BIN has the same code as Character_PoseSkeleton. CollectionPreview_Run calls it
   every frame for each model shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_PoseSkeleton(DrawObjFull *o) {
    if (o->active != 0) {
        o->unk80[0] = o->pos[0];
        o->unk80[1] = o->pos[1];
        o->unk80[2] = o->pos[2];
        flmatMakeScale((f32 *)(*(u8 **)((u8 *)o->model + 0x820) + 0x40), o->scale[0], o->scale[1], o->scale[2]);
        lift_viewer_root(o);
        Actor_PoseSkeleton(o);
    }
}

/* Works out where the character stands and how it faces, as one table of 16 numbers (a matrix, at byte 0x50 of its
   record) that the drawing code uses to place the model. First the frame's pushes (small moves asked for this frame)
   move its place. GAME.BIN has the same code as Char_UpdateMatrix, without its pose call. update_viewer_character
   calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_viewer_matrix(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    /* Its forward direction from the turn about y alone. */
    flmatInit(m);
    flmatInit(r);
    Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->forward[0], z, r);
    /* The full turn; the local push turned with it, plus the world push, moves the place. */
    Mtx_RotAngles(o->rot[0], o->rot[1], o->rot[2], m);
    flvecApplyMat33(d, o->pushLocal, m);
    o->pos[0] += d[0] + o->pushWorld[0];
    o->pos[1] += d[1] + o->pushWorld[1];
    o->pos[2] += d[2] + o->pushWorld[2];
    /* The pushes are used up. */
    o->pushLocal[2] = 0.0f;
    o->pushLocal[1] = 0.0f;
    o->pushLocal[0] = 0.0f;
    o->pushWorld[2] = 0.0f;
    o->pushWorld[1] = 0.0f;
    o->pushWorld[0] = 0.0f;
    /* The place goes in the table's last row, where the drawing code reads it. */
    m[12] = o->pos[0];
    m[13] = o->pos[1];
    m[14] = o->pos[2];
}

/* Lifts a character's root (the body's centre bone) while its bone 21 sits higher than a limit above its place, so
   tall poses do not sink in the floor. Which body part bone 21 is has not been checked. The lift is the height over
   the limit (the game's number D_00249214, game units), scaled by the character's height offset (its gravity field,
   set from the size tables; for players and NPCs also by its size against the table D_00568810) and divided by a
   second number (D_00249218); it is at least that offset. Viewer_PoseSkeleton calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void lift_viewer_root(DrawObjFull *o) {
    ModelMotion *a = (ModelMotion *)((u8 *)o->model + 0x820);
    FlBone *b = ((FlBone **)a)[21];
    f32 lift;
    f32 scale;
    f32 v;

    lift = (b->world[3][1] - o->pos[1]) - D_00249214;
    if (lift <= 0.0f) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        scale = o->gravity * (o->scale[1] / D_00568810[o->character][0]);
        break;
    case ACTOR_TYPE_ENEMY:
        scale = o->gravity;
        break;
    default:
        scale = 0.0f;
        break;
    }
    v = lift * scale / D_00249218;
    if (v < scale) {
        v = scale;
    }
    a->root->delta.y = v;
}

/* Steps the viewer to the next motion that the character has, d away (100 or -100 jump 100 at once, then single steps).
   Its only caller is Viewer_SetUpCharacter (d -1), as a model is set up, so the model starts on the highest motion it
   has at 100 or below. Motions run 0 to 1999 (0x7CF); reaching both ends clears the character's motion. Only motion
   groups 0, 1, 3 and 4 (gCollectionWork->unkD2) have motions; the caller always sets group 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_StepMotion(s32 d, DrawObjFull *o) {
    s16 all;
    s16 i;
    s32 k;
    MotionSet *set = o->motions[0];
    u8 ends;
    s16 *m;

    switch (gCollectionWork->unkD2) {
    case 0:
        /* Only kinds 0, 1, 3 and 4 have motions. */
    case 3:
    case 1:
    case 4:
        ends = 0;
        do {
            /* Move on; at an end, turn round. */
            gCollectionWork->motion += (s16)d;
            if (d == 100 || d == -100) {
                d /= 100;
            }
            if (gCollectionWork->motion >= 0x7CF) {
                gCollectionWork->motion = 0x7CF;
                d = -1;
                ends++;
            }
            if (gCollectionWork->motion <= 0) {
                gCollectionWork->motion = 0;
                d = 1;
                ends++;
            }
            /* Both ends passed and nothing found: clear. */
            if (ends >= 2) {
                goto clear;
            }
            /* The motion is there when any of its layers has recorded movement. The top bit (0x8000) of an index
               entry is a mark, so it is taken off before use. */
            m = &gCollectionWork->motion;
            all = 0;
            for (i = 0; i < set->per; i++) {
                k = set->index[*m] & 0x7FFF;
                all |= (s16)set->anims[k + i];
            }
        } while (!all);
        /* Start the motion found, looping. */
        start_track_motions(o, *m, 0.0f, 0.0f);
        set_motion_tracks_to_loop(o);
        break;
    }
    return;
/* Clear the character's motion links, movement and all twelve tracks (0x20 bytes, 32, each). */
clear:
    clear_motion_links_over_node_tree(((ModelMotion *)((u8 *)o->model + 0x820))->anim);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    for (i = 0; i < 12; i++) {
        memset((u8 *)o + i * 0x20 + 0x1E4, 0, 0x20);
    }
}

/* Puts the viewer's eye dist game units away from the first character's place (the first row of the places table,
   D_00568730), level with it, and points the camera from there, shifted by the camera offset the player sets.
   Viewer_ResetCharacter calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void aim_viewer_camera(void) {
    f32 d[3];
    f32 *y = &d[1];
    f32 *z = &d[2];
    u8 j = 2;

    /* The flat direction from the place to the eye, scaled to one game unit long. */
    d[0] = gCollectionWork->eye[0] - D_00568730[0][0];
    *y = gCollectionWork->eye[1] - D_00568730[0][1];
    *z = gCollectionWork->eye[2] - D_00568730[0][2];
    /* Code note: the odd (u8) index keeps the original's order of reads and writes. */
    d[(u8)1] = 0.0f;
    flvecNormalize(d);
    /* dist along it. */
    d[0] *= gCollectionWork->dist;
    *y *= gCollectionWork->dist;
    *z *= gCollectionWork->dist;
    gCollectionWork->eye[0] = D_00568730[0][0] + d[0];
    gCollectionWork->eye[2] = D_00568730[0][2] + d[j];
    /* The camera looks at a point 100 game units in front of the eye. */
    gCollectionWork->unk20CC[0] = gCollectionWork->eye[0];
    gCollectionWork->unk20CC[2] = gCollectionWork->eye[2] - 100.0f;
    gCollectionWork->unk20CC[1] = gCollectionWork->eye[1];
    gCameraTarget[0] = gCollectionWork->unk20CC[0] + gCollectionWork->cameraOffset[0];
    gCameraTarget[1] = gCollectionWork->unk20CC[1] + gCollectionWork->cameraOffset[1];
    gCameraTarget[2] = gCollectionWork->unk20CC[2] + gCollectionWork->cameraOffset[2];
    gCameraPos[0] = gCollectionWork->eye[0] + gCollectionWork->cameraOffset[0];
    gCameraPos[1] = gCollectionWork->eye[1] + gCollectionWork->cameraOffset[1];
    gCameraPos[2] = gCollectionWork->eye[2] + gCollectionWork->cameraOffset[2];
}

/* Sizes the whole model to the character's size: it sets the size in the first part of the skeleton, which every other
   bone hangs from. Does nothing when the model has no skeleton. SUBMAIN.BIN sizes its skeletons the same way.
   Viewer_ResetCharacter calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void scale_viewer_first_block(DrawObjFull *o) {
    u8 *block = ((Slot1468 *)o->model)->blockTable;

    if (block != NULL) {
        flmatMakeScale((f32 *)(*(u8 **)block + 0x40), o->scale[0], o->scale[1], o->scale[2]);
    }
}

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} ObjmotMotionSet;

void save_track_pose_for_blend(DrawObjFull *o, u16 layer);

s32 start_track_motion(DrawObjFull *o, ObjmotMotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);

/* Starts a motion on one of o's motion tracks (one motion playing on the character). In: ms, the motion set; motion,
   its number; layer, the track; start, the first frame; blend, frames to blend from the last motion (below 0: blend
   from the saved root movement). Out: 0 started, 1 no such motion (the track is then cleared). start_track_motions
   calls it for each track as a motion starts.
   Name: worked out from what it does.
   Code note: the track's place and the index table's read are written as sums of byte distances, and the type test
   as a switch, so the rebuilt code matches.
   Games: File 2 only.
   Versions: Japanese. */
s32 start_track_motion(DrawObjFull *o, ObjmotMotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ActorMotionTrack *l = (ActorMotionTrack *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ModelMotion *a = *(ModelMotion **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    /* Numbers with the 0x4000 mark (16,384 added), and numbers of 2000 or more, are no motion. */
    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    /* The motion's id: kinds 0 and 2 by hundreds and units, kind 1 through the index table. */
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
        break;
    }
    /* No motion: clear the track. */
    if (id == 0) {
        find_and_clear_animation_track_links(a->anim, layer);
        memset(l, 0, sizeof(ActorMotionTrack));
        return 1;
    }
    /* Note the motion and frame; at 30 frames a second the blend takes half as many frames. */
    l->motion = motion;
    l->start = start;
    if (gOptions.halfRate) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    /* With a blend: start it and keep the current pose to blend from. */
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        save_track_pose_for_blend(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    /* Set the motion and pose the first frame. */
    flSetMotionEx(a->anim, id, layer);
    Anim_PoseLayer(a->anim, start, layer);
    /* Track 0: the root's movement for the first frame. */
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            Viewer_TakeRootDelta(o, a);
        } else {
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
            case ACTOR_TYPE_NPC:
                scale = o->motionSpeed;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_motion_track(o, layer);
    /* The motion's length (unk4) and loop switch (unkC) are made even (an odd number loses 1); the loop frame (unk8)
       is only raised to 0 when it is below 0. */
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
    return 0;
}

/* Starts motion `motion` on all of o's tracks from its first motion set, and notes the motion's number on each
   track. Characters of kind 3 or 4 (o->unkFAC) get two tracks; others one per layer the set has (a layer is one body
   part's motion that plays alongside the others). The viewer calls it as a character's step starts and as a model
   is set up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_track_motions(DrawObjFull *o, s32 motion, f32 start, f32 blend) {
    u32 i;
    u32 n;

    switch (o->unkFAC) {
    case 3:
    case 4:
        n = 2;
        break;
    default:
        n = ((u8 *)o->motions[0])[1];             /* anims per motion (ObjmotMotionSet) */
        break;
    }
    for (i = 0; i < n; i++) {
        start_track_motion(o, o->motions[0], motion, i, start, blend);
        *(s16 *)((u8 *)o + 0x1F2 + i * 0x20) = motion;
    }
}
