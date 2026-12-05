#include "common.h"
#include "options.h"
#include "camera.h"
#include "room.h"
#include "object.h"
#include "system.h"

/* SUBMAIN.BIN: setting up the in-game screen. */

extern u32 D_0023BCD4;           /* effects queued this frame (D_0035C8D0) */

void func_003478E0(void) {
    D_0023BCD4 = 0;
}

extern f32 D_00239D9C;          /* 0.001 */
extern f32 D_00239D40;          /* 0.001 */
extern f32 D_00239D44;          /* pi / 180 */
extern f32 D_00239DA0;          /* 4 / 3 */
extern f32 D_00239D48;          /* 4 / 3 */

void flmatrMakeProjection(f32 far, f32 near, f32 fov, f32 aspect, s32 n);
void flSetRenderState(s32 cmd, u32 arg);
void flmatInit(Mat44 *m);
void func_001911F0(Mat44 *m, Vec3 *dir, Vec3 *up);
void Mtx_Mul(Mat44 *out, Mat44 *a, Mat44 *b);
void func_00190BF0(Mat44 *m);

f32 func_00191950(u32 a);
void flmatRotXYZ33(Mat44 *m, f32 rx, f32 ry, f32 rz);

void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* Rotates m by three 16-bit angles (x, then y, then z). */
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    flmatRotXYZ33(m, x, y, func_00191950((u16)rz));
}

void flmatSetXYZ33(Mat44 *m, f32 rx, f32 ry, f32 rz);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* A rotation matrix from three 16-bit angles. */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    flmatSetXYZ33(m, x, y, func_00191950((u16)rz));
}

void func_00190700(Mat44 *m, f32 rx, f32 ry, f32 rz);   /* (vu0.h: m last; the same registers) */

/* Rotates m by three 16-bit angles (func_00190700's order). */
void func_00340290(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    func_00190700(m, x, y, func_00191950((u16)rz));
}

void flmatSetZYX33(Mat44 *m, f32 rx, f32 ry, f32 rz);   /* (vu0.h: m last; the same registers) */

extern f32 D_00239E88;          /* (the least that counts) */
f32 flAbs(f32 x);

/* out = v with its tiny components set to 0. */
void func_003408A0(Vec3 *out, Vec3 *v) {
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    if (flAbs(v->x) < D_00239E88) {
        out->x = 0.0f;
    }
    if (flAbs(v->y) < D_00239E88) {
        out->y = 0.0f;
    }
    if (flAbs(v->z) < D_00239E88) {
        out->z = 0.0f;
    }
}

/* The view matrix from the camera. */
void func_00345870(void) {
    Vec3 dir;
    Mat44 look;
    Mat44 rot;

    flmatInit(&rot);
    func_00340210(0, 0, D_00306320.roll, &rot);
    dir.x = -(D_00306320.target.x - D_00306320.pos.x);
    dir.y = -(D_00306320.target.y - D_00306320.pos.y);
    dir.z = -(D_00306320.target.z - D_00306320.pos.z);
    func_001911F0(&look, &dir, &D_00306320.up);
    look.m[3][3] = 1.0f;
    look.m[3][0] = D_00306320.pos.x;
    look.m[3][1] = D_00306320.pos.y;
    look.m[3][2] = D_00306320.pos.z;
    Mtx_Mul(&D_003062E0, &rot, &look);
    func_00190BF0(&D_003062E0);
}

/* Hands the camera to the renderer. */
void func_00345740(void) {
    if (D_00306320.fov == 0.0f) {
        D_00306320.fov = D_00239D40;
    }
    if (D_00306590.unkF != 0) {
        D_00306320.width = 0x200;
    } else {
        D_00306320.width = 0x280;
    }
    flmatrMakeProjection(D_00306320.far, D_00306320.near, D_00239D44 * D_00306320.fov, D_00239D48, 0x20);
    flSetRenderState(0x18, (u32)&D_00306320);
    func_00345870();
    flSetRenderState(0x16, (u32)&D_003062E0);
}

#ifdef NON_MATCHING   /* the constants are loaded in a different order */
/* The camera's defaults. */
void func_00345480(void) {
    D_00306320.target.z = 0;
    D_00306320.target.y = 0;
    D_00306320.target.x = 0;
    D_00306320.unk54 = 500.0f;
    D_00306320.pos.z = 500.0f;
    D_00306320.fov = 27.0f;
    D_00306320.pos.y = 0;
    D_00306320.height = 0x1C0;
    D_00306320.pos.x = 0;
    D_00306320.unk30.z = 0;
    D_00306320.unk30.y = 0;
    D_00306320.unk30.x = 0;
    D_00306320.roll = 0;
    D_00306320.far = 50000;
    D_00306320.unk68 = 0;
    D_00306320.unk64 = 0;
    D_00306320.unk48.x = 0;
    D_00306320.unk48.y = 1.0f;
    D_00306320.unk48.z = 0;
    D_00306320.up.x = 0;
    D_00306320.up.y = 1.0f;
    D_00306320.up.z = 0;
    D_00306320.near = 1.0f;
    D_00306320.unk14 = 1.0f;
    D_00306320.unk0 = 0;
    D_00306320.unk4 = 0;
    D_00306320.unk10 = 0;
    if (D_00306590.unkF != 0) {
        D_00306320.width = 0x200;
    } else {
        D_00306320.width = 0x280;
    }
    if (D_00306320.fov == 0.0f) {
        D_00306320.fov = D_00239D9C;
    }
    flmatrMakeProjection(D_00306320.far, D_00306320.near, D_00239D44 * D_00306320.fov, D_00239DA0, 0x20);
    flSetRenderState(0x18, (u32)&D_00306320);
    func_00345740();
}
#endif

void clr_eft_work(void);
void func_001AEC40(void (*fn)(void));
void func_001B3920(void);
void func_00341B80(void);

/* Starts the in-game screen's per-frame work. */
void AdxDelete__Fv(void) {
    clr_eft_work();
    func_003478E0();
    func_001AEC40(func_00341B80);
    func_001B3920();
    func_00345480();
}

/* Once a frame while in game: everything is drawn from here. */

typedef struct DrawObj {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x1C - 2];
    struct DrawObj *next; /* 0x1C */
} DrawObj;

extern u32 D_0023BCC4;          /* this frame's scratch area */
extern s32 D_0023BCC8;
extern u8 D_0023BCC0;            /* the glow pass (0-7) */
extern DrawObj *D_0023BDF4;     /* (GAME.BIN) objects of 0xD90 bytes in use */
extern DrawObj *D_0023BE04;     /* (GAME.BIN) objects of 0x1170 bytes in use */
extern u8 D_00476DD0[8][0x10E0];
extern s8 D_0048BF88[];
extern u8 *D_00360104[];        /* [0]: 16 objects of 0x11A0 bytes */

void func_001AE290(void);
void func_0067F290(s32 a);
void func_001966F0(s32 a);
s32 func_001B6980(s32 slot);
void func_00341EB0(void *obj);
void func_00345020(void *obj);
void func_00345170(void *obj);
void func_003479E0(void);
void func_00344A40(void);
void func_00345390(void);
void func_00345210(void *obj);
void func_00651720(void);
void func_00688010(void);
void func_00560B60(void);
void func_00552030(void);
void func_00543860(void);
void func_00620740(void);
void func_001B17C0(void);
void func_003419D0(void);
void func_001BAB90(void);
void func_001B9CC0(void);

#ifdef NON_MATCHING   /* a constant add is folded and registers differ */
void func_00341B80(void) {
    DrawObj *a;
    DrawObj *b;
    u8 *p;
    s8 i;

    func_001AE290();
    D_0023BCC4 = D_00306590.unk4C + 0x2BF000 + 0x10000;
    D_0023BCC8 = 0;
    memset((void *)D_0023BCC4, 0, 0x6000);
    D_0023BCC0 = 0;
    func_0067F290(0);
    func_00345740();
    func_001966F0(0xE);
    func_0067F290(1);
    flSetRenderState(0x6C, 1);
    if (D_00470090.active != 0 && D_00470090.visible != 0 && func_001B6980(0x1C) == 0) {
        func_00341EB0(&D_00470090);
    }
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    func_0067F290(2);
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] == 0) {
        b = D_0023BDF4;
        a = D_0023BE04;
        p = D_00476DD0[0];
        for (i = 0; i < 8; i++, p += 0x10E0) {
            func_00345020(p);
        }
        while (a != NULL) {
            func_00345020(a);
            a = a->next;
        }
        while (b != NULL) {
            func_00345170(b);
            b = b->next;
        }
    }
    func_003479E0();
    func_00344A40();
    func_00345390();
    for (i = 0; i < 8; i++) {
        func_00345210(D_00476DD0[i]);
    }
    flSetRenderState(0x6C, 1);
    func_00651720();
    flSetRenderState(0x6C, 1);
    func_00688010();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    func_00344A40();
    func_00560B60();
    func_00345740();
    func_00552030();
    func_00543860();
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] != 0) {
        p = D_00360104[0];
        if (p != NULL) {
            for (i = 0; i < 0x10; i++, p += 0x11A0) {
                if (((DrawObj *)p)->active & ((DrawObj *)p)->visible) {
                    func_00341EB0(p);
                }
            }
        }
    }
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    func_0067F290(1);
    func_00620740();
    func_001B17C0();
    func_003419D0();
    if (D_00306590.unk15 == 0) {
        func_001BAB90();
    }
    func_001B9CC0();
    flSetRenderState(0x5E, 1);
}
#endif

/* Drawing one object by its type (the player, enemies, the room...). */

#include "model.h"

/* A part's own placement: its bone and the offset from it. */
typedef struct {
    s32 bone;           /* 0x0: index into the model's bones (Slot1468.unk0) */
    f32 v[3];           /* 0x4 */
} PartXf;

/* Which of a model's parts need special drawing (by character / enemy variant). */
typedef struct {
    s16 alpha;          /* 0x00: these are drawn sorted, with their own matrix (alphaXf) */
    s16 nalpha;         /* 0x02 */
    s16 env;            /* 0x04: these are environment mapped */
    s16 nenv;           /* 0x06 */
    s16 glow;           /* 0x08: these are drawn sorted, glowing (glowXf) */
    s16 nglow;          /* 0x0A */
    PartXf *alphaXf;    /* 0x0C: per alpha part */
    PartXf *glowXf;     /* 0x10: per glow part */
} AnimEntry;            /* 0x14 */

/* A part queued for sorted drawing (0x60 bytes, D_0023BCC4, D_0023BCC8 of them). */
typedef struct {
    void *obj;          /* 0x00 */
    Slot1468 *model;    /* 0x04 */
    s32 part;           /* 0x08 */
    u8 env;             /* 0x0C: environment mapped */
    u8 glow;            /* 0x0D: the glow pass (D_0023BCC0) */
    u8 padE[2];
    Mat44 m;            /* 0x10 */
    f32 envU;           /* 0x50 */
    f32 envV;           /* 0x54 */
    s32 unk58;          /* 0x58 */
    u8 pad5C[4];
} SortedPart;

#define SORTED (((SortedPart *)D_0023BCC4)[D_0023BCC8])

extern AnimEntry D_003559A0[];
extern AnimEntry D_00355A40[];
extern AnimEntry *D_00356850[];
extern AnimEntry *D_0034F680[];
extern u8 D_005E4800[];         /* (GAME.BIN) */
extern u8 D_005A04C0[];         /* (GAME.BIN) */

void flmatGetTrans(f32 *v, u32 a);
void func_00680EF0(f32 *p, s32 group);
void func_001B2590(void *obj);
void func_003435F0(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color);
void func_00663350(void *obj, u16 i, AnimEntry *anim);
void func_00663DC0(void *obj, u16 i, AnimEntry *anim);
void func_003421D0(void *obj);
void func_003445C0(void *obj);
void func_003424B0(void *obj);
#include "item.h"
extern RoomObjModel D_0039A3D0;
extern u8 D_004BEEF0[][0x4C];
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 func_0018BC50(u32 n, s32 unused);
void func_00344FF0(void);

/* Draws an item thing: its bones (into world matrices from the room's object model's poses),
   then its model part. */
#ifdef NON_MATCHING   /* the original keeps the stores of an unused point (p); stack layout */
void func_003424B0(void *obj) {
    ItemObj *o = obj;
    s16 model = o->model;
    s16 n;
    s16 i;
    s32 k;
    Mat44 m;
    Mat44 b;
    f32 v[4];
    f32 w[4];
    f32 p[4];
    ModelPart *part;

    if (model == -1) {
        return;
    }
    n = D_0039A3D0.count[model];
    flmatInit(&m);
    func_00344FF0();
    for (i = 0; i < n; i++) {
        flmatMul33((f32 *)&m, (f32 *)&o->parts[i], o->mat);
        flmatGetTrans(v, (u32)&o->parts[i]);
        v[0] -= o->unk218;
        flvecApplyMat33(w, v, o->mat);
        p[0] = o->pos[0] + w[0];
        p[1] = o->pos[1] + w[1];
        p[2] = o->pos[2] + w[2];
        Mtx_Mul(&b, &D_0039A3D0.pose[model][i], &m);
        flSetRenderState((u8)(i + 0x1A), (u32)&b);
    }
    part = &((ModelPart *)((Slot1468 *)&D_0039A3D0)->buf)[model];
    if (part->group == -1 || part->group == 0) {
        return;
    }
    for (k = 0; k < part->nmats; k++) {
        flSetRenderState((u8)(k + 0x3A), (u32)D_004BEEF0[((Slot1468 *)&D_0039A3D0)->ids[part->mats[k]]]);
    }
    func_0018BC50(part->group, 0);
}
#endif

void func_00344960(RoomPart *p, s32 *a);
/* The glow pass n's 8 KiB of the work area (0xFF: the current pass); 0 past 8. */
s32 func_00344AB0(u8 n);
s32 func_00344AB0(u8 n) {
    n = n == 0xFF ? D_0023BCC0 : n;
    if (n >= 8) {
        return 0;
    }
    return D_00306590.unk4C + 0x2BF000 + (n << 13);
}

void func_00344A40(void);
void func_00344B00(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
void func_00344D50(f32 *pos, s16 *rot, f32 *m);
void func_00344FF0(void);
void flSetSkinTransMatrixList(s32 h, u32 a);
void func_00192210(u32 a);
void func_00192350(void *p, s32 h);
void flmatMakeTrans(Mat44 *m, f32 x, f32 y, f32 z);

extern f32 D_00239CEC;
extern f32 D_00239D38;
extern f32 D_00358B90[3];       /* the fixed camera's eye */
extern f32 D_00358B9C[3];       /* its target */
extern f32 D_00358BA8[3];       /* its up */
void flmatMakeLookAt(Mat44 *m, const f32 *eye, const f32 *at, const f32 *up);

/* A fixed camera (D_00358B90 looking at D_00358B9C). */
void func_00345800(void) {
    Mat44 m;

    flmatrMakeProjection((f32)50000, 1.0f, D_00239CEC, D_00239D38, 0x20);
    flmatMakeLookAt(&m, D_00358B90, D_00358B9C, D_00358BA8);
    flSetRenderState(0x16, (u32)&m);
}
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 func_001B1460(void *fn, void *arg, f32 *pos);
s32 func_0018BC50(u32 n, s32 unused);
extern u8 D_004BEEF0[][0x4C];
void func_00344190(void *cb);
void func_003443A0(void *cb);

/* Draws a model: each shown part with its materials and render state, or queued for sorted
   drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part)
   after each. */
#ifdef NON_MATCHING   /* register allocation; logic follows the asm */
void func_003435F0(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color) {
    DrawObjFull *o = obj;
    Slot1468 *model = (Slot1468 *)o->model;
    Mat44 m;
    f32 pos[4];
    s32 h;
    u8 glowed;
    s32 i;
    s32 k;
    ModelPart *part;
    FlBone *b;

    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
    flSetRenderState(0x5E, 0x32);
    glowed = 0;
    h = func_00344AB0(0xFF);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(h, *model->unk0);
    } else {
        func_00192210(*model->unk0);
    }
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || shown[i] == 0) {
            continue;
        }
        if (anim != NULL && i >= anim->alpha && i < anim->alpha + anim->nalpha) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            SORTED.m = *(Mat44 *)((FlBone **)model->unk0)[anim->alphaXf[i - anim->alpha].bone];
            flvecApplyMat33(pos, anim->alphaXf[i - anim->alpha].v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (i >= anim->env && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                func_00344B00(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            func_001B1460(func_00344190, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        if (anim != NULL && i >= anim->glow && i < anim->glow + anim->nglow) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            b = ((FlBone **)model->unk0)[anim->glowXf[i - anim->glow].bone];
            flvecApplyMat33(pos, anim->glowXf[i - anim->glow].v, b->world[0]);
            glowed = 1;
            pos[0] += b->world[3][0];
            pos[1] += b->world[3][1];
            pos[2] += b->world[3][2];
            pos[3] = 1.0f;
            SORTED.glow = D_0023BCC0;
            if (i >= anim->env && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                func_00344B00(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            func_001B1460(func_003443A0, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        for (k = 0; k < part->nmats; k++) {
            flSetRenderState((u8)(k + 0x3A), (u32)D_004BEEF0[model->ids[part->mats[k]]]);
        }
        if (part->lit) {
            func_00344960((RoomPart *)part, (s32 *)&color);
        } else {
            func_00344A40();
        }
        flSetRenderState(0x67, (u32)color);
        if (anim != NULL && anim->nenv != 0) {
            if (anim->env == i) {
                func_00344D50(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0]);
                flSetRenderState(0x5E, 0x12);
            }
            if (i == anim->env + anim->nenv) {
                func_00344FF0();
                flSetRenderState(0x5E, 0x32);
            }
        }
        if (extra != NULL) {
            extra(o, i);
        }
        if (model->unk818 != NULL) {
            func_00192350(model->unk818 + i * 0x42, h);
        }
        func_0018BC50(((ModelPart *)model->buf)[i].group, 0);
    }
    if (glowed) {
        D_0023BCC0++;
    }
}
#endif

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

#ifdef NON_MATCHING   /* delay slots filled differently */
void func_00341EB0(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    AnimEntry *anim = NULL;
    AnimEntry *tbl;

    switch (o->type) {
    case 0:
        flmatGetTrans(m, o->model->unk82C);
        func_00680EF0(m, o->unk175);
        if (o->unk54D == 1) {
            anim = &D_003559A0[o->unkB98];
        }
        func_003435F0(o, o->unkF4, anim, NULL, o->unkCE8);
        break;
    case 1:
        flmatGetTrans(m, o->model->unk82C);
        func_00680EF0(m, o->unk175);
        if (o->unk54D == 1) {
            anim = &D_00355A40[o->unkBB4];
        }
        func_003435F0(o, o->unkF4, anim, NULL, -1);
        break;
    case 2:
        flmatGetTrans(m, o->model->unk828);
        func_00680EF0(m, o->unk175);
        if (func_001B6980(0x38) != 0) {
            func_001B2590(o);
        }
        if (o->unk54D == 1) {
            tbl = D_00356850[o->kind];
        } else {
            tbl = D_0034F680[o->kind];
        }
        anim = &tbl[o->unkBBA];
        switch (o->kind) {
        case 0x11:
            func_00663350(o, o->unkBBA, anim);
            break;
        case 0x16:
            func_003435F0(o, o->unkF4, anim, (void (*)(void *, s32))D_005E4800, OBJ_COLOR(o));
            break;
        case 0x1B:
            func_003435F0(o, o->unkF4, anim, (void (*)(void *, s32))D_005A04C0, OBJ_COLOR(o));
            break;
        case 0x25:
            func_00663DC0(o, o->unkBBA, anim);
            break;
        default:
            func_003435F0(o, o->unkF4, anim, NULL, OBJ_COLOR(o));
            break;
        }
        break;
    case 3:
        break;
    case 4:
        func_003421D0(o);
        break;
    case 5:
        break;
    case 6:
        break;
    case 10:
        func_003445C0(o);
        break;
    case 8:
        func_00680EF0((f32 *)o->unk200, o->unk241);
        func_003424B0(o);
        break;
    case 13:
        break;
    }
}
#endif

/* Drawing the room: every shown part of every group with its matrix and textures. */

extern Mat44 D_0035C7D0;

/* Resets the world matrix (renderer command 0x19) to the identity. */
void func_00344FF0(void) {
    flmatInit(&D_0035C7D0);
    flSetRenderState(0x19, (u32)&D_0035C7D0);
}
void func_00680AB0(f32 *v, s32 group);
void flmatAddTrans2(Mat44 *m, f32 *v);
/* The renderer state a room part is drawn with (and the texture word a, -1 without). */
void func_00344960(RoomPart *p, s32 *a) {
    flSetRenderState(0x5E, (u32)(p->unk89 | (p->unk8A << 4)));
    flSetRenderState(0xD, (u32)(p->unk8B << 10));
    if (p->unk8D) {
        flSetRenderState(0x5F, 2);
        flSetRenderState(0x60, 0xFF);
    } else {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
    }
    if (a != NULL) {
        flSetRenderState(0x67, (u32)*a);
    } else {
        flSetRenderState(0x67, (u32)-1);
    }
    flSetRenderState(0x63, (u32)(p->unk8C << 16));
    flSetRenderState(0x6C, (u32)p->unk8F);
}

#ifdef NON_MATCHING   /* first draft */
void func_003421D0(void *obj) {
    Room *r = obj;
    s32 g;
    s32 j;
    s32 k;
    s32 part;
    u8 f;
    RoomPart *p;
    Mat44 m;

    if (r->visible == 0) {
        return;
    }
    func_00344FF0();
    for (g = 0; g < r->nGroups; g++) {
        func_00680AB0((f32 *)&D_00470090.groupPos[g], D_00470090.groupArg[g]);
        for (j = 0; j < r->groupCount[g]; j++) {
            part = r->groupFirst[g] + j;
            f = r->partFlags[part];
            if (!(f & 1) || (f & 0x80)) {
                continue;
            }
            p = &r->parts[part];
            if (p->model == -1 || p->model == 0) {
                continue;
            }
            if ((r->mtxOverride[part >> 5] & (1 << (part & 0x1F))) && r->partMtxPtr[part] != NULL) {
                m = *r->partMtxPtr[part];
            } else {
                m = r->partMtx[part];
            }
            flmatAddTrans2(&m, D_00470090.offset);
            flSetRenderState(0x1A, (u32)&m);
            p = &r->parts[part];
            if (p->unk88 != 0) {
                func_00344960(p, &r->unk920[part]);
            }
            for (k = 0; k < r->parts[part].nTex; k++) {
                flSetRenderState(0x3A + k, (u32)D_004BEEF0[r->texId[r->parts[part].tex[k]]]);
            }
            func_0018BC50(r->parts[part].model, 0);
        }
    }
}
#endif

extern u8 D_003AEF74[];         /* (GAME.BIN) */
extern u8 D_0048AEA0[];
extern u8 D_0048AEA1[];
extern u8 D_0048AEA3[];
#ifdef PLATFORM_PC
s8 func_005902F0(f32 *pos, s8 range);
#else
s32 func_005902F0(f32 *pos, s8 range);  /* as the original declared it here (s8 in GAME.BIN) */
#endif
void func_00680590(DrawObjFull *o);

/* An object's shadow, unless a debug switch or the camera says otherwise. */
void func_00345020(void *obj) {
    DrawObjFull *o = obj;

    if (!(o->active & o->visible) || o->unk553 == 0) {
        goto end;
    }
    if (func_001B6980(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (func_001B6980(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (func_001B6980(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (func_001B6980(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    if (o->type == 0) {
        if (o->kind == D_003AEF74[0]) {
            if (D_0048AEA0[0] != 0) {
                goto end;
            }
        } else {
            if (D_0048AEA1[0] != 0) {
                goto end;
            }
            if (func_005902F0(o->unk38, 1) != 0) {
                goto end;
            }
        }
    } else if (D_0048AEA3[0] != 0 || func_005902F0(o->unk38, 1) != 0) {
        goto end;
    }
    func_00680590(o);
end:
    return;
}

#include "enemy.h"
extern u8 D_0048AEA2[];         /* the enemies' shadows are off */

/* An enemy's shadow, unless switched off or out of its draw distance. */
void func_00345170(void *obj) {
    DrawObjFull *o = obj;

    if (o != NULL && o->active != 0 && o->visible != 0 && o->unk553 != 0 && D_0048AEA2[0] == 0 &&
        func_005902F0(o->unk38, D_00357500[o->kind].defs[o->unk54D].unkC) == 0) {
        func_00680590(o);
    }
}

/* Screen effects: a GS packet built in the frame's scratch area and sent straight to the GS. */

typedef struct {
    s32 obj;
    f32 x;
    f32 y;
    f32 z;
} EffectReq;

extern s16 D_0023BCE0;
extern s16 D_0023BCE4;
extern s16 D_0023BCE8;
extern s16 D_0023BCEC;
extern u32 D_0023BCF0;
extern u32 D_0023BCF4;          /* the packet's start */
extern u32 D_0023BCF8;          /* where the packet ends so far */
extern EffectReq D_0035C8D0[];
extern f32 D_0035C8C0[4];
extern u32 flSystemRenderOperation;

void func_00348680(void);
void func_00347BB0(s32 obj);
void func_00348880(u16 a);
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
s32 flPS2SendRenderState_ALPHA(s32 flags, s32 ctx);
extern u16 D_003062CC;          /* (Scene) */

#ifdef NON_MATCHING   /* first draft */
void func_003479E0(void) {
    u32 start;
    s16 i;
    EffectReq *e;
    s32 obj;
    s32 n;

    if (D_00306590.unk45 != 1) {
        return;
    }
    flSetRenderState(0x63, 0x10000);
    D_0023BCE8 = 0x1C0;
    D_0023BCE4 = 0;
    D_0023BCE0 = 0;
    D_0023BCEC = flPs2State.width;
    D_0023BCF4 = D_00306590.unk4C + (flPs2State.dispBuffer << 18);
    start = D_0023BCF4;
    D_0023BCF0 = D_0023BCF4;
    D_0023BCF8 = D_0023BCF4;
    if (D_0023BCD4 != 0) {
        func_00348680();
        for (i = 0; (u32)i < D_0023BCD4; i++) {
            e = &D_0035C8D0[i];
            obj = e->obj;
            if (obj != 0) {
                e->obj = 0;
                D_0035C8C0[0] = e->x;
                D_0035C8C0[1] = e->y;
                D_0035C8C0[2] = e->z;
                D_0035C8C0[3] = 1.0f;
                func_00347BB0(obj);
            }
        }
        D_0023BCD4 = 0;
        func_00348880(D_003062CC);
    }
    if (D_0023BCF4 < D_0023BCF8) {
        n = (s32)(D_0023BCF8 - D_0023BCF4) / 16 - 1;
        ((u64 *)D_0023BCF4)[0] = (u32)((n + 0x70000000) | 0x80000000);
        ((u32 *)D_0023BCF4)[2] = 0x13000000;
        ((u32 *)D_0023BCF4)[3] = n | 0x50000000;
        ((u64 *)D_0023BCF4)[2] = (u32)(n - 1) | (0x8000 | ((u64)0x10000000 << 32));
        ((u64 *)D_0023BCF4)[3] = 0xE;
        flPS2DmaAddQueue(start & 0x0FFFFFFF, &flPs2VIF1Control);
        flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
    }
}
#endif

/* The renderer's defaults for models. */
void func_00344A40(void) {
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x67, (u32)-1);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
}

extern u8 D_0023BCBC;
extern u8 *D_00360100[];        /* [0]: 8 objects of 0x10E0 bytes (online: the other players) */

/* Online: the other players' shadows and effects. */
void func_00345390(void) {
    s32 i;
    u8 *p;
    DrawObj *o;

    if (D_0048BF88[0] != 0 && D_0023BCBC == 0) {
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            func_00345020(p);
        }
    }
    for (o = D_0023BE04; o != NULL; o = o->next) {
        func_00345020(o);
    }
    for (o = D_0023BDF4; o != NULL; o = o->next) {
        func_00345170(o);
    }
    func_003479E0();
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            func_00345210(p);
        }
    }
    }
}

extern s8 D_003BB520[][0x824];  /* (GAME.BIN) per character: what they hold */
void func_00343E10(s8 *held, AnimEntry *anim, void *obj);

/* Draws a character (its own draw function), then what it holds. */
void func_00345210(void *obj) {
    DrawObjFull *o = obj;
    s8 *held;

    flSetRenderState(0x63, 0);
    o->drawn = 0;
    if (!(o->active & o->visible)) {
        goto end;
    }
    if (func_001B6980(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (func_001B6980(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (func_001B6980(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (func_001B6980(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    if (o->kind == D_003AEF74[0]) {
        if (D_0048AEA0[0] != 0) {
            goto end;
        }
    } else if (D_0048AEA1[0] != 0 || func_005902F0(o->unk38, 1) != 0) {
        goto end;
    }
    o->draw(o);
    o->drawn = 1;
    held = D_003BB520[o->kind];
    if (held[0] != 0) {
        func_00343E10(held, &D_003559A0[o->unkB98], o);
    }
end:
    return;
}

void func_001CF590(void);

void func_003419D0(void) {
    func_001CF590();
}

void func_001CF5A0(void);

f32 flSqrt(f32 x);

/* sqrt that's 0 for 0. */
f32 func_00341860(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flSqrt(x);
}

f32 flAbsSqrt(f32 x);

/* sqrt of |x|, 0 for 0. */
f32 func_00341890(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flAbsSqrt(x);
}

#include "drawcb.h"
extern Slot1468 D_00389750;     /* the shadow model */
extern s16 D_0038A774[][16];    /* (0x20 bytes each) [0]: the model part */
extern f32 D_00239D14;          /* the shadow's least size */
void func_006BE3B0(DrawObjFull *o);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void flmatScaleFactor33(Mat44 *m, f32 sx, f32 sy, f32 sz);
s16 func_003426E0(s32 n);

void func_00342740(void *e);

/* Draws an effect (a draw callback). */
void func_00343330(DrawCb *cb) {
    func_00342740(cb->arg);
}

/* Draws a character's blob shadow (a draw callback): the shadow model's part scaled to the
   shadow's size and length, turned its way, on the floor under its shadow point. */
void func_00343340(DrawCb *cb);
#ifdef NON_MATCHING   /* the original keeps the stores of an unused copy of the point; scheduling */
void func_00343340(DrawCb *cb) {
    DrawObjFull *o = cb->arg;
    Mat44 m;
    f32 q[4];
    f32 p[3];
    u8 kind;
    s16 size;
    s16 id;
    s32 k;
    ModelPart *part;

    func_006BE3B0(o);
    p[0] = o->unk19C;
    p[2] = o->unk1A0;
    p[1] = 50.0f + o->unk38[1];
    p[1] = 3.0f + func_005E5B40(p, &kind, 0xFF);
    flmatInit(&m);
    size = ((s16 *)o->unk1A8)[1];
    flmatScaleFactor33(&m, 2.0f * size / 100.0f + D_00239D14, 1.0f,
                  ((f32)(u32)o->unk1A4 + 2.0f * size) / 100.0f + D_00239D14);
    func_00340210(0, o->unk1A6, 0, &m);
    q[0] = p[0];
    q[1] = p[1];
    q[2] = p[2];
    func_00344FF0();
    id = D_0038A774[func_003426E0(5)][0];
    flSetRenderState(0x1A, (u32)&m);
    part = &((ModelPart *)D_00389750.buf)[id];
    if (part->group == -1 || part->group == 0) {
        return;
    }
    for (k = 0; k < part->nmats; k++) {
        flSetRenderState((u8)(k + 0x3A), (u32)D_004BEEF0[D_00389750.ids[part->mats[k]]]);
    }
    if (part->lit) {
        func_00344960((RoomPart *)part, NULL);
    } else {
        func_00344A40();
    }
    flSetRenderState(0x6C, 0);
    func_0018BC50(part->group, 0);
    flSetRenderState(0x6C, 1);
}
#endif

/* Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with
   its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the
   camera for 0x800 (upright for 0x1000), in the room's space for 0x4000. */
#include "effect.h"
typedef struct {
    u8 unk0[0x808];
    RoomPart *parts;    /* 0x808 */
} EffModel;

typedef struct {
    u8 unk0[0x18];
    u8 *model;          /* 0x18: (an EffModel; its frames' part tables at 0x1024) */
} EffDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[0x30 - 2];
    u8 part;            /* 0x030 */
    u8 unk31[0x38 - 0x31];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0x90 - 0x44];
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    u8 unkC0[0x1F0 - 0xC0];
    Mat44 *mtx;         /* 0x1F0 */
    EffDef *def;        /* 0x1F4 */
    u8 unk1F8[8];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208: r, g, b, a */
    f32 uv[2];          /* 0x218 */
    f32 uvScale[2];     /* 0x220 */
    f32 uvOfs[2];       /* 0x228 */
    f32 uvRot;          /* 0x230 */
    u8 unk234[4];
    u8 unk238;          /* 0x238 */
    u8 unk239;
    s16 frame;          /* 0x23A */
} EffDraw;

typedef struct {
    s32 unk0;
    f32 col[4];         /* 0x04 */
    u8 unk14[0x44 - 0x14];
    s32 tex;            /* 0x44 */
    s32 unk48;
} EffMat;

extern f32 D_00470910[4];       /* the room's offset */
extern f32 D_00306338[3];       /* the camera */
void flmatSetTrans(f32 x, f32 y, f32 z, Mat44 *m);
void func_0018FA40(Mat44 *m, f32 x, f32 y, f32 z);
void flmatRotX33(f32 a, Mat44 *m);
void flmatRotY33(f32 a, Mat44 *m);
void flmatInvert(Mat44 *out, const Mat44 *m);
void flmatCopy(Mat44 *dst, const Mat44 *src);
void flmatMul33_2(Mat44 *a, const Mat44 *b);
void func_0018F9F0(Mat44 *m, const f32 *s);
u16 func_00340140(const f32 *a, const f32 *b);
u16 func_00340190(const f32 *a, const f32 *b);
void *memcpy(void *dst, const void *src, u32 n);
void func_001AE430(s32 a, s32 b);
void func_001B23F0(s32 model, s32 i, s32 tex);
void func_00680BC0(u8 a, s32 b);

void func_00342740(void *e0);
#ifdef NON_MATCHING   /* first draft */
void func_00342740(void *e0) {
    EffDraw *e = e0;
    EffDef *def;
    u8 *md;
    RoomPart *pt;
    s16 k;
    s32 i;
    s32 col;
    u16 a;
    u16 b;
    EffMat mat;
    Mat44 m3;
    Mat44 m2;
    Mat44 m;
    f32 v[4];
    f32 d[3];
    f32 w[3];
    f32 cam[3];
    f32 p[3];

    func_0067F290(1);
    func_00344FF0();
    def = e->def;
    md = def->model;
    flmatInit(&m);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, (u32)NULL);
    if (e->flags & 0x200) {
        flmatMakeTrans(&m3, e->uv[0] + e->uvOfs[0], e->uv[1] + e->uvOfs[1], 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, e->uvRot);
        flmatScaleFactor33(&m3, e->uvScale[0], e->uvScale[1], 1.0f);
    } else {
        flmatMakeTrans(&m3, 0.0f, 0.0f, 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, 0.0f);
    }
    flSetRenderState(0x19, (u32)&m3);
    if (e->flags & 0x400) {
        func_001AE430(4, 1);
    } else {
        func_001AE430(4, 5);
    }
    if (e->active == 0 || e->visible == 0 || !(e->flags & 0x8000)) {
        return;
    }
    if (e->flags & 0x4000) {
        k = e->part;
    } else {
        k = *(s16 *)(md + e->frame * 32 + e->part * 2 + 0x1024);
    }
    pt = &((EffModel *)md)->parts[k];
    if (pt->model == -1 || pt->model == 0) {
        return;
    }
    col = -1;
    if ((e->flags & 0x4000) && (e->flags & 0x40)) {
        col = (u32)(255.0f * e->col[3]) << 24;
        col |= (u32)(255.0f * e->col[0]) << 16;
        col |= (u32)(255.0f * e->col[1]) << 8;
        col |= (u32)(255.0f * e->col[2]);
    }
    if (pt->unk88 != 0) {
        func_00344960(pt, &col);
    }
    for (i = 0; i < ((EffModel *)md)->parts[k].nTex; i++) {
        memcpy(&mat, D_004BEEF0[*(u16 *)(md + 8 + pt->tex[i] * 2)], 0x4C);
        if (e->flags & 0x80) {
            mat.col[3] = e->col[3];
        }
        if (e->flags & 0x40) {
            mat.col[0] = e->col[0];
            mat.col[1] = e->col[1];
            mat.col[2] = e->col[2];
        }
        flSetRenderState((u8)(i + 0x3A), (u32)&mat);
        if (mat.tex != 0) {
            func_001B23F0(pt->model, i, mat.tex);
        }
    }
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    if (e->flags & 0x4000) {
        if (e->flags & 0x800) {
            if (e->flags & 0x1000) {
                flmatGetTrans(p, (u32)e->mtx);
                flmatCopy(&m2, e->mtx);
                flmatSetTrans(0.0f, 0.0f, 0.0f, &m2);
            } else {
                if (e->mtx != NULL) {
                    flmatGetTrans(p, (u32)e->mtx);
                }
                flmatInit(&m2);
                cam[0] = D_00306338[0];
                cam[1] = D_00306338[1];
                cam[2] = D_00306338[2];
                a = 0x10000 - func_00340190(p, cam);
                b = func_00340140(p, cam);
                flmatRotX33(func_00191950(a), &m2);
                flmatRotY33(func_00191950(b), &m2);
            }
        } else if (e->mtx != NULL) {
            flmatCopy(&m2, e->mtx);
            flmatGetTrans(p, (u32)&m2);
            flmatSetTrans(0.0f, 0.0f, 0.0f, &m2);
        } else {
            flmatInit(&m2);
        }
        flmatInit(&m);
        func_0018F9F0(&m, e->scale);
        func_00340210(e->rot[0], e->rot[1], e->rot[2], &m);
        flmatMul33_2(&m, &m2);
        func_0018FA40(&m, e->pos[0], e->pos[1], e->pos[2]);
        func_0018FA40(&m, p[0], p[1], p[2]);
        if ((e->flags & 0x800) && (e->flags & 0x1000)) {
            flmatInvert(&m3, &m);
            flmatGetTrans(v, (u32)&m);
            d[0] = D_00306338[0] - v[0];
            d[1] = D_00306338[1] - v[1];
            d[2] = D_00306338[2] - v[2];
            flvecApplyMat33(w, d, (f32 *)&m3);
            d[2] = 0.0f;
            d[1] = 0.0f;
            d[0] = 0.0f;
            a = func_00340140(d, w);
            flmatInit(&m3);
            flmatRotY33(func_00191950(a), &m3);
            flmatGetTrans(d, (u32)&m);
            flmatMul33_2(&m3, &m);
            flmatCopy(&m, &m3);
            flmatSetTrans(d[0], d[1], d[2], &m);
        }
    } else {
        flmatInit(&m);
        if (e->flags & 0x800) {
            flmatInvert(&m2, (Mat44 *)&D_003062E0);
            if (e->mtx != NULL) {
                flmatGetTrans(p, (u32)e->mtx);
            }
        } else if (e->mtx == NULL) {
            flmatInit(&m2);
        } else {
            flmatCopy(&m2, e->mtx);
            flmatGetTrans(p, (u32)&m2);
        }
        func_0018F9F0(&m, e->scale);
        func_00340210(e->rot[0], e->rot[1], e->rot[2], &m);
        flmatMul33_2(&m, &m2);
        func_0018FA40(&m, e->pos[0], e->pos[1], e->pos[2]);
        func_0018FA40(&m, p[0], p[1], p[2]);
    }
    if (e->flags & 0x4000) {
        flmatAddTrans2(&m, D_00470910);
    }
    flSetRenderState(0x1A, (u32)&m);
    if (pt->unk90[0] == 2) {
        func_00680BC0(e->unk238, 1);
    } else {
        func_00680BC0(e->unk238, 0);
    }
    if (!(e->flags & 0x4000)) {
        if (e->flags & 0x10000) {
            flSetRenderState(0x6C, (u32)NULL);
            func_0018BC50(pt->model, 0);
            flSetRenderState(0x6C, 1);
            return;
        }
        flSetRenderState(0x6C, 1);
        func_0018BC50(pt->model, 0);
        return;
    }
    func_0018BC50(pt->model, 0);
}
#endif

void func_001CF7B0(void);

void func_003419C0(void) {
    func_001CF7B0();
}

void flmatSetZYX33(Mat44 *m, f32 rx, f32 ry, f32 rz);

/* A rotation matrix from three 16-bit angles, applied z, y, x (func_00340310 with flmatSetZYX33). */
void func_00340390(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    flmatSetZYX33(m, x, y, func_00191950((u16)rz));
}

/* Sets the world matrix (render state 0x19) to a translation to pos. */
void func_00344FA0(f32 *pos) {
    Mat44 m;

    flmatMakeTrans(&m, pos[0], pos[1], pos[2]);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
}

/* Sets the world matrix to a translation to the two values func_00344B00 gives for pos, rot and mat. */
void func_00344D50(f32 *pos, s16 *rot, f32 *mat) {
    Mat44 m;
    f32 u;
    f32 v;

    func_00344B00(pos, rot, mat, &u, &v);
    flmatMakeTrans(&m, u, v, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
}

void func_003446E0(void *arg);

/* A drawing callback's wrapper for func_003446E0. */
void func_003446D0(DrawCb *cb) {
    func_003446E0(cb->arg);
}
