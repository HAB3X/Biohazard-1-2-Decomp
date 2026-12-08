/* GAME.BIN (File 1): guarded drafts, fifth set: jobs that find a model in the room's list and request its sounds. Each
   sits under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its sound
   jobs watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

/* A job that follows one model and requests sounds from it (step 0 finds the model, 1 watches it, 2 and 3 wait or end). */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: which kind of model it looks for */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

extern ListedModel *D_0023BDDC;
extern u16 D_003065AA[];
extern s16 D_0023B180[4];       /* per variant: the kind of model it looks for */
extern u16 D_0023B178[];
extern u16 D_0023B190[];
extern s16 D_006FD748[];        /* per variant: the yaw it reacts at */
extern f32 D_00239DC0;          /* a small positive number */
extern f32 D_00239DBC;          /* a small negative number */
void flmatGetTrans(f32 *out, const f32 *m);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 sound);
u16 func_001ADEF0(s32 n);

/* Where the model's sound comes from: its anchor matrix's position moved by the model's own position. */
#define MODEL_SOUND_POS(pos, m) \
    do { \
        flmatGetTrans(pos, (m)->anchor); \
        (pos)[0] += (m)->pos[0]; \
        (pos)[1] += (m)->pos[1]; \
        (pos)[2] += (m)->pos[2]; \
    } while (0)

/* Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its
   second and third parameters is at or below the small positive number; a start in one room turns variant 1 into 2. */
#ifdef NON_MATCHING /* REG-ONLY, 39 words off, confidence high: asm read in full; 103 against 105 instructions, the original copies the kind table to the stack first; next: copy D_0023B180 into a local s16 array */
void task_request_variant_model_sound_below_parameter_epsilon_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x11 && job->variant == 1) {
            job->variant = 2;
        }
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == D_0023B180[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (m->param[1] <= D_00239DC0 || m->param[2] <= D_00239DC0) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x39 + (func_001ADEF0(1) & 1));
                job->time = 4;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}
#endif

/* Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then
   the other) requests a sound and waits ten frames before it can fire the other way. */
#ifdef NON_MATCHING /* REG-ONLY, 29 words off, confidence high: asm read in full; 117 against 115 instructions, the original tests the two yaw cases with set flags in a different order; next: try the crossed flag as a ternary */
void task_request_model_yaw_threshold_sound_with_cooldown_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];
    s32 crossed;

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == D_0023B178[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->flip = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        crossed = 0;
        if (job->flip == 0) {
            if (D_006FD748[job->variant] < m->yaw) {
                crossed = 1;
            }
        } else {
            if (m->yaw < D_006FD748[job->variant * 3]) {
                crossed = 1;
            }
        }
        if (crossed) {
            MODEL_SOUND_POS(pos, m);
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x40);
            job->time = 10;
            job->flip ^= 1;
            job->step = 2;
        }
        break;
    case 2:
        if (job->time == 0) {
            job->step = 1;
        } else {
            job->time--;
        }
        break;
    case 3:
        func_005436F0(job);
        break;
    }
}
#endif

/* Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its
   third parameter sits between the small negative number and minus a half, otherwise when its height falls below -799. */
#ifdef NON_MATCHING /* REG-ONLY, 39 words off, confidence high: asm read in full; 115 against 122 instructions, the original shares the sound pick of the two branches; next: merge the two request calls into one after the branch */
void task_request_variant_model_height_or_parameter_sound_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == D_0023B190[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (job->variant != 0) {
                if (pos[1] < -799.0f) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, (func_001ADEF0(1) & 1) ? 0x2E : 0x2F);
                    job->time = 0x1E;
                }
            } else if (m->param[2] < -0.5f && !(m->param[2] <= D_00239DBC)) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, (func_001ADEF0(1) & 1) ? 0x2E : 0x2F);
                job->time = 10;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}
#endif

/* The file icon upload buffer's tail (the same region as the item icon buffer). */
typedef struct {
    u8 pad0[0xC0];
    u32 *packetEnd;         /* 0xC0: where the next packet goes */
    u8 padC4[0xD0 - 0xC4];
    s32 dirty;              /* 0xD0 */
} FileIconBuf;

extern FileIconBuf D_00720AA0;
extern s32 D_00720B44;          /* the file icons are shown */
extern u8 D_003065D5[];         /* GS memory for movies: 0 none, 1 small, 2 a movie's */
u8 *address_file_icon_pixels_by_texture_stride(FileIconBuf *buf, s32 y);
u32 *build_file_icon_packet(FileIconBuf *icon, u32 *p, u32 src, s32 clutIndex);

/* Adds the upload packet and sprite of file icon `index` to the file icon buffer when the icons are shown and the small
   GS memory layout is in use. */
#ifdef NON_MATCHING /* REG-ONLY, 27 words off, confidence high: asm read in full; 33 against 28 instructions, the original keeps the buffer address in a saved register and passes the icon argument as left in a0; next: pass the buffer through a local */
void append_file_icon_upload_and_sprite_candidate(s32 index) {
    FileIconBuf *buf = &D_00720AA0;
    u32 *end;

    if (D_00720B44 != 0 && D_003065D5[0] == 1) {
        end = buf->packetEnd;
        buf->packetEnd = build_file_icon_packet(buf, end, (u32)address_file_icon_pixels_by_texture_stride(buf, index), index);
        buf->dirty = 1;
    }
}
#endif

/* A thing as the saved-target checks see it: its last seen target's offset and how far its heading is off. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xCA4 - 0x94];
    f32 savedPos[3];        /* 0xCA4: where its target was last seen */
    f32 toTarget[3];        /* 0xCB0: from the thing to that place */
    u8 padCBC[2];
    s16 savedYaw;           /* 0xCBE */
    s16 turnError;          /* 0xCC0: how far its heading is from the saved one */
    u8 hasSaved;            /* 0xCC2: a target was saved */
    u8 savedKind;           /* 0xCC3 */
    u8 padCC4[0xCCA - 0xCC4];
    u8 farBand;             /* 0xCCA: the target is more than 200 away */
} SavedTargetThing;

void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcLength(const f32 *v);

/* Works out how far a variant e thing is from its saved target and how far it must turn; returns 1 when the target is
   within 500 units (and only for the saved kinds 8, 9, 12 and 13). */
#ifdef NON_MATCHING /* REG-ONLY, 27 words off, confidence high: asm read in full; 45 against 42 instructions, the original returns through shared tail code; next: try the comparison as an if with a separate return */
s32 prepare_variant_e_delta(SavedTargetThing *t) {
    f32 dist;

    if (t->hasSaved != 1) {
        return 0;
    }
    switch (t->savedKind) {
    case 0xD:
    case 0xC:
    case 9:
    case 8:
        break;
    default:
        return 0;
    }
    func_00340560(t->toTarget, t->savedPos, t->pos);
    dist = flvecCalcLength(t->toTarget);
    t->turnError = t->savedYaw - t->yaw;
    return dist < 500.0f;
}
#endif

/* Works out how far a thing is from its saved target and how far it must turn; returns 1 when the target is within 500
   units and sets whether it is also more than 200 away. */
#ifdef NON_MATCHING /* REG-ONLY, 22 words off, confidence high: asm read in full; 45 against 48 instructions, the original reaches its cases through a jump table; next: switch on the saved kind with cases 0 to 8 and 10 to 22 sharing a block */
s32 update_actor_saved_target_distance_turn_error_and_near_band_candidate(SavedTargetThing *t) {
    f32 dist;

    if (t->hasSaved != 1 || t->savedKind > 0x16 || t->savedKind == 9) {
        return 0;
    }
    func_00340560(t->toTarget, t->savedPos, t->pos);
    dist = flvecCalcLength(t->toTarget);
    t->turnError = t->savedYaw - t->yaw;
    if (dist < 500.0f) {
        t->farBand = dist > 200.0f;
        return 1;
    }
    return 0;
}
#endif

/* A drifting thing (a spark or fragment) as its flight step sees it: it turns, moves, speeds up and fades. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 step;                /* 0x008 */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left before it starts to fade */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];             /* 0x090 */
    u8 pad96[2];
    s16 rotSpeed[3];        /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];             /* 0x0C0 */
    f32 accel[3];           /* 0x0CC */
    u8 padD8[0xF0 - 0xD8];
    f32 fadeStep;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 fade;               /* 0x214 */
} DriftThing;

s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, s32 *kind);

/* Moves a drifting thing one frame (turning, moving and speeding up); after its life it fades out, and it ends when it
   has faded or hits the scene. */
#ifdef NON_MATCHING /* REG-ONLY, 8 words off, confidence high: asm read in full; 79 against 80 instructions, the original keeps the thing in a saved register across the fade test; next: reorder the fade test and the hit query */
void integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate(DriftThing *t) {
    f32 hit[3];
    f32 normal[3];
    s32 kind;

    t->rot[0] += t->rotSpeed[0];
    t->rot[1] += t->rotSpeed[1];
    t->rot[2] += t->rotSpeed[2];
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->pos[0] += t->vel[0];
    t->pos[1] += t->vel[1];
    t->pos[2] += t->vel[2];
    t->vel[0] += t->accel[0];
    t->vel[1] += t->accel[1];
    t->vel[2] += t->accel[2];
    t->life--;
    if (t->life < 0) {
        t->fade -= t->fadeStep;
        if (t->fade < 0.0f) {
            t->fade = 0.0f;
            t->step = 2;
            t->visible = 0;
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(t->prevPos, t->pos, hit, normal, 0, 0, &kind) != 0) {
        t->step = 2;
        t->visible = 0;
    }
}
#endif

extern u8 D_004747CB[];         /* per counter (0x60 apart): the counter is running in the current room */
extern s16 D_00472F90[0x80][0x18];  /* per room and counter: frames left */
extern u16 D_0048AFBA[][6];     /* per room: the counters that are finished */
extern u16 D_0048AFB4[][6];     /* per room: the counters that are paused */
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void choose_scene_program_1d_plus_descriptor_and_resource_mode_candidate(s32 counter);

/* Counts down one of a room's counters by `amount` frames (slots 0 to 15 are the ones that end an event): at zero it
   restarts the counter, reloads the scene program when it is the current room's and clears the counter's two flags. */
#ifdef NON_MATCHING /* REG-ONLY, 91 words off, confidence high: asm read in full; 105 against 115 instructions, the original recomputes the counter address in each branch and tests the finished and paused masks with their own loads; next: write the counter address out per branch */
void decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(u8 room, u8 slot, s32 amount) {
    s16 *counter = &D_00472F90[room][slot];
    s32 mask;

    if (slot >= 0x10) {
        *counter -= amount;
        if (*counter < 0) {
            *counter = 0;
        }
        return;
    }
    if (room == D_003065AA[1]) {
        D_004747CB[slot * 0x60] = 1;
    }
    mask = 1 << slot;
    if (D_0048AFBA[room][0] & mask) {
        return;
    }
    if (D_0048AFB4[room][0] & mask) {
        *counter = 0;
        D_004747CB[slot * 0x60] = 0;
        return;
    }
    *counter -= amount;
    if (*counter > 0) {
        return;
    }
    *counter = 500;
    if (room == D_003065AA[1]) {
        D_004747CB[slot * 0x60] = 0;
        choose_scene_program_1d_plus_descriptor_and_resource_mode_candidate(slot);
    }
    FlagWord_Clear(room, slot, 0);
    FlagWord_Clear(room, slot, 3);
}
#endif

/* The puzzle lift job: raises or lowers the room's models (up when args[2] is set) by `offset`. */
typedef struct {
    u8 pad0[3];
    u8 type;                /* 0x03 */
    s8 step;                /* 0x04: 0 start, 1 move, 2 finish, 0x63 resume */
    s8 savedStep;           /* 0x05 */
    u8 pad6[0xC - 6];
    s16 offset;             /* 0x0C: how far the models are lifted */
    s16 timer;              /* 0x0E */
    u8 pad10[0x60 - 0x10];
    s32 args[3];            /* 0x60: its time, its event flag and the direction */
} LiftJob;

/* A model of the room's list as the lift moves it: its base height and its height now. */
typedef struct LiftedModel {
    s8 active;              /* 0x00 */
    s8 visible;             /* 0x01 */
    u8 pad2[3];
    u8 kind;                /* 0x05 */
    u8 pad6[0x1C - 6];
    struct LiftedModel *next;   /* 0x1C */
    u8 pad20[0x3C - 0x20];
    f32 y;                  /* 0x3C */
    u8 pad40[0xC4 - 0x40];
    f32 baseY;              /* 0xC4 */
} LiftedModel;

extern u8 D_00470090[];         /* the model matrices (64 bytes each from 0xB20, their saved copies from 0x4D30) and the model groups */
extern u32 D_0023BE14;          /* how many players */
extern DrawObjFull D_00476DD0[];
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(void *j);

/* Moves every visible model of the room's list (except kind 0x1A) to its base height plus the lift's offset. */
#define LIFT_LIST_MODELS(job) \
    do { \
        LiftedModel *m_; \
        for (m_ = (LiftedModel *)D_0023BDDC; m_ != NULL; m_ = m_->next) { \
            if (m_->kind == 0x1A) { \
                continue; \
            } \
            if (m_->active != 0 && m_->visible != 0) { \
                m_->y = m_->baseY + (job)->offset; \
            } \
        } \
    } while (0)

/* Runs the lift of a puzzle room while a player is in room 0x3E: it raises or lowers the room's models, and when its
   time is up sets its event flag and ends. */
#ifdef NON_MATCHING /* REG-ONLY, 113 words off, confidence high: asm read in full; 181 against 193 instructions, the original keeps the list walk and the group loop in saved registers; next: write the player scan with a pointer into the player pool */
void tick_actor_category_five_scene_and_actor_vertical_offset_candidate(LiftJob *job) {
    s32 occupied = 0;
    s32 i;
    s32 g;
    s32 j;

    for (i = 0; i < D_0023BE14; i++) {
        if (D_00476DD0[i].unk1E2 == 0x3E && (Char_IsOutOfGame(&D_00476DD0[i], 0) & 0xFF) == 0) {
            occupied = 1;
        }
    }
    if (!occupied) {
        job->step = 2;
    }
    switch (job->step) {
    case 0:
        job->step++;
        job->savedStep = job->step;
        job->timer = job->args[0];
        job->type = 0x63;
        job->offset = job->args[2] ? -2000 : 0;
        LIFT_LIST_MODELS(job);
        break;
    case 1:
        if (job->args[2]) {
            job->offset += 10;
            if (job->offset >= 0x76C) {
                job->offset = 0x44C;
            }
        } else {
            job->offset -= 10;
            if (job->offset < -0x1067) {
                job->offset = -0xBB8;
            }
        }
        for (g = 0; g < D_00470090[3]; g++) {
            for (j = 0; j < D_00470090[4 + g]; j++) {
                s32 model = D_00470090[0x2B20 + g] + j;

                if (model != 5) {
                    ((f32 *)(D_00470090 + (model << 6) + 0xB20))[13] = ((f32 *)(D_00470090 + (model << 6) + 0x4D30))[13] + job->offset;
                }
            }
        }
        LIFT_LIST_MODELS(job);
        job->timer--;
        if (job->timer > 0) {
            break;
        }
        job->step++;
        /* fall through */
    case 2:
        EvFlag_PutAsOurs(job->args[1], 1);
        Job_Clear(job);
        break;
    case 0x63:
        job->step = job->savedStep;
        job->type = 0x63;
        break;
    }
}
#endif

/* A job that follows a counter of the room table D_00472F90 with two child tasks. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04: 0 start, 1 follow the counter, 2 wait for the children */
    u8 pad5;
    s8 busy;                /* 0x06 */
    u8 pad7[0x60 - 7];
    s32 flag;               /* 0x60: the event flag it sets at the end */
    s32 last;               /* 0x64: the counter's value when it last looked */
    s32 firstResource;      /* 0x68: the resource of the first child */
    s32 row;                /* 0x6C: the counter's room */
    s32 col;                /* 0x70: and its slot */
    u8 pad74[4];
    void *child[2];         /* 0x78 */
    u8 pad80[8];
    u8 children;            /* 0x88: how many it started */
    u8 started;             /* 0x89 */
} CounterJob;

/* A child task of the counter job. */
typedef struct {
    u8 pad0[4];
    u8 kind;                /* 0x04 */
    u8 pad5;
    u8 resource;            /* 0x06 */
    u8 pad7[0x10 - 7];
    s16 wake;               /* 0x10 */
} CounterChild;

extern u8 D_0023A824[2];        /* the kind of each child */

/* The part of the scene tables (D_00470090) that holds the counters' target values. */
typedef struct {
    u8 pad0[0x2F00];
    s16 target[0x80][0x18];     /* 0x2F00: per room and counter, the value the room's file expects */
} CounterTargets;

void *create_callback_task(void *arg, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void func_005D3990(void *t);

/* Follows one counter of a room: starts two child tasks, wakes them when the counter changes (the second also sounds
   0x8C), and when they are done sets its event flag and ends. */
#ifdef NON_MATCHING /* REG-ONLY, 96 words off, confidence high: asm read in full; 130 against 145 instructions, the original copies the two kind bytes to the stack and recomputes the counter address for each use; next: copy D_0023A824 into a local pair first and keep the counter address in a local */
void track_room_counter_in_two_callback604b30_children_candidate(CounterJob *job) {
    CounterChild *child;
    s32 i;

    switch (job->step) {
    case 0:
        job->step++;
        job->children = 0;
        job->started = 0;
        job->last = D_00472F90[job->row][job->col];
        for (i = 0; i < 2; i++) {
            child = create_callback_task(job, func_005D3990);
            if (child != NULL) {
                child->resource = resolve_resource_byte_id_table32(job->firstResource + i);
                child->kind = D_0023A824[i];
                job->child[i] = child;
                job->children++;
            }
        }
        break;
    case 1:
        if (D_00472F90[job->row][job->col] <= 0) {
            job->step++;
            break;
        }
        for (i = 0; i < 2; i++) {
            if (job->last != ((CounterTargets *)D_00470090)->target[job->row][job->col]) {
                ((CounterChild *)job->child[i])->wake = 1;
                if (i == 1) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x8C);
                }
            }
        }
        job->last = D_00472F90[job->row][job->col];
        break;
    case 2:
        if (job->busy == 0) {
            EvFlag_PutAsOurs(job->flag, 1);
            Job_Clear(job);
        }
        break;
    }
}
#endif

void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 *out, const f32 *v, f32 scale);
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Tests two spheres (radii `ra` and `rb`, centres `ca` and `cb`) for overlap; when they overlap, `push` gets the
   vector that moves the first out of the second (zero when the centres coincide). Returns 1 on overlap. */
#ifdef NON_MATCHING /* FLOAT-ORDER, 10 words off, confidence high: asm read in full; 46 against 47 instructions, the original moves the float arguments through saved float registers; next: try the sum before the distance call */
u8 resolve_two_sphere_centers_into_penetration_vector_candidate(f32 ra, f32 rb, f32 *ca, f32 *cb, f32 *push) {
    f32 away[3];
    f32 dist = flvecCalcDistance(ca, cb);
    f32 reach = ra + rb;

    if (dist <= reach) {
        if (dist <= D_00239E88) {
            push[2] = 0.0f;
            push[1] = 0.0f;
            push[0] = 0.0f;
        } else {
            func_00340560(away, ca, cb);
            func_003405D0(push, away, (reach - dist) / dist);
        }
        return 1;
    }
    return 0;
}
#endif

/* A capsule: its two end points, its radius and the axis from the first end to the second. */
typedef struct {
    f32 a[3];               /* 0x00 */
    f32 b[3];               /* 0x0C */
    f32 radius;             /* 0x18 */
    f32 axis[3];            /* 0x1C */
} Capsule;

void flvecOuterProduct(f32 *out, const f32 *a, const f32 *b);
void flvecNormalize(f32 *v);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
f32 flvecCalcLength(const f32 *v);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Tests a capsule against a sphere (radius `r`, centre `c`); when they overlap, `push` gets the vector that moves the
   capsule out of the sphere: sideways along the capsule's perpendicular, or away from the nearer end. Returns 1 on
   overlap. */
#ifdef NON_MATCHING /* FLOAT-ORDER, 47 words off, confidence high: asm read in full; 143 against 142 instructions, the original keeps the reach and offset in saved float registers across the calls; next: try reach and offset as the first two locals and the negation written as 0.0f - reach */
u8 resolve_capsule_against_sphere_center_using_segment_projection_candidate(f32 r, Capsule *w, f32 *c, f32 *push) {
    f32 axis[3];
    f32 toA[3];
    f32 side[3];
    f32 sideDir[3];
    f32 foot[3];
    f32 reach;
    f32 offset;
    f32 len;

    axis[0] = w->axis[0];
    axis[1] = w->axis[1];
    axis[2] = w->axis[2];
    func_00340560(toA, w->a, c);
    flvecOuterProduct(side, axis, toA);
    flvecOuterProduct(sideDir, axis, side);
    flvecNormalize(sideDir);
    reach = w->radius + r;
    offset = flvecInnerProduct(sideDir, toA);
    if (flAbs(offset) > reach) {
        return 0;
    }
    func_003405D0(side, sideDir, offset);
    func_003404F0(foot, c, side);
    func_00340560(toA, foot, w->a);
    if (flvecInnerProduct(toA, axis) < 0.0f) {
        func_00340560(toA, w->a, c);
        len = flvecCalcLength(toA);
        if (len > reach) {
            return 0;
        }
        flvecNormalize(toA);
        func_003405D0(push, toA, reach - len);
        return 1;
    }
    func_00340560(toA, foot, w->b);
    axis[0] = -axis[0];
    axis[1] = -axis[1];
    axis[2] = -axis[2];
    if (flvecInnerProduct(toA, axis) < 0.0f) {
        func_00340560(toA, w->b, c);
        len = flvecCalcLength(toA);
        if (len > reach) {
            return 0;
        }
        flvecNormalize(toA);
        func_003405D0(push, toA, reach - len);
        return 1;
    }
    if (offset < 0.0f) {
        reach = -reach;
    }
    func_003405D0(push, sideDir, reach - offset);
    return 1;
}
#endif

/* A non-player character walking a fixed route, as its route task sees it. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xBA0 - 0x94];
    s32 flags;              /* 0xBA0: bit 19 keeps it from changing motion */
    u8 padBA4[0xFB7 - 0xBA4];
    u8 motion;              /* 0xFB7 */
    u8 unkFB8;              /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 unkFCC;              /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 stage;               /* 0xFD2: which part of the route it is on */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 unkFF4;             /* 0xFF4 */
    u8 padFF6[0x1124 - 0xFF6];
    f32 target[3];          /* 0x1124: the point it walks to */
} RouteNpc;

typedef struct {
    f32 v[3];
} RouteSpot;

typedef struct {
    RouteSpot spot[2];
} RouteWaypoints;

extern RouteWaypoints D_006FBB30;   /* the route's two waypoints */
extern RouteSpot D_006FBB48;        /* where the route starts */
void Npc_WalkTo(RouteNpc *n, f32 *to);
f32 Char_GetDistance(RouteNpc *n, f32 *p);

/* Switches the character to motion `m` (unless its flags forbid it), restarting the motion's steps when it changes. */
#define ROUTE_SET_MOTION(n, m) \
    do { \
        if (!((n)->flags & 0x80000)) { \
            if ((n)->motion != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->unkFB8 = 0; \
            } \
            (n)->motion = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

/* Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50 units
   of the point), then turns, ends the walk motion and finally stands. */
#ifdef NON_MATCHING /* REG-ONLY, 43 words off, confidence high: asm and jump table read in full; 168 against 165 instructions, the original shares the motion switch between stages; next: write the motion switch as a static function */
void tick_six_substate_room_two_two_waypoint_and_motion_d_sequence_candidate(RouteNpc *n) {
    RouteWaypoints waypoints = D_006FBB30;
    RouteSpot start = D_006FBB48;

    switch (n->stage) {
    case 0:
        ROUTE_SET_MOTION(n, 1);
        n->stage++;
        n->pos[0] = start.v[0];
        n->pos[1] = start.v[1];
        n->pos[2] = start.v[2];
        n->yaw = -0x4000;
        break;
    case 1:
    case 2:
        n->target[0] = waypoints.spot[n->stage - 1].v[0];
        n->target[1] = waypoints.spot[n->stage - 1].v[1];
        n->target[2] = waypoints.spot[n->stage - 1].v[2];
        Npc_WalkTo(n, waypoints.spot[n->stage - 1].v);
        ROUTE_SET_MOTION(n, 1);
        if (Char_GetDistance(n, n->target) < 50.0f) {
            n->stage++;
        }
        break;
    case 3:
        n->unkFF4 = 0x8000;
        n->unkFCC = 1;
        n->stage++;
        ROUTE_SET_MOTION(n, 0xD);
        break;
    case 4:
        if (n->unkFCC == 0) {
            ROUTE_SET_MOTION(n, 0);
            n->stage++;
        }
        break;
    }
}
#endif

/* The scene data (D_0048AC10) as the room reassignment reads it: which rooms hold which enemy sets, and the sets' event
   bits. */
typedef struct {
    u8 pad0[0xBA0];
    u16 firstSet[0x80];     /* 0xBA0: per room, how many enemies of the first set type it has */
    u16 secondSet[0x80];    /* 0xCA0: and of the second */
    u16 setType[2];         /* 0xDA0: the two set types in use */
    u8 padDA4[0xFB0 - 0xDA4];
    u32 setBits[8];         /* 0xFB0: per set, its event bit */
} SceneSets;

/* An enemy set record (0x60 bytes) as the reassignment reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x02 */
    u8 pad3;
    u8 flag;                /* 0x04: its event bit and id */
    u8 pad5[0x22 - 5];
    u8 room;                /* 0x22 */
    u8 pad23[0x2A - 0x23];
    u8 unk2A;               /* 0x2A */
    u8 pad2B[0x60 - 0x2B];
} SetRecord;

extern SceneSets D_0048AC10;
extern SetRecord D_0071A030[];
extern s8 D_0048C01E[];         /* how many set records there are */
void *memset(void *p, s32 c, u32 n);

/* In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two
   such sets already stand there, and marks the players that are out of game for that set to come back (flag 0x1000);
   always returns 0. */
#ifdef NON_MATCHING /* REG-ONLY, 124 words off, confidence high: asm read in full; 199 against 185 instructions, the original keeps the player and record pointers in saved registers and reads the player count as a signed byte; next: use pointer walks over the player pool and the set records */
s32 script_op_scenario1c_reassign_type1b_room_candidate(u8 *op) {
    s8 count[0x24];
    s16 i;
    s16 j;
    u8 room = 0;
    u8 id;

    if (D_003065AA[0] != 0x1C) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->active == 0 || Char_IsOutOfGame(p, 0) != 0) {
            continue;
        }
        if (D_0048AC10.setType[0] == 0x1B) {
            if (D_0048AC10.firstSet[p->unk1E2] != 0) {
                room = p->unk1E2;
                break;
            }
        } else if (D_0048AC10.setType[1] == 0x1B) {
            if (D_0048AC10.secondSet[p->unk1E2] != 0) {
                room = p->unk1E2;
                break;
            }
        }
    }
    if (room <= 0) {
        return 0;
    }
    id = op[0];
    memset(count, 0, sizeof(count));
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        SetRecord *rec = &D_0071A030[j];

        if (rec->type == 0x1B && (D_0048AC10.setBits[rec->flag >> 5] & (1 << (rec->flag & 0x1F))) && rec->room < 0x24
            && id != rec->flag) {
            count[rec->room]++;
        }
    }
    if (count[room] >= 2) {
        return 0;
    }
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        SetRecord *rec = &D_0071A030[j];

        if (rec->flag == id && rec->type == 0x1B) {
            rec->room = room;
            rec->unk2A = 5;
            break;
        }
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->active != 0 && Char_IsOutOfGame(p, 0) != 0 && p->unkB98 == id - 0x10) {
            p->unkBA0 |= 0x1000;
            return 0;
        }
    }
    return 0;
}
#endif

extern RouteSpot D_006FD8E0;    /* the fixed scenario position it walks to */
void advance_actor_6d6de0_scenario_sequence_clear_substates(RouteNpc *n);

/* Walks the character to a fixed position of the scenario; within 20 units it turns, starts motion 0xD and advances its
   scenario sequence. */
#ifdef NON_MATCHING /* REG-ONLY, 18 words off, confidence high: asm read in full; 71 against 70 instructions, the original keeps the character in a saved register across the motion switch; next: write the motion switch as a static function shared with 0x690380 */
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(RouteNpc *n) {
    RouteSpot goal = D_006FD8E0;

    n->target[0] = goal.v[0];
    n->target[1] = goal.v[1];
    n->target[2] = goal.v[2];
    Npc_WalkTo(n, goal.v);
    ROUTE_SET_MOTION(n, 1);
    if (Char_GetDistance(n, n->target) < 20.0f) {
        n->unkFF4 = 0x5780;
        n->unkFCC = 1;
        ROUTE_SET_MOTION(n, 0xD);
        advance_actor_6d6de0_scenario_sequence_clear_substates(n);
    }
}
#endif
