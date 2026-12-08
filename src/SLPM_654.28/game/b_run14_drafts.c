/* GAME.BIN (File 1 only): functions that behave like the original but do not rebuild its bytes yet. Build with
   -DNON_MATCHING to compile them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "gamedecl.h"

#ifdef NON_MATCHING

/* The files screen's image buffer set-up (D_00720AA0): the packet buffers' sizes and the palette and texture layout. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 nclut; /* 0x14: palettes */
    u8 *unk18; /* 0x18 */
    u8 *clut;  /* 0x1C: 16 colours each */
    s32 pkt[2]; /* 0x20: the two draw packets */
    s32 pktEnd[2]; /* 0x28 */
    s32 unk30;
    s32 unk34;
    s32 tbp;  /* 0x38 */
    s32 tbp2; /* 0x3C */
    s32 used; /* 0x40: bytes of the buffer used */
    s32 entries; /* 0x44: packet entries */
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 rgba; /* 0x68 */
} ImageBuf;

extern ImageBuf D_00720AA0;
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 D_00720AB8[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern u8 D_0048C00C[];
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p);

/* Sets up the image buffers of the files screen background: its sizes, the palette alpha values (halved unless the
   screen is already set up) and the two packet buffers that upload the palettes; returns the end of the used buffer.
   Same length as the original; the saved registers come out in another order (j, q and the slot pointer; REG-ONLY,
   33 words differ). */
s32 setup_image_packet_buffers(s32 unused0, s32 buf, s32 unused2, s32 tbp) {
    s32 i;
    s32 j;
    u8 *p;
    u8 c;
    s32 t;
    ImageBuf *g = &D_00720AA0;
    s32 step;
    u8 *q;

    D_00720AB8[0] = buf;
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    t = (buf + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = t;
    q = (u8 *)((t + (D_00720AB4[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
        for (p = (u8 *)g->clut, p += 3, i = 0; i < (g->nclut << 8); i++, p += 4) {
            c = *p;
            if (c != 0) {
                if (c == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = c >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
    step = (g->nclut * 0x90 + 0x9F + g->entries * 0x120) & ~0x3F;
    g->tbp = tbp;
    g->tbp2 = tbp + 0x20;
    for (j = 0; j < 2; j++) {
        u8 *e = q;
        u32 *n = (u32 *)(q + 0x50);

        g->pkt[j] = (s32)q;
        q += step;
        *(s32 *)(e + 0) = 0x10000004;
        *(s32 *)(e + 4) = 0;
        *(s32 *)(e + 8) = 0;
        *(s32 *)(e + 12) = 0x51000004;
        *(s64 *)(e + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(e + 0x18) = 0xE;
        *(s64 *)(e + 0x20) = 0x3000F;
        *(s64 *)(e + 0x28) = 0x47;
        *(s64 *)(e + 0x30) = 0x44;
        *(s64 *)(e + 0x38) = 0x42;
        *(s64 *)(e + 0x40) = 5;
        *(s64 *)(e + 0x48) = 8;
        g->pktEnd[j] = (s32)append_item_icon_clut_upload_reference((u8 *)g, n);
    }
    g->unk30 = 0;
    g->unk34 = g->pktEnd[0];
    g->used = (s32)q - (s32)g->unk18;
    g->unk50 = g->unk4;
    g->unk58 = 0;
    g->unk5C = 0;
    g->unk60 = -2;
    g->unk64 = 0;
    g->rgba = 0x80808080;
    return (s32)q;
}

/* The oscillator records of the sixteen joints (0x1C bytes each, D_00720130): their start values scaled by the
   frame rate and, for each pair, a phase. Same length as the original; the last loop's registers differ (REG-ONLY,
   8 words differ). */
typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    s16 unkE;
    u8 pad10[6];
    s16 unk16;
    u8 pad18[2];
    u8 unk1A;
    u8 pad1B;
} Joint1C;

extern Joint1C D_00720130[16];
extern u8 D_006FB960[16];
extern u8 D_0023BF7C;

void init_joint_oscillators(void) {
    u8 count = D_0023BF7C;
    s8 step = 2;
    s16 i;
    s16 k;
    s16 scale = count;

    for (i = 0; i < 16; i++) {
        Joint1C *j = &D_00720130[i];

        j->unk0 = 0;
        j->unk1A = D_006FB960[i];
        j->unk2 = 0;
        j->unk4 = 0;
        j->unk6 = 0x666;
        j->unkE = 0x18A;
        j->unkE = j->unkE * scale;
        j->unk16 = 0;
        j->unk16 = j->unk16 * scale;
    }
    for (k = 0; k < 16; k += 2) {
        s32 q = step / count;

        step += 12;
        D_00720130[k].unk1 = q;
        D_00720130[k + 1].unk1 = q;
    }
}

extern Vec3 D_006FB678;
extern u16 D_0048AFEC[];
f32 Char_GetDistance(Thing *o, f32 *pos);

/* Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear. Same length;
   the flag load takes v1 where the original takes v0 (REG-ONLY, 3 words differ). */
s32 test_near_script_position(Thing *t) {
    Vec3 p = D_006FB678;
    s32 r;

    if (100.0f <= Char_GetDistance(t, (f32 *)&p)) {
        r = 0;
        if (!(D_0048AFEC[0] & 8)) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* The gate of a record walking along a route: counts its retry timer down and, when it runs out, answers 1 (go on), or
   -1 and reloads the timer when the next edge is blocked. Same length; the saved registers are in another order
   (REG-ONLY, 22 words differ). */
typedef struct {
    u8 pad0[0x12];
    s16 wait; /* 0x12 */
} WaitView;

typedef struct {
    u8 pad0[0x22];
    s8 node; /* 0x22 */
} NodeView;

s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);

s32 poll_route_edge_gate(NodeView *rec, WaitView *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->node, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        r = 1;
        if (next < 0x10) {
            if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u8)rec->node, next) == 0) {
                if (test_route_edge_bit_in_node_halfword_offset_zero_candidate((u8)rec->node, next) == 0) {
                    r = 1;
                } else {
                    goto retry;
                }
            } else {
retry:
                t->wait = read_record_type_route_wait_parameter_candidate(rec);
                r = -1;
            }
        }
    }
    return r;
}

u16 func_001ADEF0(s32 n);
extern Thing *D_0023BFAC;

/* Places the actor at its start position (a fixed x, the height of the reference actor) and, two times in three,
   raises the height by a random step of 0 to 19 hundred units. Same length; the two random results take other
   registers and the second call's argument sits after the branch's delay slot (REG-ONLY, 9 words differ). */
void set_start_position(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000;
    t->pos[2] = D_0023BFAC->pos[2];
    t->rot[1] = 0x4000;
    pick = ((func_001ADEF0(1) & 0xFFFF) % 3U) & 0xFFFF;
    if (pick != 0) {
        n = ((func_001ADEF0(1) & 0xFFFF) % 20U) & 0xFFFF;
        t->pos[2] = (f32)0x1644 + 100.0f * (f32)n;
    }
}

typedef struct {
    f32 m[16];
} PoseMat;

typedef struct {
    u8 pad0[0xB20];
    PoseMat pose[1];
} PoseTab;

/* One key of a curve: the value at a frame. */
typedef struct {
    f32 value;
    s32 frame;
} CurveKey;

/* A task that moves a model slot along a curve. */
typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5;
    u8 slot; /* 0x06 */
    u8 pad7;
    u8 state; /* 0x08 */
    u8 pad9[3];
    s16 frame; /* 0x0C */
    s16 key;   /* 0x0E */
    u8 pad10[0x30 - 0x10];
    PoseMat pose; /* 0x30 */
} CurveTask;

extern PoseTab D_470090;
extern CurveKey *D_00239338;
extern u8 D_0030659C[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
s32 func_005436F0(void *p);

/* Task that slides a model slot along its x axis by a fixed curve, as many steps a frame as the difficulty setting
   asks for, then gives the pose back. Same length; the original sets the loop counter before the branch to the
   case and reads the step limit inside the loop (DELAY-SLOT, 70 words differ). */
void tick_slot_x_curve(CurveTask *task) {
    PoseTab *poses = &D_470090;
    CurveKey *k;
    s8 i;
    f32 x;

    switch (task->state) {
    case 0:
        task->state++;
        task->frame = 0;
        task->key = 0;
        task->unk4 = 3;
        task->pose = poses->pose[task->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, &task->pose);
        break;
    case 1:
        for (i = 0; i < D_0030659C[0] + 1; i++) {
            s16 f = task->frame;

            k = &D_00239338[task->key];
            task->frame++;
            x = (k[1].value - k[0].value) * (f32)(f - k[0].frame) / (f32)(k[1].frame - k[0].frame) + k[0].value;
            if (task->frame >= k[1].frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->state++;
            }
            task->pose.m[12] = poses->pose[task->slot].m[12] + x;
            task->pose.m[13] = poses->pose[task->slot].m[13];
            task->pose.m[14] = poses->pose[task->slot].m[14];
            task->pose.m[15] = poses->pose[task->slot].m[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(task->slot);
        poses->pose[task->slot] = task->pose;
        func_005436F0(task);
        break;
    }
}

/* Starts the 0xFD2 actor's scripted motion: turns it as the kind says, marks it moving, queues the publication and
   afterwards puts it to idle once its completion counter is back at zero. Same length minus two words: the original keeps
   the constant 2 in a delay slot and reuses its 0xD (DELAY-SLOT, 74 against 72 words). */
typedef struct {
    u8 pad0[0xBA0];
    s32 bits;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3[0xFF4 - 0xFD3];
    u16 yaw;
} FccView;

void queue_actor_control_publication_mode_candidate(Thing *t, u8 kind);

void start_scripted_motion(Thing *t, s32 kind) {
    FccView *v = (FccView *)t;

    switch (v->phase) {
    case 0:
        if (kind == 0) {
            v->yaw = 0;
        } else if (kind == 1) {
            v->yaw = 0x4000;
        } else if (kind == 2) {
            v->yaw = 0x9000;
        }
        v->fcc = 1;
        if (!(v->bits & 0x80000)) {
            if (v->mode != 0xD) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 0xD;
            t->visible = 1;
        }
        queue_actor_control_publication_mode_candidate(t, 1);
        v->phase = 1;
    case 1:
        if (v->fcc == 0 && !(v->bits & 0x80000)) {
            if (v->mode != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 0;
            t->visible = 1;
        }
        return;
    }
}

/* The 0x6CFBF0 script op: finds the player with the character id args[0] and gives it the item args[2] with count
   args[6] when it is a computer-controlled partner. 70 against 69 words; the parameters and the loop use other
   registers (OTHER). */
extern DrawObjFull D_00476DD0[];
extern s8 D_0023BE14;
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count);
void func_00836C40(DrawObjFull *obj, u8 item, s16 count);

s32 script_op_give_partner_item(s16 *args) {
    s16 id = args[2];
    s16 count = args[6];
    s8 who = args[0];
    s16 arg = args[4];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= 8) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->active != 0 && who == p->unkB98) {
            obj = p;
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}

/* Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts
   when asked and evaluates the parts' scalar tracks until its lifetime (counted down by two) runs out. The arguments of
   the part evaluation are loaded in the other order (REG-ONLY, 2 words differ). */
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
            s16 id = pt->ids[i];

            e->unkF4[i] = evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(e, pt->parts[i], id, e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
    }
}

/* Chooses the first state of an actor that walks inside a home circle (centre and radius from the room's home table):
   state 0x14 when it starts outside the circle, state 0 when inside. Same length; the three table base addresses are
   loaded in another register order (REG-ONLY, 22 words differ). */
typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;
extern Rec8 D_006E5380[];
extern Rec8 D_006E5384[];
extern Rec8 D_006E5386[];
f32 func_00341860(f32 x);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

void choose_home_circle_state(Thing *t) {
    HomeView *v = (HomeView *)t;
    u8 k = v->home;
    f32 cx = D_006E5380[k].v;
    f32 cz = D_006E5384[k].v;
    f32 radius = D_006E5386[k].v;
    f32 dx = cx - t->pos[0];
    f32 dz = cz - t->pos[2];

    if (!(radius < func_00341860(dx * dx + dz * dz))) {
        v->unkBA0 = 0;
    } else {
        v->unkBA0 = 0x14;
    }
    t->act[0] = 1;
    t->act[1] = v->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

#endif
