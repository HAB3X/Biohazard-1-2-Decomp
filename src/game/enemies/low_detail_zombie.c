// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > enemies > low_detail_zombie.c */
/* Far-off crowds: drawing the swaying flat figures (enemy type 17) and the simple walking zombies (enemy type 37).

   Games: Both games.
   Versions: Japanese. */

#include "low_detail_zombie.h"

/* Draws every swaying figure of one crowd.

   What the player sees: the far-off crowd of zombies, each a flat figure shifted a little sideways by its sway.
   When the game runs it: each frame the crowd enemy (type 17) is drawn (Actor_DrawByKind, File 2's
   Actor_DrawByKindF2).
   In: t, the crowd enemy; unused; anim is not read. Out: nothing.
   Name: worked out from what it does.
   The drawing settings below are Capcom's render states (flSetRenderState numbers): 0x67 FLRENDER_FADECOLOR (the
   colour the model fades to), 0x5A FLRENDER_LIGHT0 (the first light), 0x3A and on FLRENDER_MATERIAL0 and on (the
   model's materials: its surface colours and textures), 0x19 FLRENDER_UVSCRMATRIX (how its texture slides), 0x1A
   FLRENDER_WORLD0 (where it is drawn) and 0x5E FLRENDER_ALPHABLENDMODE (how see-through parts mix).

   Games: Both games.
   Versions: Japanese. */
void CrowdProp_DrawSwayGroup(struct Enemy *t, u16 unused, void *anim) {
    Vec3 dir;
    Mat44 m;
    Light l;
    LowZombieQuad col = D_006E49C0; /* the crowd light's colour (crowd_light.c) */
    Slot1468 *model;
    s32 i;
    CrowdPart *c;
    s32 j;

    /* One fixed light for all of them (its direction D_006E49D0 and colour, crowd_light.c), and the materials of the
       figure's model. */
    dir = D_006E49D0;
    flSetRenderState(0x67, (u32)-1); /* fade colour: every part at full (-1) */
    memcpy(&l.w[13], &dir, sizeof(Vec3));
    memcpy(&l.w[9], &col, 0x10);
    memcpy(&l.w[1], &col, 0x10);
    flSetRenderState(0x5A, (u32)&l);
    model = t->model;
    for (i = 0; i < ((ModelPart *)model->buf)->nmats; i++) {
        flSetRenderState((i + 0x3A) & 0xFF, (u32)&gMaterials[model->ids[((ModelPart *)model->buf)->mats[i]]]);
    }
    /* Each figure of this crowd: draw the model at the figure's place plus its sideways sway. */
    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        c = &gCrowdFigures[j];
        if (c->type == t->unkBA7) { /* only the figures of this crowd's type (unkBA7) */
            flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
            flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
            flSetRenderState(0x19, (u32)&m); /* the texture does not slide */
            flSetRenderState(0x5E, 0x32); /* see-through mixing mode 0x32 */
            flmatInit(&m);
            flmatMakeTrans(&m, c->sway + gCrowdFigurePositions[j].x, gCrowdFigurePositions[j].y,
                           gCrowdFigurePositions[j].z);
            flSetRenderState(0x1A, (u32)&m); /* draw it there */
            flExecuteClay(((ModelPart *)model->buf)->group, 0);
        }
    }
    publish_base_lighting_block(); /* put the room's own lighting back */
}

/* Draws every simple zombie of one crowd.

   What the player sees: far-off zombies that shuffle about, drawn with a six-bone skeleton to save time.
   When the game runs it: each frame the crowd enemy (type 37) is drawn (Actor_DrawByKind, File 2's
   Actor_DrawByKindF2).
   In: t, the crowd enemy; unused; anim is not read. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void LowZombie_DrawCrowd(struct Enemy *t, u16 unused, void *anim) {
    Slot1468 *model;
    LowZombieRec *e;
    FlBone *bone;
    s32 j;
    s32 i;
    s32 n;
    s32 h;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 tx;
    f32 ty;
    f32 tz;
    NodeCurves *nc;
    CurveKey *seg;

    /* Memory for the bone matrices the skin is drawn with (Model_GetSkinWorkArea; 0xFF asks for the shared area). */
    h = Model_GetSkinWorkArea(0xFF);
    flSetRenderState(0x67, (u32)-1); /* fade colour (FLRENDER_FADECOLOR): every part at full */
    /* Its materials (FLRENDER_MATERIAL0, 0x3A, and on): its surface colours and textures. */
    model = t->model;
    for (i = 0; i < ((ModelPart *)model->buf)->nmats; i++) {
        flSetRenderState((i + 0x3A) & 0xFF, (u32)&gMaterials[model->ids[((ModelPart *)model->buf)->mats[i]]]);
    }
    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        e = &gLowZombies[j];
        if (e->type == t->unkBA7) { /* only the zombies of this crowd's type (unkBA7) */
            /* Pose the six bones. Each bone has up to six lists of keys (D_006E4930, crowd_layout_f1.c): its turn
               round three axes and its place along three. Each key is a time and a value; between two keys the
               value is worked out on a straight line, at this zombie's own frame. */
            for (n = 0; n < 6; n++) {
                bone = ((FlBone **)model->blocks)[n];
                rz = 0.0f;
                ry = 0.0f;
                rx = 0.0f;
                nc = &D_006E4930[n];
                tx = bone->local[3][0];
                ty = bone->local[3][1];
                tz = bone->local[3][2];
                if (nc->rx != NULL) {
                    seg = &nc->rx[e->key[n]];
                    rx = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->ry != NULL) {
                    seg = &nc->ry[e->key[n]];
                    ry = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->rz != NULL) {
                    seg = &nc->rz[e->key[n]];
                    rz = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->tx != NULL) {
                    seg = &nc->tx[e->key[n]];
                    tx = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->ty != NULL) {
                    seg = &nc->ty[e->key[n]];
                    ty = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->tz != NULL) {
                    seg = &nc->tz[e->key[n]];
                    tz = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                flmatSetXYZ33(bone->local, rx, ry, rz);
                bone->local[3][0] = tx;
                bone->local[3][1] = ty;
                bone->local[3][2] = tz;
            }
            /* Put the whole figure at this zombie's place and heading, and draw it. */
            Mtx_SetAngles(0, gLowZombieHeadings[j], 0, (Mat44 *)t->mtx);
            t->mtx[12] = gLowZombiePositions[j].x;
            t->mtx[13] = gLowZombiePositions[j].y;
            t->mtx[14] = gLowZombiePositions[j].z;
            /* Join the bones into a pose, hand the bone matrices to the skin drawing (the model's list at unk818 says
               which bone moves which part of the skin), and draw it. */
            Actor_PoseSkeleton(t);
            flSetSkinTransMatrixList((f32 *)h, *(FlBone **)model->blocks);
            flSetMatrixList((s16 *)model->unk818, (f32 *)h);
            flExecuteClay(((ModelPart *)model->buf)->group, 0);
        }
    }
}
