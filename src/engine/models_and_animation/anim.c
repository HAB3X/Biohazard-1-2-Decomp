/* BOTH GAMES | engine > models and animation > anim.c */
/* Capcom's skeleton animation: how a character's motions (a walk, a reload, a stumble) move its bones. A model's
   skeleton is a tree of bones: each bone has a parent, a first child and a next sibling, and the walks here go down to
   a bone's children first, then along to its siblings, then back up (with gotos, as Capcom wrote them). Each bone
   belongs to a layer (an id): a group of bones that can play its own motion, so one part of the body can do something
   else from the rest. A motion is a block of memory found by its handle; for each bone in order it has a track, the
   keys (the values at chosen frames) of the bone's channels: three scales, three turns and three moves (0 to 8). Posing
   a bone at a frame reads its channels from its track on top of its bind pose (the bone's resting place) and builds its
   local matrix (a table of numbers that turns and moves it). The game poses its characters every frame through these.
   Times are in the motion's frames.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "model.h"
#include "vu0.h"
#include "engine_pictures_and_textures_decls.h"
#include "anim_decls.h"

/* A motion (the memory block a handle gives). */
typedef struct {
    u16 flags;                  /* 0x0: the top bit (0x8000) set: the motion has a loop point (unkC) */
    u8 unk2[6];
    f32 length;                 /* 0x8: in frames */
    f32 unkC;                   /* 0xC: the loop point, in frames (read by flGetMotionSetLoopInfo) */
    s32 tracks;                 /* 0x10: offset of its node tracks */
} AnimMotion;

/* A node's track in a motion: its channels' keys (8 bytes each, byte 1 the channel). */
typedef struct {
    u16 flags;          /* 0x0: & 0xF000: 0x1000 channels as stored, 0x2000 packed (angles in 0x10000 a turn, the rest
                           in 16ths) */
    s16 n;              /* 0x2: channels */
    s32 keys;           /* 0x4: offset from the motion */
} AnimTrack;

extern AnimMotion *gMotionBase;  /* the motion being set */
extern f32 gFixedAngleToRadian;          /* 2 pi / 0x10000 */

AnimMotion *flPS2GetSystemBuffAdrs(s32 handle);
f32 flFCVGetValue2(f32 time, u8 *chan, u16 *last);
s32 flGetFcurveValue(AnimTrack *track, f32 *bind, f32 *cur, f32 frame, u16 *state);

s32 flBlendMotionExSub(FlBone *n, FlBone *m, f32 a, f32 b, u16 id);
s32 clear_anim_links_in_subtree(FlBone *n, u16 id);
s32 flSetMotionExSub(FlBone *n, u32 *data, u16 id);
FlBone *flFindGroupRoot(FlBone *n, u16 id);
s32 pose_layer_bones_at_frame(f32 frame, FlBone *b, u16 id);
s32 compute_node_matrix_at_time(AnimTrack *t, f32 *bind, f32 time, f32 *v, f32 *m, u16 *last);
s32 pose_all_bones_at_frame(FlBone *b, f32 frame);
s32 bind_sequential_motion_offsets(FlBone *n, u32 *data);

/* flMotionSetBaseAddress: fl stands for Capcom's low-level library.
   Makes motion (a handle) the current one, for the key readers too. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called each time a character's bones are posed for a frame.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173A50
void flMotionSetBaseAddress(s32 motion) {
    gMotionBase = flPS2GetSystemBuffAdrs(motion);
    flFCVSetBaseAddress(gMotionBase);
}

/* Answers in out how far bone b's own motion moves it between times t0 and t1 (frames): the change in its matrix's
   place, in game units. The walking steps use it to learn how far 20 frames of a motion carry a character. Answers 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173BD0
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b) {
    f32 m0[16];
    f32 m1[16];
    f32 tmp[12];
    AnimTrack *track;

    flMotionSetBaseAddress(b->motion);
    track = (AnimTrack *)(b->track + (u32)gMotionBase);
    compute_node_matrix_at_time(track, b->bind[0], t0, tmp, m0, b->lastKey);
    compute_node_matrix_at_time(track, b->bind[0], t1, tmp, m1, b->lastKey);
    out[0] = m1[12] - m0[12];
    out[1] = m1[13] - m0[13];
    out[2] = m1[14] - m0[14];
    return 1;
}

/* Mixes the pose of layer id of src's tree into dst's: dst's pose times weight a plus src's times weight b, for a
   smooth change from one motion to the next. Answers 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it each frame while a character changes from one motion to the next, so you see no jump.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173CA0
s32 flBlendMotionEx(FlBone *dst, FlBone *src, u16 id, f32 a, f32 b) {
    flBlendMotionExSub(flFindGroupRoot(dst, id), flFindGroupRoot(src, id), a, b, id);
    return 1;
}

/* The walk behind flBlendMotionEx: for each bone of layer id from n on (and m's matching bone), mixes its scales and
   its local matrix as n times a plus m times b. It goes into the children only of bones in the layer. Answers 1. Name:
   from Monster Hunter 1's decomp (mh1-xbox).
   Called by flBlendMotionEx.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173D20
s32 flBlendMotionExSub(FlBone *n, FlBone *m, f32 a, f32 b, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->cur[0][0] = n->cur[0][0] * a + m->cur[0][0] * b;
        n->cur[0][1] = n->cur[0][1] * a + m->cur[0][1] * b;
        n->cur[0][2] = n->cur[0][2] * a + m->cur[0][2] * b;
        flmatBlend(n->local[0], n->local[0], m->local[0], a, b);
        if (n->child != NULL) {
            m = m->child;
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        m = m->next;
        n = n->next;
        goto top;
    }
    while (n != root) {
        while (n->next != NULL) {
            n = n->next;
            m = m->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
        m = m->parent;
    }
    return 1;
}

/* Takes the motion off every bone of n's tree, so none of them moves until a new one is set. Answers 1. Name: worked
   out from what it does (first given by a fan's label list).
   Runs when a character is set up for a new room (Player_RoomStart, Char_ResetForRoomChange).
   Games: Both games.
   Versions: Japanese. */
s32 clear_motion_links_over_node_tree(FlBone *n) {
    FlBone *root = n;

top:
    n->motion = 0;
    n->track = 0;
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return 1;
}

/* Takes the motion off the bones of layer id of root's tree. Answers 1. Name: worked out from what it does (first given
   by a fan's label list).
   Runs when a character or lobby figure starts a new motion, before it is set.
   Games: Both games.
   Versions: Japanese. */
s32 find_and_clear_animation_track_links(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        clear_anim_links_in_subtree(n, id);
    }
    return 1;
}

/* The walk behind find_and_clear_animation_track_links: takes the motion off each bone of layer id from n on, going
   into the children only of bones in the layer. Answers 1. Name: worked out from what it does (first given by a fan's
   label list).
   Called by find_and_clear_animation_track_links.
   Games: Both games.
   Versions: Japanese. */
s32 clear_anim_links_in_subtree(FlBone *n, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->motion = 0;
        n->track = 0;
        if (n->child != NULL) {
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
    }
    return 1;
}

/* Starts motion (a handle) on the bones of layer id of root's tree: each bone of the layer, in order, takes the next of
   the motion's tracks. Answers 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Runs when a character or lobby figure starts a new motion (Actor_StartMotionTrack, Avatar_StartMotionTrack).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001740F0
s32 flSetMotionEx(FlBone *root, s32 motion, u16 id) {
    u32 *data;
    FlBone *n;
    AnimMotion *m;

    gMotionBase = m = flPS2GetSystemBuffAdrs(motion);
    data = (u32 *)(m->tracks + (u32)gMotionBase);
    gCurrentMotionHandle = motion;
    n = flFindGroupRoot(root, id);
    if (n != NULL) {
        flSetMotionExSub(n, data, id);
    }
    return 1;
}

/* The walk behind flSetMotionEx: gives each bone of layer id from n on the current motion and its next track (data),
   going into the children only of bones in the layer. Answers 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flSetMotionEx.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174170
s32 flSetMotionExSub(FlBone *n, u32 *data, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->motion = gCurrentMotionHandle;
        n->track = *data++;
        if (n->child != NULL) {
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        while (n->next != NULL) {
            n = n->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
    }
    return 1;
}

/* flFindGroupRoot: fl stands for Capcom's low-level library.
   Answers the first bone of layer id in n's tree (looking down to the children first), or nothing (NULL, an empty
   address) when the layer has no bones. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called whenever a layer's motion is started, blended or played.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174210
FlBone *flFindGroupRoot(FlBone *n, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        return n;
    }
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return NULL;
}

/* flGetMotionSetTime: fl stands for Capcom's low-level library.
   Answers motion's length, in frames (30 a second). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when a motion starts and when the game asks where a motion ends.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174290
f32 flGetMotionSetTime(s32 motion) {
    return flPS2GetSystemBuffAdrs(motion)->length;
}

/* Answers 1, with the motion's loop point (the frame it loops back to, kept in unkC) in out, when the motion has one
   (the top bit, 0x8000, of its flags is set); else 0, with 0 in out. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when a motion starts and when the game asks where a motion loops.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001742B0
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out) {
    AnimMotion *m = flPS2GetSystemBuffAdrs(motion);

    if (m->flags & 0x8000) {
        *out = m->unkC;
        return 1;
    }
    *out = 0.0f;
    return 0;
}

/* Poses the bones of layer id of root's tree at frame. Answers 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it every frame to put a model's bones in their pose for that frame.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174550
s32 flPlayMotionExSI(FlBone *root, u16 id, f32 frame) {
    FlBone *b = flFindGroupRoot(root, id);

    pose_layer_bones_at_frame(frame, b, id);
    return 1;
}

/* Poses the bones of layer id from b on (its later siblings and, for bones in the layer, their children) at frame: each
   starts from its bind pose, takes its motion's channels when it has a motion, and gets its local matrix. Answers 1.
   Called every frame by flPlayMotionExSI.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 pose_layer_bones_at_frame(f32 frame, FlBone *b, u16 id) {
    s32 i;

    flMotionSetBaseAddress(b->motion);
    if (b->layer == id) {
        for (i = 0; i < 10; i++) {
            (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
        }
        if (b->motion != 0) {
            flGetFcurveValue((AnimTrack *)(b->track + (u32)gMotionBase), b->bind[0], b->cur[0], frame,
                             b->lastKey);
        }
        flGetMatrixWithoutScale(b->local[0], b->cur[0]);
        if (b->child != NULL) {
            pose_layer_bones_at_frame(frame, b->child, id);
        }
    }
    if (b->next != NULL) {
        pose_layer_bones_at_frame(frame, b->next, id);
    }
    return 1;
}

/* Poses every bone of b's tree at frame (pose_all_bones_at_frame). Name: worked out from what it does (first given by a
   fan's label list).
   Called every frame while a character's main motion plays (Actor_AdvanceMainMotion).
   Games: Both games.
   Versions: Japanese. */
s32 sample_whole_node_tree_tail_adapter(FlBone *b, f32 frame) {
    return pose_all_bones_at_frame(b, frame);
}

/* Poses layer id of root's tree at frame (flPlayMotionExSI); the player's actions use it. Name: worked out from what it
   does.
   Games: Both games.
   Versions: Japanese. */
s32 Anim_PoseLayer(FlBone *root, u16 id, f32 frame) {
    return flPlayMotionExSI(root, id, frame);
}

/* Builds a bone's matrix m at time (frames): v gets the bone's ten numbers from its rest pose (bind), and the ones the
   track animates are read from their keys; m is then made from the first nine: the size (three numbers), the three
   turns and the place (three numbers). The tenth is copied but not used to build m. last keeps each channel's last
   key, so the next read starts there. Answers 1. Name: worked out from what it does.
   Called when the game works out how far a motion moves the body (flCalcTransVelocity).
   Games: Both games.
   Versions: Japanese. */
s32 compute_node_matrix_at_time(AnimTrack *t, f32 *bind, f32 time, f32 *v, f32 *m, u16 *last) {
    s32 i;
    u8 *c;
    u8 k;
    u16 k2;
    s32 j;
    f32 *p;
    u8 *c2;

    /* Start from the bind pose. */
    for (i = 0; i < 10; i++) {
        v[i] = bind[i];
    }
    if (t != NULL) {
        switch (t->flags & 0xF000) {
        case 0x1000:
            /* Kind 0x1000: each key's value is used as stored. */
            c = (u8 *)(t->keys + (u32)gMotionBase);
            for (i = 0; i < t->n; i++, c += 8) {
                k = c[1];
                v[k] = flFCVGetValue2(time, c, &last[k]);
            }
            break;
        case 0x2000:
            /* Kind 0x2000 (packed): the turns (channels 3 to 5) are in 0x10000 a full turn, so turn them into radians;
               the rest are in sixteenths. */
            c2 = (u8 *)(t->keys + (u32)gMotionBase);
            for (j = 0; j < t->n; j++, c2 += 8) {
                k2 = c2[1];
                p = &v[k2];
                *p = flFCVGetValue2(time, c2, &last[k2]);
                switch (k2) {
                case 3:
                case 4:
                case 5:
                    *p = *p * gFixedAngleToRadian;
                    break;
                default:
                    *p = *p / 16.0f;
                    break;
                }
            }
            break;
        }
    }
    /* Build the matrix: scale, then the turns, then the place. */
    flmatMakeScale(m, v[0], v[1], v[2]);
    flmatRotXYZ33(m, v[3], v[4], v[5]);
    m[12] = v[6];
    m[13] = v[7];
    m[14] = v[8];
    return 1;
}

/* Poses every bone of b's tree at frame, whatever its layer: as pose_layer_bones_at_frame, without the layer test.
   Answers 1. Name: worked out from what it does.
   Called every frame while a character's main motion plays.
   Games: Both games.
   Versions: Japanese. */
s32 pose_all_bones_at_frame(FlBone *b, f32 frame) {
    s32 i;

    for (i = 0; i < 10; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    if (b->motion != 0) {
        flMotionSetBaseAddress(b->motion);
        flGetFcurveValue((AnimTrack *)(b->track + (u32)gMotionBase), b->bind[0], b->cur[0], frame,
                         b->lastKey);
    }
    flGetMatrixWithoutScale(b->local[0], b->cur[0]);
    if (b->child != NULL) {
        pose_all_bones_at_frame(b->child, frame);
    }
    if (b->next != NULL) {
        pose_all_bones_at_frame(b->next, frame);
    }
    return 1;
}

/* Starts motion (a handle) on every bone of root's tree, whatever its layer: each takes the next of the motion's
   tracks. Answers 1. Name: worked out from what it does (first given by a fan's label list).
   Runs when a character starts a whole-body motion.
   Games: Both games.
   Versions: Japanese. */
s32 bind_motion_offsets_to_nodes(FlBone *root, s32 motion) {
    u32 *data;
    AnimMotion *m;

    gMotionBase = m = flPS2GetSystemBuffAdrs(motion);
    data = (u32 *)(m->tracks + (u32)gMotionBase);
    gCurrentMotionHandle = motion;
    bind_sequential_motion_offsets(root, data);
    return 1;
}

/* The walk behind bind_motion_offsets_to_nodes: gives every bone from n on the current motion and its next track, as
   flSetMotionExSub does without the layer test. Answers 1. Name: worked out from what it does (first given by a fan's
   label list).
   Called by bind_motion_offsets_to_nodes.
   Games: Both games.
   Versions: Japanese. */
s32 bind_sequential_motion_offsets(FlBone *n, u32 *data) {
    FlBone *root = n;

top:
    n->track = *data++;
    n->motion = gCurrentMotionHandle;
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return 1;
}
