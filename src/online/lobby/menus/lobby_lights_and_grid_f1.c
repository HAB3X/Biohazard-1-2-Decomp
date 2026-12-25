// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > menus > lobby_lights_and_grid_f1.c */
/* NETWK.BIN, File 1: three helpers of the 3D lobby's avatars, built with compiler 3.0b38 at -O3 (the rest of the
   lobby's front end uses 3.0b52). LobbyLights_PickTwo lights an avatar with the two strongest of the scene's eight
   lights where it stands (a smaller copy of the game's select_top_two_eligible_lights). AvatarGrid_SlideStep keeps a
   walking avatar inside the scene's fifty-unit grid; func_00549C10 is a light's strength at a point.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/render_state.h"
#include "capcom/types_4.h"
#include "object.h"
#include "capcom/sk_g.h"
#include "netwk_personal.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "model.h"
#include "options.h"
#include "netwk_widget.h"
#include "netwk_cnfwork.h"
#include "netwk_ver.h"
#include "vu0.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "actor_motion_step.h"
#include "online_connection_decls.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "shared_decls.h"
#include "shared_types.h"
#include "capcom/lobby_f.h"
#include "cri/string_2.h"
#include "src/engine/memory_cards/save_work.h"
#include "lobby_lights_and_grid_f1_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "enemy_splash.h"
#include "online_front_end_small_externs.h"
#include "capcom/common_9.h"
#include "capcom/cnet_login.h"
#include "scene.h"
#include "clearbytes.h"

/* Answers how strongly light l shines at point p. Past the light's reach (the 13th number of the light, in game units)
   it is 0. Nearer, the light is full at its centre and fades smoothly to nothing at the edge of its reach (the cosine
   of a quarter turn times the share of the reach), times the light's brightest colour part (red, green or blue).
   Answers -1 when the light or the point is missing. It is the same code as the game's
   evaluate_cosine_radial_light_weight, at another address. LobbyLights_PickTwo asks it for each light, every frame
   for each lobby figure drawn.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
f32 func_00549C10(f32 *l, f32 *p) {
    f32 r = 0.0f;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    if (l[12] == 0.0f) {
        return r;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d <= l[12]) {
        r = flCos(D_00239CDC * (d / l[12]));
        m = l[0];
        if (m < l[1]) {
            m = l[1];
        }
        if (m < l[2]) {
            m = l[2];
        }
        r *= m;
    }
    return r;
}

/* Lights a lobby figure standing at p: of the lobby's eight lights, the two that shine strongest on that spot light
   the figure (they become the drawing code's lights 2 and 3), each colour scaled to its strength there; when fewer
   than two lights reach it, the missing one is sent as all zeros (no light). Runs every frame
   for each avatar drawn in the 3D lobby.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyLights_PickTwo(u8 *p, u32 pool) {
    f32 best[2];
    Light lights[2];
    LobbyLight *l;
    f32 *c;
    f32 v;
    f32 m;
    s8 i;
    s32 n;
    s8 k;
    s8 idx[2];

    ClearBytes(best, 8);
    /* Code note: both picks start at "none" by copying a two-byte pair in one go, as the original does. */
    *(LightPickNone *)idx = D_0023B588;
    if (p == NULL) {
        return;
    }
    /* The two strongest lights in use, strongest first. */
    for (i = 0; i < 8; i++) {
        l = &((LobbyLight *)pool)[i];
        if (l->used == 0 || l->range <= 0.0f) {
            continue;
        }
        v = func_00549C10(l->color, (f32 *)p);
        if (!(v <= best[0])) {
            best[1] = best[0];
            best[0] = v;
            idx[1] = idx[0];
            idx[0] = i;
        } else if (!(v <= best[1])) {
            best[1] = v;
            idx[1] = i;
        }
    }
    /* Each picked light, scaled to its strength here, then hand both to the renderer. */
    for (i = 0; i < 2; i++) {
        n = i;
        memset(&lights[n], 0, sizeof(Light));
        k = idx[n];
        if (k >= 0) {
            c = ((LobbyLight *)pool)[k].color;
            m = c[0];
            if (m < c[1]) {
                m = c[1];
            }
            if (m < c[2]) {
                m = c[2];
            }
            best[n] = best[n] / m;
            lights[n].w[9] = c[4] * best[n];
            lights[n].w[10] = c[5] * best[n];
            lights[n].w[11] = c[6] * best[n];
            lights[n].w[1] = c[0] * best[n];
            lights[n].w[2] = c[1] * best[n];
            lights[n].w[3] = c[2] * best[n];
            *(Vec3 *)&lights[n].w[16] = *(Vec3 *)&c[8];
            lights[n].w[20] = c[11];
        }
    }
    flSetRenderState(RS_LIGHT(1), (u32)&lights[0]);
    flSetRenderState(RS_LIGHT(2), (u32)&lights[1]);
}

/* Where a lobby figure that wants to step from prev to want ends up on the lobby's grid g (cells 50 game units square,
   each open or blocked). When the step is clear it lands on want. When it meets a blocked cell, the figure does not
   walk through: the step is followed one cell edge at a time (four at most), and at the blocked edge the figure slides
   along it instead, as a person brushing along a wall. Runs every frame while a figure walks in the 3D lobby.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AvatarGrid_SlideStep(f32 *want, f32 *prev, f32 *out, s32 grid) {
    NetGridMap *g = (NetGridMap *)grid;
    Vec3 dir;
    Vec3 pos;
    Vec3 next;
    s32 cell[2];
    s32 start[2];
    f32 dx;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 maxX;
    f32 maxZ;
    s8 i = 0;
    s8 r;
    f32 d;

    D_0023C048 = 0;
    /* No grid, no move, already in a blocked cell or the target clear: take want as it is. */
    if (g->w == 0 || g->h == 0) {
        *(Vec3 *)out = *(Vec3 *)want;
        return;
    }
    PointToPoint((f32 *)&dir, want, prev);
    dir.y = 0.0f;
    if (flvecCalcLength(&dir) == 0.0f) {
        *(Vec3 *)out = *(Vec3 *)want;
        return;
    }
    if (AvatarGrid_CheckPosition(cell, prev, g) != 0) {
        *(Vec3 *)out = *(Vec3 *)want;
        return;
    }
    if (AvatarGrid_CheckPosition(start, want, g) == 0) {
        *(Vec3 *)out = *(Vec3 *)want;
        return;
    }
    flvecNormalize(&dir);
    *(Vec3 *)&next = *(Vec3 *)prev;
    *(Vec3 *)&pos = *(Vec3 *)&next;
    maxX = g->x + 50.0f * g->w;
    maxZ = g->z + 50.0f * g->h;
    /* Walk edge by edge: find the next cell edge on the way (or the grid's edge from outside). */
    do {
        r = xz_to_grid_coords(cell, (f32 *)&pos, g);
        if (r > 0) {
            if (start[0] == cell[0] && start[1] == cell[1]) {
                pos = *(Vec3 *)want;
                break;
            }
            dx = dz = 0.0f;
            if (dir.x > 0.0f) {
                dx = g->x + 50.0f * (cell[0] + 1);
            } else if (dir.x < 0.0f) {
                dx = g->x + 50.0f * cell[0];
            }
            if (dir.z > 0.0f) {
                dz = g->z + 50.0f * (cell[1] + 1);
            } else if (dir.z < 0.0f) {
                dz = g->z + 50.0f * cell[1];
            }
        } else if (r == 0) {
            dx = dz = 0.0f;
            if (dir.x > 0.0f && pos.x < g->x) {
                dx = g->x;
            } else if (dir.x < 0.0f && pos.x > maxX) {
                dx = maxX;
            }
            if (dir.z > 0.0f && pos.z < g->z) {
                dz = g->z;
            } else if (dir.z < 0.0f && pos.z > maxZ) {
                dz = maxZ;
            }
        }
        if (dx == 0.0f && dz == 0.0f) {
            break;
        }
        if (dx != 0.0f) {
            dx += dir.x - pos.x;
        }
        if (dz != 0.0f) {
            dz += dir.z - pos.z;
        }
        tx = tz = 1000.0f;
        if (dx != 0.0f && dir.x != 0.0f) {
            tx = dx / dir.x;
        }
        if (dz != 0.0f && dir.z != 0.0f) {
            tz = dz / dir.z;
        }
        /* An x edge comes first: cross it; if the cell beyond is blocked, slide along the wall in z and stop. */
        if (flAbs(tx) < flAbs(tz)) {
            next.x = pos.x + dx;
            next.z = pos.z + dir.z * tx;
            if (AvatarGrid_CheckPosition(cell, (f32 *)&next, g) != 0) {
                next.x = pos.x + dx - 2.0f * dir.x;
                next.z = want[2];
                if (AvatarGrid_CheckPosition(cell, (f32 *)&next, g) != 0) {
                    pos.x = next.x;
                    d = dir.z;
                    pos.z = g->z + 50.0f * cell[1] - d;
                    if (d < 0.0f) {
                        pos.z += 50.0f;
                    }
                } else {
                    pos.x = next.x;
                    pos.z = want[2];
                }
                break;
            }
            pos = next;
        } else {
            /* A z edge comes first: the same, sliding in x. */
            next.x = pos.x + dir.x * tz;
            next.z = pos.z + dz;
            if (AvatarGrid_CheckPosition(cell, (f32 *)&next, g) != 0) {
                next.z = pos.z + dz - 2.0f * dir.z;
                next.x = want[0];
                if (AvatarGrid_CheckPosition(cell, (f32 *)&next, g) != 0) {
                    pos.z = next.z;
                    pos.x = g->x + 50.0f * cell[0] - dir.x;
                    if (dir.x < 0.0f) {
                        pos.x += 50.0f;
                    }
                } else {
                    pos.z = next.z;
                    pos.x = want[0];
                }
                break;
            }
            pos = next;
        }
    } while (++i <= 3);
    *(Vec3 *)out = pos;
}

