/* FILE 2 ONLY | engine > maths > geom_f2.c */
/* SUBMAIN.BIN, File 2: File 2's own forms of a few File 1 functions (src/engine/maths/geom.c): opening the message
   screen, finding a room object's model blocks, the angles from one character to another, and where two lines cross.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "model.h"
#include "object.h"
#include "vu0.h"
#include "collection_f2.h"
#include "g_mutant_actions.h"
#include "engine_maths_decls.h"
#include "engine_starting_up_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "engine_maths_f2_decls.h"
#include "geom_f2_decls.h"


/* Opens the message screen: clears the per-frame drawing jobs (clear_frame_callbacks), adds the message screen's
   drawing (draw_message_screen) and starts its message queue. No caller is found in the C or the asm (it may be reached
   through a table).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MessageScreen_Open(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* What RoomModel_LoadBlockSet fills of its caller's work. */
typedef struct {
    u8 unk0[0x30];
    u8 on[0x10];            /* 0x30 */
    Block64 blocks[8];      /* 0x40 */
    u8 unk240[2];
    s16 set;                /* 0x242 */
} ModelBlocks;

/* Finds the room object id in the table of the room's object models (D_0039B740, filled when the room loads) and
   copies the object's set of blocks into w, marking each one on. A block is 16 numbers (0x40 bytes) the model keeps for
   one of its parts, up to 8 parts; what the 16 numbers hold is not known yet. Answers the set's number, or -1 when the
   room has no such object. Runs when an item is put in the room (ItemActor_Create and others), so the item shows
   with its own model.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 RoomModel_LoadBlockSet(ModelBlocks *w, s16 id) {
    s32 i;
    s32 j;

    for (i = 0; i < D_0039B740.nroots; i++) {
        if (id == D_0039B740.root[i].id) {
            w->set = D_0039B740.root[i].set;
            for (j = 0; j < D_0039B740.nBlocks[w->set]; j++) {
                w->on[j] = 1;
                w->blocks[j] = D_0039B740.blocks[w->set][j];
            }
            return w->set;
        }
    }
    return -1;
}

/* Answers which of the room's object models is object id (its place in the list), or -1 when there is none. File 2's
   copy of RoomModel_FindRoot. Runs when a room item is drawn (RoomItem_DrawF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s16 RoomModel_FindRootF2(s16 id) {
    s32 i;

    for (i = 0; i < D_0039B740.nroots; i++) {
        if (id == D_0039B740.root[i].id) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 a, b, c, d;
} Angles4;


/* Answers 1 when o's model has its bones loaded (the skeleton that poses it), else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 HasBones(DrawObjFull *o) {
    s32 has = 0;

    if (o->model != NULL && *(FlBone **)&o->model->unk0[0x820] != NULL) {
        has = 1;
    }
    return has;
}

/* Works out the up-and-down and sideways angles from bone `bone` of character o to bone pbone of character p, and
   writes them to ang (four 2-byte numbers). A character with no bones loaded uses its own position. Does nothing unless
   both characters are active. Runs when a character aims at another (Char_StepAimAtTarget, Char_LeanToAim).
   Name: worked out from what it does.

   How the games differ: File 1's form (geom.c) does not test that both are active.

   Games: File 2 only.
   Versions: Japanese. */
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang) {
    Angles4 out;
    const f32 *from;
    const f32 *to;

    if (ang != NULL && o != NULL && p != NULL && o->active != 0 && p->active != 0) {
        /* From: the bone's place in the world, or the character's position. */
        if (HasBones(o)) {
            from = ((FlBone **)&o->model->unk0[0x820])[bone]->world[3];
        } else {
            from = o->pos;
        }
        /* To: the same for the other character. */
        if (HasBones(p)) {
            to = ((FlBone **)&p->model->unk0[0x820])[pbone]->world[3];
        } else {
            to = p->pos;
        }
        Geom_PitchAndHeadingTo((s16 *)&out, from, to);
        *(Angles4 *)ang = out;
    }
}

/* Finds where the line from p along d crosses the line from q along e. Unlike the rest of the game (where y is up and
   the floor is x and z), this sum treats the lines as lying flat on the plane of x and y: it turns about the z axis
   (D_00353200 holds 0, 0, 1) and sets out's z to 0. Answers 1 with the point in out, or 0 when a direction is zero or
   the lines are parallel. No caller is found in the C or the asm.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Ground_IntersectLines(f32 *out, const f32 *p, const f32 *d, const f32 *q, const f32 *e) {
    Vec3 a;
    f32 t;
    Vec3 b;
    Vec3 n;
    f32 c;
    f32 end;
    f32 off;
    Vec3 up = D_00353200;

    if (d[0] == 0.0f && d[1] == 0.0f && d[2] == 0.0f) {
        return 0;
    }
    if (e[0] == 0.0f && e[1] == 0.0f && e[2] == 0.0f) {
        return 0;
    }
    /* Make both directions one unit long; equal or opposite directions are parallel. */
    a = *(const Vec3 *)d;
    b = *(const Vec3 *)e;
    flvecNormalize(&a.x);
    flvecNormalize(&b.x);
    c = flvecInnerProduct(&a.x, &b.x);
    if (c == 1.0f || c == -1.0f) {
        return 0;
    }
    /* n: a direction at right angles to the second line, in the same flat plane. Measuring p and q along n tells how
       far along d the first line must go to reach the second (t). */
    flvecOuterProduct(&n.x, &up.x, &b.x);
    off = flvecInnerProduct(p, &n.x);
    end = flvecInnerProduct(q, &n.x);
    t = (end - off) / flvecInnerProduct(d, &n.x);
    out[0] = p[0] + t * d[0];
    out[1] = p[1] + t * d[1];
    out[2] = 0.0f;
    return 1;
}
