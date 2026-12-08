/* GAME.BIN (File 1 only): functions finished from earlier near-miss drafts. */
#include "common.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"

extern Vec3 D_006FB678;
extern u16 D_0048AFEC[];
f32 Char_GetDistance(Thing *o, f32 *pos);

/* Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear. */
s32 test_near_script_position(Thing *t) {
    Vec3 p = D_006FB678;

    if (100.0f > Char_GetDistance(t, (f32 *)&p) || !(D_0048AFEC[0] & 8)) {   /* match: this spelling of the compare */
        return 1;
    }
    return 0;
}

/* Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts
   when asked and evaluates the parts' scalar tracks until its lifetime (counted down by two) runs out. */
void flmatInit(f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
void func_00620530(Obj250L *e);
s8 evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(Obj250L *e, void *part, s16 id, s16 arg);

/* The table of an effect's parts: their ids and the parts themselves. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTable;

void tick_follow_effect(Obj250L *e) {
    Mat44 m;
    PartTable *pt;
    s32 i;

    if (e->unk8[0] == 0) {
        e->unk8[0] = 1;
        e->unk1 = 1;
    }
    if (e->unk23C & 1) {
        e->unk50 = *(Mat44 *)e->target;
        if (e->unk23C & 8) {
            flmatInit((f32 *)&m);
            func_00340310(FIELD(e, s16, 0x90), e->unk92, FIELD(e, s16, 0x94), (f32 *)&m);
            flmatMul33_2((f32 *)&e->unk50, (f32 *)&m);
        }
        flvecApplyMat33(e->ofs, (f32 *)((u8 *)e + 0xD8), (f32 *)&e->unk50);
    }
    if (e->unkE < 0 && (e->unk23C & 2)) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    pt = (PartTable *)e->partIds;
    if (e->unkE < 0) {
        if (!(e->unk23C & 4)) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            s32 id = pt->ids[i];   /* match: an int local keeps the argument loads in the original's order */

            e->unkF4[i] = evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(e, pt->parts[i], id, e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
    }
}
