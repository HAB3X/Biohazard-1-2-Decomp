// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > effects > effect_hit_on_random_body_part.c */
/* The effect that shows a hit on a character or an enemy. */

#include "common.h"
#include "ver.h"
#include "enums/actor_type.h"
#include "effect_hit_on_random_body_part_decls.h"

/* Shows a hit: its effect at one of four bones picked by the hit's motion, turned to who did it.
   Runs when Actor_StepHitThenDie, Char_DieFromAttackA, Char_DieFromAttackB and 15 more call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_HitOnRandomBodyPart(DrawObjFull *o) {
    Mat44 **bones;
    Vec3 pos;
    Vec3 way;
    Vec3 off;
    Vec3 local;
    Mat44 m;
    DrawObjFull *by;
    s32 n;
    s32 kind;

    if (o->hitKind == 10) {
#ifdef VERSION_F2
        Effect_SpawnShockSparks((ActorF2 *)o, NULL);
#else
        Effect_SpawnSmokeCloudOnChar(o);
#endif
        return;
    }
    n = random_number(1) & 3;
    bones = ((HitModel *)o->model)->bones;
    m = *bones[VER(D_006E77F0, D_00728F80)[o->hitMotion][n].bone];
    pos.x = m.m[3][0];
    pos.y = m.m[3][1];
    pos.z = m.m[3][2];
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = VER(D_006E77F0, D_00728F80)[o->hitMotion][n].z;
    if (o->hitterOwnerIndex != 0xFF) {
        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
    } else {
        by = Char_Get(o->hitterType, o->hitterIndex);
    }
    if (by != NULL) {
        way.x = by->pos[0] - o->pos[0];
        way.y = by->pos[1] - o->pos[1];
        way.z = by->pos[2] - o->pos[2];
        flvecNormalize(&way);
        flmatInit(&m);
        flmatSetXYZ33(&m, ((f32 *)&way)[0], ((f32 *)&way)[1], ((f32 *)&way)[2]);
        flvecApplyMat33(&off, &local, &m);
        pos.x += off.x;
        pos.y += off.y;
        pos.z += off.z;
        switch (by->type) {
        case ACTOR_TYPE_PLAYER:
            kind = o->hitKind;
            switch (kind) {
            case 9:
            case 3:
                Effect_SpawnContactByKind(NULL, &m, &pos, 3);
                return;
#ifdef VERSION_F2
            case 1:
            case 6:
            case 12:
            case 13:
                Effect_SpawnContactByKind(o, &m, &pos, (u8)kind);
                return;
#else
            case 1:
                Effect_SpawnContactByKind(NULL, &m, &pos, 1);
                return;
            case 6:
                Effect_SpawnContactByKind(o, &m, &pos, 6);
                return;
#endif
            default:
                break;
            }
            break;
        default:
            if (o->hitKind != 0) {
                Effect_SpawnContactByKind(o, &m, &pos, o->hitKind);
                if (o->hitKind == 1) {
                    VER(spawn_surface_effect1e, Effect_SpawnTintedAtSurface)(o, &pos.x);
                }
            }
            return;
        }
    }
}
