/* BOTH GAMES | engine > models and animation > chardata.c */
/* SUBMAIN.BIN: each character's data block, 0x1324 (4,900) bytes, kept in a row at D_0023BCD0 (gOptions.charData):
   blocks 0-3 the players, 4 the NPCs (computer-run people), and from 5 one per enemy type. A block is read from a file
   the table D_00358310 names, and the character's model points at it. Also two small helpers that work with angles.
   Angles here are whole numbers where 0x10000 (65,536) is one full turn.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "vu0.h"
#include "collection_f2.h"
#include "engine_decls.h"
#include "shared_decls.h"
#include "chardata_decls.h"
#include "enums/actor_type.h"

/* The enemy's variant (File 1's unkBBA). object.h's File 2 layout puts unkBBA at 0xBCE, but File 2's
   code reads the variant two u16 further on, at 0xBD2. */
#ifdef VERSION_F2
#define OBJ_VARIANT(o) ((&(o)->virusHold3)[2])
#else
#define OBJ_VARIANT(o) ((o)->virusHold3)
#endif

#define CHAR_DATA_SIZE 0x1324
#define CHAR_DATA_NPC 4         /* the block index of the NPCs' data (players take 0-3) */
#define CHAR_DATA_ENEMY 5       /* the block index of the first enemy type's data */

Vec3 D_00358BB8 = { 0.0f, 0.0f, 1.0f };

void flMemcpy(void *dst, const void *src, s32 n);
void attach_char_data_block(DrawObjFull *o, s32 i);
f32 flFraction(f32 x);
u32 get_yaw_between_points(const f32 *a, const f32 *b);
u32 get_pitch_between_points(const f32 *a, const f32 *b);

/* Moves point pos by dist (game units) in the direction angle points, turning around the up axis (y) from straight
   ahead (D_00358BB8, the z direction). Nothing in the C or the asm calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void move_pos_by_angle(f32 *pos, s32 angle, f32 dist) {
    Vec3 v = D_00358BB8;

    /* Turn the straight-ahead direction by the angle (two pi times the share of a turn gives radians). */
    flvecRotY(&v, kTwoPi * (s32)(u16)angle / 65536.0f);
    v.x *= dist;
    v.y *= dist;
    v.z *= dist;
    pos[0] += v.x;
    pos[1] += v.y;
    pos[2] += v.z;
}

/* Notes where the characters' data blocks start (gOptions.charData) in D_0023BCD0, the place this file reads it from,
   and answers it. Called by Character_LoadDataBlock the first time it runs.
   Name: worked out from what it does.
   Code note: it is private to this file (static), as the original's code shows; else the caller rebuilds
   differently.
   Games: Both games.
   Versions: Japanese. */
static u8 *get_char_data_base(void) {
    D_0023BCD0 = gOptions.charData;
    return D_0023BCD0;
}

/* Loads character o's data block from its file into its place in the row and points o's model at it. A player's block
   goes in its own place (o->kind) from the file for its character, the NPCs share block 4, and an enemy uses the block
   its type and variant give (when that type has one; else nothing is loaded). Any other kind of thing only reads a
   file into the work memory: the file numbered in the table of character data files (D_00358310) at row table, place
   index. Before a load it clears the model's two links to its data block (unk1460, unk1464; see
   attach_char_data_block). Answers the bytes read (0 when nothing was). Runs when a room's characters are set up from
   loose files rather than archives (game_setup.c, the enemy placement code).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index) {
    ThingDef *def;

    if (D_0023BCD0 == NULL && get_char_data_base() == NULL) {
        return 0;
    }
    /* Code note: the model is read as a Slot1468 afresh at every use; kept in one named place, the rebuilt code
       differs. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER: {
        /* A player: the block for this player, from its character's file. */
        s32 n;

        index = o->kind;
        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][o->character], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + index * CHAR_DATA_SIZE, (void *)gOptions.workMemory, CHAR_DATA_SIZE);
            attach_char_data_block(o, index);
        }
        return n;
    }
    case ACTOR_TYPE_NPC: {
        /* An NPC: block 4, from the first file. */
        s32 n;

        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][0], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + CHAR_DATA_NPC * CHAR_DATA_SIZE, (void *)gOptions.workMemory, CHAR_DATA_SIZE);
            attach_char_data_block(o, CHAR_DATA_NPC);
        }
        return n;
    }
    case ACTOR_TYPE_ENEMY: {
        /* An enemy: its type's description for its variant says whether it has a block and which. */
        s32 n;

        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        /* Code note: the place in the table is added before the table's start, as the original does. */
        def = (ThingDef *)(OBJ_VARIANT(o) * (s32)sizeof(ThingDef) + (s32)gThingKinds[o->kind].defs);
        if (def->hasData == 0) {
            return 0;
        }
        index = def->data;
        n = gfx_decode_image_dispatch(D_00358310[0][index], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + (index + CHAR_DATA_ENEMY) * CHAR_DATA_SIZE, (void *)gOptions.workMemory,
                    CHAR_DATA_SIZE);
            attach_char_data_block(o, index + CHAR_DATA_ENEMY);
        }
        return n;
    }
    default:
        /* Anything else: just read the file. */
        return gfx_decode_image_dispatch(D_00358310[table][index], (void *)gOptions.workMemory, 1, 0);
    }
}

/* Does nothing (empty in the original). game_setup.c calls it after a player's data block loads from loose files.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_DataLoadHook(void) {
}

/* Points o's model at data block i: it keeps two links to it, the block's start (unk1460) and the part 0x74 (116)
   bytes into it (unk1464); what that second part holds is not known yet. Called by Character_LoadDataBlock once a
   block has loaded, while a room's characters are set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void attach_char_data_block(DrawObjFull *o, s32 i) {
    ((Slot1468 *)o->model)->unk1460 = D_0023BCD0 + i * CHAR_DATA_SIZE;
    ((Slot1468 *)o->model)->unk1464 = D_0023BCD0 + i * CHAR_DATA_SIZE + 0x74;
}

/* Works out two numbers from where point v sits against the camera: sideways (outA), the camera's turn plus the point's
   as seen from the camera, as shares of a full turn, times x; up and down (outB), the same with the tilts, times y.
   Each keeps only the part after the point (0 to just under 1). A room light's effect keeps them each frame
   (RoomLight_UpdateEffect).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Camera_GetScrollUV(f32 x, f32 y, f32 *v, f32 *outA, f32 *outB) {
    f32 viewPitch;
    f32 viewYaw;
    f32 pointYaw;
    f32 pointPitch;

    /* The camera's own turn and tilt, as shares of a turn. */
    viewYaw = (f32)(get_yaw_between_points(gCameraTarget, gCameraPos) & 0xFFFF) / 65536.0f;
    viewPitch = (f32)(get_pitch_between_points(gCameraTarget, gCameraPos) & 0xFFFF) / 65536.0f;
    /* The point's turn and tilt as seen from the camera. */
    pointYaw = (f32)((0x10000 - get_yaw_between_points(v, gCameraPos)) & 0xFFFF) / 65536.0f;
    pointPitch = (f32)(get_pitch_between_points(v, gCameraPos) & 0xFFFF) / 65536.0f;
    *outA = flFraction(x * (viewYaw + pointYaw));
    *outB = flFraction(y * (viewPitch + pointPitch));
}
