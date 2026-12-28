// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > maths > geom.c */
/* Geometry helpers the whole game uses: which way one point is from another, turning a character a little each frame
   towards a direction, whether a point is inside a floor zone, points on curves, and small sums on 3D points. Words
   used here:
     - a game angle runs from 0 to 0x10000 for a full turn (0x4000 is a quarter turn).
     - the heading is the direction to face across the floor (the x-z plane: x and z run across the floor, y is up);
       the pitch is how far up or down.
     - a vector is a point or direction as three numbers (x, y, z). A normal is the direction straight out of a
       flat surface; a unit vector is one 1 long.
     - a matrix is the 4 by 4 table of numbers that turns and places a model.
     - a polygon is a flat shape with straight sides (a zone's outline); its points go round it one way, clockwise
       or anticlockwise ("winding").
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "g_mutant_actions.h"

/* Headings between points. */

extern f32 kTinyX;      /* (a tiny x, so the heading of straight up/down is defined) */

/* Answers the heading from a to b across the floor (a game angle: 0x10000 is a full turn).
   The game uses it to turn enemies and characters towards a point, for example a zombie turning to the player who
   hit it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Geom_HeadingTo(const f32 *a, const f32 *b) {
    f32 d[3];
    u8 k = 2;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    if (d[0] == 0.0f) {
        d[0] = kTinyX;
    }
    /* Code note: reading the third number through the small counter k keeps the differences in memory, as the
       original does; with d[2] written out the rebuilt code differs. */
    return flConvertRtoS(flArcTan2(d[0], d[k]));
}

f32 flSin(f32 x);   /* sin */
extern f32 D_00239CEC;      /* pi / 4 (an eighth of a turn, in the maths library's angle units), kept in the
                               program's fixed data */

#ifndef VERSION_F2
/* Answers the sine of an angle given in eighths of a turn: a is multiplied by an eighth of a turn (the number kept in
   D_00239CEC) and handed to flSin. (The maths library measures angles in radians: half a turn is pi, about 3.14.)
   The game uses it to make a room light flicker (Task_FlickerThenFadeLight).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00239CEC * (f32)(u32)a);
}
#endif


/* Four game angles side by side: pitch, heading, roll and one spare (w). */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Ang;

/* Gives the angles from one point to another into the four angles at ang: the first is the pitch (up or down), the
   second the heading (across the floor), the third 0.
   @bug: the spare angle (a.w) is never set, so the last copy writes a leftover number into the caller's fourth angle.
   The original does the same (it stores all four).
   The game uses it to aim heads and bodies at a target: a character's head turning to look, a crow diving, a dog
   tracking you.
   Name: worked out from what it does.
   Code note: the differences are written by name (d.x) and read back as a list of numbers; using one form for both
   rebuilds different code.
   Games: Both games.
   Versions: Japanese. */
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to) {
    Vec3 d;
    Ang a;
    f32 h;

    d.x = to[0] - from[0];
    d.y = to[1] - from[1];
    d.z = to[2] - from[2];
    if (d.x == 0.0f) {
        d.x = kTinyX;
    }
    h = Math_SafeSqrt(((f32 *)&d)[0] * ((f32 *)&d)[0] + ((f32 *)&d)[2] * ((f32 *)&d)[2]);
    if (h == 0.0f) {
        h = kTinyX;
    }
    a.y = flConvertRtoS(flArcTan2(((f32 *)&d)[0], ((f32 *)&d)[2]));
    a.x = flConvertRtoS(flArcTan2(((f32 *)&d)[1], h));
    a.z = 0;
    *(Ang *)ang = a;
}

/* Gives the pitch and heading from one character to another.
   The game uses it to tell whether one character is in front of another, for example before using an item on them.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void get_angles_between_characters(DrawObjFull *o, DrawObjFull *p, s16 *ang) {
    Ang a;

    Geom_PitchAndHeadingTo((s16 *)&a, o->pos, p->pos);
    *(Ang *)ang = a;
}

#ifndef VERSION_F2
/* Gives the pitch and heading from a bone of one character to a bone of another (their own places while they have no
   bones). A model keeps its list of bones 0x820 bytes into its data; no list there: the model has no bones.
   The game uses it when a character aims a gun or leans to aim at a target (Char_StepAimAtTarget, Char_LeanToAim,
   Player_UpdateGunElevation): you see the gun rise or drop to point at the enemy.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang) {
    Ang a;
    const f32 *from;
    const f32 *to;

    if (*(FlBone **)&o->model->unk0[0x820] != NULL) {
        from = ((FlBone **)&o->model->unk0[0x820])[bone]->world[3];
    } else {
        from = o->pos;
    }
    if (*(FlBone **)&p->model->unk0[0x820] != NULL) {
        to = ((FlBone **)&p->model->unk0[0x820])[pbone]->world[3];
    } else {
        to = p->pos;
    }
    Geom_PitchAndHeadingTo((s16 *)&a, from, to);
    *(Ang *)ang = a;
}
#endif

/* Answers which way is the shorter turn from heading a to heading b: 1 or -1.
   The game uses it when a character starts pushing something (Char_ChoosePushStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 get_shorter_turn_direction(s16 a, s16 b) {
    return ((b - a) & 0x8000) ? -1 : 1;
}

/* Turns the angle *cur by step towards to, the short way round, as a character turns to face something a little each
   frame. Answers 1 once it gets there (it then sits exactly on to), 0 while still turning.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step) {
    s16 d = to - *cur;

    /* The short way is backwards: turn back, and stop on `to` when it would pass it. */
    if ((u16)d > 0x8000) {
        *cur -= step;
        if (d + step >= 0) {
            *cur = to;
            return 1;
        }
    } else {
        /* Else turn forwards, the same way. */
        *cur += step;
        if (d - step <= 0) {
            *cur = to;
            return 1;
        }
    }
    return 0;
}

/* Answers the heading from a to b, as Geom_HeadingTo does. Only the guard differs: this one swaps a zero z distance for
   kTinyX (0.0001), that one a zero x distance. The two differ only when that distance is exactly zero, and then by one
   unit of the 65,536 to a turn, so it is not a bug.
   The game uses it for the camera's scrolling backgrounds, effects, a partner's heading and shiny surfaces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 get_yaw_between_points(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = kTinyX;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

f32 sqrt_abs(f32 x);

/* Answers the pitch from a to b: how far up or down b is, against the distance across the floor (a game angle; 0x10000
   is a full turn).
   The game uses it for the camera's scrolling backgrounds, effects and shiny surfaces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 get_pitch_between_points(const f32 *a, const f32 *b) {
    f32 d[3];
    f32 h;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    h = sqrt_abs(d[0] * d[0] + d[2] * d[2]);
    if (h == 0.0f) {
        h = kTinyX;
    }
    return flConvertRtoS(flArcTan2(d[1], h));
}

/* The effect models loaded. */
typedef struct {
    u8 unk0[0x820];
    s16 count;          /* 0x820 */
    s16 unk822;
    s16 ids[1];         /* 0x824 */
} EffectModels;

extern EffectModels D_00389750;

/* Answers which of the loaded effect models has number id (-1: none).
   Called when an effect starts (a blob shadow under a character, sparks, blood).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Effect_FindModelIndex(s16 id) {
    s32 i;

    for (i = 0; i < D_00389750.count; i++) {
        if (id == D_00389750.ids[i]) {
            return i;
        }
    }
    return -1;
}

#include "model.h"
#include "engine_pictures_and_textures_decls.h"

extern RoomObjModel D_0039A3D0;

/* Answers which of the room's object models has number id (-1: none).
   Called when a room's items and objects are loaded or an item is shown.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s16 RoomModel_FindRoot(s16 id) {
    s32 i;

    for (i = 0; i < D_0039A3D0.nroots; i++) {
        if (id == (s16)D_0039A3D0.rootId[i]) {
            return i;
        }
    }
    return -1;
}

#include "options.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"
#include "engine_pictures_and_textures_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "engine_drawing_decls.h"
#include "geom_decls.h"

/* Asks for effect film number id (a short film drawn on a room's surface) and lets go of the one playing. In
   scenario 0, room 1 it asks for film 0x80 (128) whatever id is. It wipes the film work area (gMovieWork) clean and
   marks the film "asked for"; EffectMovie_StartRequested starts it on the next frame.
   Runs when a room starts its moving textures (Room_StartTextureEffects).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void EffectMovie_Request(s32 id) {
    release_effect_movie();
    if (gOptions.scenario == 0 && gOptions.room == 1) {
        id = 0x80;
    }
    memset(gMovieWork, 0, sizeof(gMovieWork));
    D_00320A44[0] = id;
    D_00320A42[0] = 1;
}

/* Starts the film EffectMovie_Request asked for, once. D_00320A42 holds the film's state: 1 asked for, 2 started.
   Runs every frame of play (Game_UpdateFrame); it acts only on the frame after a request.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void EffectMovie_StartRequested(void) {
    if (D_00320A42[0] == 1) {
        load_effect_movie(D_00320A44[0]);
        D_00320A42[0] = 2;
    }
}

void draw_message_screen(void);

/* Draws one frame of the message screen: gets the frame's drawing started, runs the frame's drawing jobs, then
   draws the black bars at the top and bottom of the screen and the fade.
   Runs every frame while a message screen is up (MessageScreen_Start sets it to run); you see the bars and the
   screen fading in or out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_message_screen(void) {
    begin_render_pass_once();
    DrawCb_RunFrame();
    Backdrop_DrawBarsAndFade();
}

/* Starts the message screen: clears the per-frame drawing jobs, sets draw_message_screen to run each frame, and
   starts the queue of messages to show.
   Runs when the game shows a message phase (GamePhase_PlayMessage) and before an online wait
   (GamePhase_BeforeOnlineWait).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void MessageScreen_Start(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* Does the same three steps as MessageScreen_Start; the game keeps a second copy with the same code.
   Runs when the next message of a scene comes up on screen (Msg_ShowNext, Msg_BeginNext).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void MessageScreen_StartForMessage(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* Gives out: the point p moved s game units along the direction dir.
   The game uses it in the collision tests and to place effect pictures.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out) {
    f32 d[4];

    flvecCopy(d, dir);
    flvecNormalize(d);
    out[0] = p[0] + d[0] * s;
    out[1] = p[1] + d[1] * s;
    out[2] = p[2] + d[2] * s;
}


/* Answers the sine of a game angle (0x10000 is a full turn).
   The game uses it everywhere something moves along its heading, for example an enemy hopping forward.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Angle_Sin16(s16 a) {
    return flSin(kAngleToRadians * (u32)(u16)a);
}

/* Answers the cosine of a game angle (0x10000 is a full turn).
   The game uses it everywhere something moves along its heading.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Angle_Cos16(s16 a) {
    return flCos(kAngleToRadians * (u32)(u16)a);
}

/* Gives the point on the straight line through a and b nearest to p.
   The game uses it in hit tests and to build the room camera's zones.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 t;

    t = (a[2] * dz + (a[1] * dy + (a[0] * dx - dx * p[0]) - dy * p[1]) - dz * p[2]) /
        (-(dx * dx) - dy * dy - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dy * t;
    out[2] = a[2] + dz * t;
}

/* Gives the point on the straight line through a and b nearest to p, across the floor only (x, z pairs).
   Called by Polygon_IsPointInsideOrNear, for the zones on the floor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void find_nearest_point_on_line(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dz = b[1] - a[1];
    f32 t;

    t = (a[1] * dz + (a[0] * dx - dx * p[0]) - dz * p[1]) / (-(dx * dx) - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dz * t;
}

void PointToPoint(f32 *out, const f32 *a, const f32 *b);

/* Answers 1 when the stretch of line from a to b passes within r (game units) of p, 0 when not. Its one caller
   (Coll_NearestTriangleHitWithRadius) also passes a fifth value (the place of a point), which it does not use.
   The game uses it in the collision tests and to find which side of a zone's box the player faces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Segment_IsNearPoint(f32 r, const f32 *a, const f32 *b, const f32 *p, f32 *unused) {
    f32 u[4];
    f32 w[4];
    f32 q[4];

    /* The line's nearest point to p; too far from p: no. */
    find_nearest_point_on_line_3d(a, b, p, q);
    if (flvecCalcDistance(q, p) > r) {
        return 0;
    }
    /* That point lies between a and b: yes. */
    PointToPoint(u, a, q);
    PointToPoint(w, b, q);
    if (flvecInnerProduct(u, w) < 0.0f) {
        return 1;
    }
    /* Else yes only when one of the ends is near p. */
    if (flvecCalcDistance(a, p) < r) {
        return 1;
    }
    return flvecCalcDistance(b, p) < r;
}

/* Moves b along the line towards a until neither its x nor its z is below 0, then sets any still below 0 to 0.
   The game uses it when it sweeps a character's movement against the walls.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void pull_point_into_positive_xz(const f32 *a, f32 *b) {
    f32 t;
    f32 d;
    f32 u;

    if (b[0] < 0.0f || b[2] < 0.0f) {
        /* How far along towards a b must go for x, and for z; the larger wins. */
        t = 0.0f;
        if (b[0] < t) {
            d = a[0] - b[0];
            if (d != 0.0f) {
                t = flAbs(b[0] / d);
            }
        }
        if (b[2] < 0.0f) {
            d = a[2] - b[2];
            if (d != 0.0f) {
                u = flAbs(b[2] / d);
                if (t < u) {
                    t = u;
                }
            }
        }
        /* Move b that far, then clip anything still below 0. */
        b[0] = b[0] + t * (a[0] - b[0]);
        b[1] = b[1] + t * (a[1] - b[1]);
        b[2] = b[2] + t * (a[2] - b[2]);
        if (b[0] < 0.0f) {
            b[0] = 0.0f;
        }
        if (b[2] < 0.0f) {
            b[2] = 0.0f;
        }
    }
}

/* Makes a matrix that turns a model to face from `to` towards `from`: its y axis is `up`, its z axis points from to
   towards from, and its x axis is at right angles to both.
   The game uses it while it finds the floor under a character (Coll_FindFloor).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m) {
    f32 z[4];
    f32 x[4];

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 0.0f;
    /* The z axis: from `to` to `from`, made 1 long. */
    z[0] = from[0] - to[0];
    z[1] = from[1] - to[1];
    z[2] = from[2] - to[2];
    flvecNormalize(z);
    m[4] = up[0];
    m[5] = up[1];
    m[6] = up[2];
    m[8] = z[0];
    m[9] = z[1];
    m[10] = z[2];
    /* The x axis: at right angles to z and up. */
    flvecOuterProduct(x, z, up);
    m[0] = x[0];
    m[1] = x[1];
    m[2] = x[2];
}

void bezier_point_xz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void sub_xz(f32 *out, const f32 *a, const f32 *b);

/* Eases from a to b: answers the value at t (0 to 1) along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2. k 0
   gives a straight line; above 0 it rises fast first and slows near b, below 0 the other way round.
   The game uses it for the camera moves of message scenes (MsgCam_UpdateKeys).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k) {
    f32 p0[2];
    f32 p1[2];
    f32 p2[2];
    f32 out[2];

    k = (1.0f + k) / 2.0f;
    p0[0] = p0[1] = 0.0f;
    p1[0] = 1.0f - k;
    p1[1] = k;
    p2[0] = p2[1] = 1.0f;
    bezier_point_xz(t, p0, p1, p2, out);
    return a + out[1] * (b - a);
}

/* Gives the point at t (0 to 1) on the smooth curve from a to c that bends towards b (a quadratic Bezier curve).
   The game uses it for smooth camera and light paths.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 d[4];
    f32 p[4];
    f32 q[4];

    PointToPoint(d, b, a);
    p[0] = a[0] + d[0] * t;
    p[1] = a[1] + d[1] * t;
    p[2] = a[2] + d[2] * t;
    PointToPoint(d, c, b);
    q[0] = b[0] + d[0] * t;
    q[1] = b[1] + d[1] * t;
    q[2] = b[2] + d[2] * t;
    PointToPoint(d, q, p);
    out[0] = p[0] + d[0] * t;
    out[1] = p[1] + d[1] * t;
    out[2] = p[2] + d[2] * t;
}

/* The same as bezier_point_xyz, with two numbers a point (x, z across the floor) in place of three.
   Called only by Math_EaseBetween.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void bezier_point_xz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 d[2];
    f32 p[2];
    f32 q[2];

    sub_xz(d, b, a);
    p[0] = a[0] + d[0] * t;
    p[1] = a[1] + d[1] * t;
    sub_xz(d, c, b);
    q[0] = b[0] + d[0] * t;
    q[1] = b[1] + d[1] * t;
    sub_xz(d, q, p);
    out[0] = p[0] + d[0] * t;
    out[1] = p[1] + d[1] * t;
}

/* Gives out = a - b (all three parts).
   The game uses it all over the collision code and turning steps.
   Name: worked out from what it does.
   match: the sum runs on the PlayStation 2's maths unit (VU0, which works on four numbers at once). C has no
   words for that unit, so the steps are written as machine steps (asm).
   Games: Both games.
   Versions: Japanese. */
void PointToPoint(f32 *out, const f32 *a, const f32 *b) {
    f32 vb[4];
    f32 va[4];
    f32 *pb = vb;
    f32 *pa = va;

    *(Vec3 *)pb = *(Vec3 *)b;
    *(Vec3 *)pa = *(Vec3 *)a;
    asm volatile {
        lqc2 vf4, 0(pb)
        lqc2 vf5, 0(pa)
        vsub.xyz vf6, vf5, vf4
        sqc2 vf6, 0(pb)
    }
    *(Vec3 *)out = *(Vec3 *)vb;
}

void sub_xz(f32 *out, const f32 *a, const f32 *b);
/* Gives out = a - b (x and z only).
   The game uses it in the floor and zone tests.
   Name: worked out from what it does.
   match: written as machine steps for the PlayStation 2's maths unit, as PointToPoint is.
   Games: Both games.
   Versions: Japanese. */
void sub_xz(f32 *out, const f32 *a, const f32 *b) {
    f32 vb[4];
    f32 va[4];
    f32 *pb = vb;
    f32 *pa = va;

    *(Vec3 *)pb = *(Vec3 *)b;
    *(Vec3 *)pa = *(Vec3 *)a;
    asm {
        lqc2 vf4, 0(pb)
        lqc2 vf5, 0(pa)
        vsub.xy vf6, vf5, vf4
        sqc2 vf6, 0(pb)
    }
    out[0] = vb[0];
    out[1] = vb[1];
}

/* Gives out = a + b.
   The game uses it all over, wherever a position moves.
   Name: worked out from what it does.
   match: written as machine steps for the PlayStation 2's maths unit, as PointToPoint is.
   Games: Both games.
   Versions: Japanese. */
void Vec3_Add(f32 *out, const f32 *a, const f32 *b) {
    f32 va[4];
    f32 vb[4];
    f32 *pa = va;
    f32 *pb = vb;

    *(Vec3 *)pa = *(Vec3 *)a;
    *(Vec3 *)pb = *(Vec3 *)b;
    asm volatile {
        lqc2 vf4, 0(pa)
        lqc2 vf5, 0(pb)
        vadd.xyz vf6, vf4, vf5
        sqc2 vf6, 0(pa)
    }
    *(Vec3 *)out = *(Vec3 *)va;
}

/* Gives out = a - b.
   The game uses it all over, to measure from one point to another.
   Name: worked out from what it does.
   match: written as machine steps for the PlayStation 2's maths unit, as PointToPoint is.
   Games: Both games.
   Versions: Japanese. */
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b) {
    f32 va[4];
    f32 vb[4];
    f32 *pa = va;
    f32 *pb = vb;

    *(Vec3 *)pa = *(Vec3 *)a;
    *(Vec3 *)pb = *(Vec3 *)b;
    asm volatile {
        lqc2 vf4, 0(pa)
        lqc2 vf5, 0(pb)
        vsub.xyz vf6, vf4, vf5
        sqc2 vf6, 0(pa)
    }
    *(Vec3 *)out = *(Vec3 *)va;
}

/* Gives out = v times s.
   The game uses it all over, for example to start a slide.
   Name: worked out from what it does.
   match: written as machine steps for the PlayStation 2's maths unit, as PointToPoint is.
   Games: Both games.
   Versions: Japanese. */
void Vec3_Scale(f32 *out, const f32 *v, f32 s) {
    f32 vv[4];
    f32 *pv = vv;

    *(Vec3 *)pv = *(Vec3 *)v;
    asm volatile {
        mfc1 t0, s
        qmtc2.ni t0, vf4
        lqc2 vf5, 0(pv)
        vmulx.xyz vf6, vf5, vf4x
        sqc2 vf6, 0(pv)
    }
    *(Vec3 *)out = *(Vec3 *)vv;
}

/* Point-in-polygon tests in the x-z plane (points are (x, z) pairs). */

/* Answers twice the area of the triangle a, b, c, with a sign for which way round its points go.
   Called by the point-in-triangle tests.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 get_triangle_area_x2(const f32 *a, const f32 *b, const f32 *c) {
    return (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
}

/* Answers whether p is in the triangle a, b, c: 1 when it is and the triangle's points go clockwise, 2 when it is and
   they go the other way, 0 when not (or the triangle is flat).
   The game uses it to keep moths out of walls and to find the floor.
   Name: from Monster Hunter 1's symbols (the same code sits in that game at 0x00120A00).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00120A00
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p) {
    f32 t = get_triangle_area_x2(a, b, c);

    if (t == 0.0f) {
        return 0;
    }
    if (t < 0.0f) {
        if (get_triangle_area_x2(a, b, p) > 0.0f) {
            return 0;
        }
        if (get_triangle_area_x2(b, c, p) > 0.0f) {
            return 0;
        }
        return get_triangle_area_x2(c, a, p) > 0.0f ? 0 : 1;
    }
    if (get_triangle_area_x2(a, b, p) < 0.0f) {
        return 0;
    }
    if (get_triangle_area_x2(b, c, p) < 0.0f) {
        return 0;
    }
    if (get_triangle_area_x2(c, a, p) < 0.0f) {
        return 0;
    }
    return 2;
}

/* Answers 1 when p is inside the n-sided polygon poly, 0 when not. It cuts the polygon into triangles fanning out from
   its first point and counts the ones p is in, by their winding against the polygon's.
   The game uses it to find the floor under a character (Coll_FindFloor).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n) {
    s32 area = 0;
    s32 i;
    s8 score;
    s32 clockwise;
    s32 j;
    u8 side;

    /* Which way round the polygon goes: the sign of its area. */
    for (i = 0; i < n - 2; i++) {
        area += (s32)get_triangle_area_x2(poly[i], poly[i + 1], poly[i + 2]);
    }
    clockwise = area <= 0;
    score = 0;
    /* Each triangle p is in counts 1 when it winds the same way, -1 when not; more than 0 is inside. */
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        side = NormalClipCheckF3(poly[0], poly[j], poly[j + 1], p);
        if (side != 0) {
            if (clockwise) {
                if (side == 1) {
                    score++;
                } else {
                    score--;
                }
            } else {
                if (side == 2) {
                    score++;
                } else {
                    score--;
                }
            }
        }
    }
    return score > 0;
}

/* Point-in-polygon tests on x-z integer points (a zone's corners). */

/* Answers which side of the line a to b the point c is on: above 0 when it is to the left, below 0 to the right, 0 on
   the line. (It multiplies the two sides' across-and-along distances; the sign gives the side.)
   Called by the zone tests.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 get_turn_side(const s32 *a, const s32 *b, const s32 *c) {
    s32 az = a[1];
    s32 ax = a[0];
    s32 bz = b[1];
    s32 bx = b[0];
    s32 cx = c[0];
    s32 cz = c[1];

    return (bx - ax) * (cz - az) - (cx - ax) * (bz - az);
}

/* Answers whether p is in the triangle a, b, c: 1 inside a clockwise one, 2 inside an anticlockwise one, 0 not (or the
   triangle is flat). Whole numbers (a zone's corners).
   Called by Polygon_ContainsPointInt.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 test_point_in_triangle(const s32 *a, const s32 *b, const s32 *c, const s32 *p) {
    s32 s = get_turn_side(a, b, c);

    if (s == 0) {
        return 0;
    }
    if (s < 0) {
        if (get_turn_side(a, b, p) > 0) {
            return 0;
        }
        if (get_turn_side(b, c, p) > 0) {
            return 0;
        }
        if (get_turn_side(c, a, p) > 0) {
            return 0;
        }
        return 1;
    }
    if (get_turn_side(a, b, p) < 0) {
        return 0;
    }
    if (get_turn_side(b, c, p) < 0) {
        return 0;
    }
    if (get_turn_side(c, a, p) < 0) {
        return 0;
    }
    return 2;
}

/* Answers 1 when p is inside the polygon of n points pts (whole x, z numbers: a zone's corners), 0 when not. It cuts
   the polygon into triangles fanning out from its first point and counts the ones p is in, by their winding against the
   polygon's.
   The game uses it for the room's zones: the floor switches, a zone's triggers, whether you stand in one.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n) {
    s32 j = 0;
    s32 i;
    s8 score;
    s32 clockwise;
    s32 side;

    for (i = 0; i < n - 2; i++) {
        j += get_turn_side(pts[i], pts[i + 1], pts[i + 2]);
    }
    clockwise = j <= 0;
    score = 0;
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        side = (u8)test_point_in_triangle(pts[0], pts[j], pts[j + 1], p);
        if (side) {
            if (clockwise) {
                if (side == 1) {
                    score++;
                } else {
                    score--;
                }
            } else if (side == 2) {
                score++;
            } else {
                score--;
            }
        }
    }
    return score > 0;
}

s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n);
/* Answers the number at place i of the list p, less v.
   Called by Polygon_IsPointInsideOrNear.
   Name: worked out from what it does.
   Code note: written as a small helper so the two numbers are read in the original's order.
   Games: Both games.
   Versions: Japanese. */
static inline f32 coord_minus(f32 *p, s32 i, f32 v) {
    return p[i] - v;
}

/* Answers 1 when p is inside the polygon pts or within r (game units) of one of its four sides, 0 when not.
   The game uses it for a zone's triggers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n) {
    f32 pf[2];
    f32 a[2];
    f32 b[2];
    f32 c[2];
    f32 u[2];
    f32 w[2];
    s32 i;
#ifdef VERSION_F2_PAL     /* match: pz and az after i, and dz before dx, set the registers. */
    f32 *pz;
    f32 *az;
    f32 dx;
    f32 dz;
#endif

    /* Inside: yes. */
    if (Polygon_ContainsPointInt(pts, p, n) == 1) {
        return 1;
    }
    r = r * r;
    pf[0] = p[0];
#ifdef VERSION_F2_PAL
    pz = &pf[1];
    *pz = p[1];
#else
    pf[1] = p[1];
#endif
    /* Each of the four sides: the point on it nearest p. */
    for (i = 0; i < 4; i++) {
#ifdef VERSION_F2_PAL
        az = &a[1];
        a[0] = pts[i][0];
        *az = pts[i][1];
#else
        a[0] = pts[i][0];
        a[1] = pts[i][1];
#endif
        b[0] = pts[(i + 1) & 3][0];
        b[1] = pts[(i + 1) & 3][1];
        find_nearest_point_on_line(a, b, pf, c);
#ifdef VERSION_F2_PAL
        dz = c[1] - *pz;
        dx = c[0] - pf[0];
        if (dx * dx + dz * dz <= r) {
#else
        if (coord_minus(c, 0, pf[0]) * coord_minus(c, 0, pf[0])
                + coord_minus(c, 1, pf[1]) * coord_minus(c, 1, pf[1]) <= r) {
#endif
            sub_xz(u, a, c);
            sub_xz(w, b, c);
            /* Near the side and between its ends, or near one of its ends: yes. */
            if (u[0] * w[0] + u[1] * w[1] < 0.0f) {
                return 1;
            }
#ifdef VERSION_F2_PAL
            dz = *pz - *az;
            dx = pf[0] - a[0];
            if (dx * dx + dz * dz < r) {
#else
            if (coord_minus(pf, 0, a[0]) * coord_minus(pf, 0, a[0])
                    + coord_minus(pf, 1, a[1]) * coord_minus(pf, 1, a[1]) < r) {
#endif
                return 1;
            }
#ifdef VERSION_F2_PAL
            dz = *pz - b[1];
            dx = pf[0] - b[0];
            if (dx * dx + dz * dz < r) {
#else
            if (coord_minus(pf, 0, b[0]) * coord_minus(pf, 0, b[0])
                    + coord_minus(pf, 1, b[1]) * coord_minus(pf, 1, b[1]) < r) {
#endif
                return 1;
            }
        }
    }
    return 0;
}

/* Answers how far to turn each frame to go from heading from to heading to in n frames (30 a second), the short way
   round (0x10000 is a full turn).
   Runs when a character starts a timed turn to a new heading (Char_GetTurnStepTo); you see the character turn evenly.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Angle_GetTurnStep(u16 from, u16 to, s16 n) {
    return (s16)(to - from) / n;
}

void PointToPoint(f32 *out, const f32 *a, const f32 *b);

/* Gives the direction straight out of the triangle b, a, p, 1 long, into out; answers 0 when the triangle is flat.
   The game uses it for the room camera's zones (RoomCam_IsPlayerInside).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001208D0
s32 UnitNormalVectorCCW(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, b);
    PointToPoint(w, p, b);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* Gives the direction straight out of the triangle a, b, c, 1 long, into out; answers 0 when the triangle is flat.
   The game uses it to keep moths out of walls.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, c);
    PointToPoint(w, b, c);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* Answers x with its fraction dropped (towards 0).
   The game uses it when it draws effect pictures and turns room models.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 truncate_float(f32 x) {
    return (s32)x;
}

void Movie_UseTexture(void);

/* Answers the heading a matrix turns things to: the angle between the x axis and where the matrix turns it (0x10000 is
   a full turn).
   The game uses it when it draws models and shiny surfaces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 get_matrix_yaw(const f32 *m) {
    f32 out[3];
    f32 axis[3];
    f32 c;
    f32 one;

    axis[0] = 1.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    flvecApplyMat33(out, axis, m);
    flvecNormalize(out);
    flvecNormalize(axis);
    one = 1.0f;
    c = one * flvecInnerProduct(out, axis);
    return flConvertRtoS(flArcTan2(sqrt_abs(one - c * c), c));
}

/* Passes on to Movie_UseTexture, which makes the film's current picture (kept in D_00320A34) the picture the next
   shapes are drawn with.
   Called when a picture is drawn with a film on it (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Geom_UseMovieTexture(void) {
    Movie_UseTexture();
}

s32 Camera_IsPointOnScreen(const f32 *pos);
#pragma push
#pragma opt_propagation off
/* match: these settings make the rebuilt code the same as the original; with the usual ones it differs. */
#pragma optimization_level 4
/* Answers 1 when the point pos shows on the screen (640 by 448 dots, and not behind the camera or too far), 0 when not.
   The game uses it to skip effects that are off the screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Camera_IsPointOnScreen(const f32 *pos) {
    Mat44 m;
    f32 v[4];

    /* Project the point onto the screen with the camera's view. */
    flmatInit(&m);
    flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
    flvecrRotTransPers(v, pos);
    /* Off the screen's sides, top or bottom, or out of the depth range: no. */
    if (v[0] < 0.0f || v[0] > 640.0f) {
        return 0;
    }
    if (v[1] < 0.0f || v[1] > 448.0f) {
        return 0;
    }
    if (v[2] < 0.0f || v[2] > 1.0f) {
        return 0;
    }
    return 1;
}
#pragma pop
