/* BOTH GAMES | include > gamma_hunter_resume_and_turn_decls.h */
#ifndef GAMMA_HUNTER_RESUME_AND_TURN_DECLS_H
#define GAMMA_HUNTER_RESUME_AND_TURN_DECLS_H

#include "ver.h"
#include "common.h"
#include "thing.h"
#include "capcom/motion_2.h"
#include "game_enemies_gamma_hunter_types.h"

/* Its motion's last frame and its fall speed, as the jump step reads them. */
typedef struct {
    u8 pad0[0x1EC];
    f32 endFrame;       /* 0x1EC: its motion's last frame */
    u8 pad1F0[ENM_VER(0xD08, 0xD20) - VER(0x1F0, 0x1F0)];
    f32 fallSpeed;      /* 0xD08 (File 2: 0xD20) */
} GammaJumpView;

extern f32 kTwoPi;

extern Vec4f *D_0023B008[], *D_0023AC28[], *D_0023AB28[], *D_0023AB70[];

extern Vec3 D_006D6300;

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

void GammaHunter_ChooseAction(Thing *t);

#endif
