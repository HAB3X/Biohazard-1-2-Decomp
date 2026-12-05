/* NETWK.BIN: short functions of the network wrapper. */
#include "common.h"
#include "mh1/types.h"
#include "task.h"
extern s32 D_003063E0[];
extern s32 D_003063F8[];

extern s8 D_0068C601[];
extern s8 D_0068C749[];
extern s8 D_0068C74A[];
int func_0058E290();
extern s32 D_0023C0D4;
int Ncm_spr_kill_all();
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s32 D_0068C61C[];
int McActMain();
int McActResult();
int McActCheckSet();
int func_001BF610();
extern s32 D_0023C0EC;
extern s32 D_0023C0E8;
int func_0034AA60();

void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    D_0068C601[0] = 1;
}

s32 func_0058D420(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0058D430(void) {
    func_001B6F00(0);
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D440(void) {
    func_001B6F00(1);
}

s32 input_edge_flags_read(void) {
    return D_003063E0[0] | D_003063F8[0];
}

extern u8 *D_0023BAB8;

s32 func_0058D4B0(s32 unused) {
    if (*(s32 *)(D_0023BAB8 + 0x10) & 0x20) {
        func_0058D440();
        return 1;
    }
    return 0;
}

s32 func_0058D4F0(s32 unused) {
    if (*(s32 *)(D_0023BAB8 + 0x10) & 0x10) {
        func_0058D450();
        return 1;
    }
    return 0;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0058D530(void) {
    func_0058D4B0(0);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void input_bit200_check_act_v2(void) {
    func_0058D4F0(0);
}

s32 cursor_index_step(u16 pad, s32 cur, s32 max) {
    if ((pad & 1) && cur != 0) {
        return cur - 1;
    }
    if ((pad & 2) && cur != max) {
        return cur + 1;
    }
    return cur;
}

void func_0058D630(void) {
}

void func_0058D640(void) {
    func_0058E290();
}

s8 func_0058D650(void) {
    D_0023C0D4 = func_001BAB70();
    return (s8) D_0023C0D4;
}

void clear_pause_work__Fv(void);

void func_0058D680(void) {
    D_0023C0D4 = 0;
    clear_pause_work__Fv();
}

void Net_fade_kill(void) {
    Ncm_spr_kill_all();
}

void func_0058D720(void) {
    Net_fade_kill();
}

void func_0058D730(void) {
}

void func_0058D740(void) {
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D750(void) {
    McActInit(1);
}

void func_0058D760(void) {
}

void Net_demo_camera_set(void) {
}

void empty_stub_f1a0(void) {
}

void func_0058DCD0(void) {
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x200;
}

void redraw_flags_set_bit2000(void) {
    D_0068C61C[0] |= 0x2000;
}

void func_0058DE60(void) {
    D_0068C61C[0] |= 0x04000000;
}

void func_0058DE80(void) {
    D_0068C61C[0] |= 0x10000;
}

void func_0058DEA0(void) {
    D_0068C61C[0] |= 0x20;
}

/* The network wrapper's two message queues of up to 8 entries each: a message id and its kind. */
typedef struct {
    u8 unk0[2];
    s8 countA;                  /* 0x02 */
    s8 countB;                  /* 0x03 */
    u8 unk4[0xC];
    u8 idA[8];                  /* 0x10 */
    u8 kindA[8];                /* 0x18 */
    u8 idB[8];                  /* 0x20 */
    u8 kindB[8];                /* 0x28 */
} NetMsgQueues;
extern NetMsgQueues D_0068C620;

void Ncm_err_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 3;
            D_0068C620.countB++;
        }
        break;
    }
}

void ui_menu_item_add_a(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 1;
            D_0068C620.countA++;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 1;
            D_0068C620.countB++;
        }
        break;
    }
}

void ui_menu_item_add_b(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 2;
            D_0068C620.countB++;
        }
        break;
    case 3:
    case 4:
    case 6:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 2;
            D_0068C620.countA++;
        }
        break;
    }
}

s32 func_0058E1D0(void) {
    return 0;
}

s32 func_0058E1E0(void) {
    return 1;
}

void func_0058E1F0(void) {
}

void func_0058E200(void) {
}

extern u32 D_003065DC[];
void *memset(void *, int, int);

void func_0058E210(void) {
    memset((void *)(D_003065DC[0] + 0x40000), 0, 0x1BEC);
}

int func_0058D420();

void func_0058E230(void) {
    if (D_0023C0D4 != 0) {
        if (D_0023C0D4 == 1) {
            if (func_0058D420(0) != 0) {
                D_0023C0D4 = 0;
            }
        } else if (func_0058D420(1) != 0) {
            D_0023C0D4 = 0;
        }
    }
}

extern s32 D_0068C700[];
void func_0019CD60(s32, s32 *);
void func_00195970(s32, s32);

s32 func_0058E7B0(s32 i) {
    s32 tex;

    tex = D_0068C700[i];
    if (tex == 0) {
        return 0;
    }
    func_0019CD60(1, &tex);
    func_00195970(4, tex);
    return 1;
}

s32 func_00591C00(void) {
    return 1;
}

void func_00591C10(void) {
}

void func_00591C20(void) {
}

s32 func_00593730(void) {
    return 1;
}

extern s8 D_0068C66C[], D_0068C66D[];
void func_001C0940(s32, s32);
s32 func_001C0C20(void);
s32 McActResult(void);

s32 func_00595220(void) {
    s32 r = 0;

    switch (D_0068C66C[0]) {
    case 0:
        func_001C0940(4, 1);
        D_0068C66C[0]++;
        break;
    case 1:
        if (func_001C0C20() == 0) {
            s32 err = McActResult();

            D_0068C66D[0] = 0;
            D_0068C66C[0] = 0;
            if (err == 0) {
                r = 1;
            } else {
                r = -1;
            }
        }
        break;
    }
    return r;
}

s32 func_00596D80(void) {
    return 1;
}

extern u8 D_0068C5F1[], D_0068C5F2[];
void func_001AA7C0(void);
void clr_set_work(void);
void func_00540190(void);
s32 ObjAttach_FreeUnkept(void);

s32 func_00598740(void) {
    s32 r = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        func_001AA7C0();
        break;
    case 1:
        if (--D_0068C5F2[0] == 0) {
            clr_set_work();
            D_0068C5F1[0]++;
            func_00540190();
        }
        break;
    case 2:
        r = ObjAttach_FreeUnkept();
        break;
    }
    return r;
}

s32 func_00598800(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_00598A70(void) {
    McActInit(1);
}

void func_00598A80(int a) {
    McActSave0Set(0, a, 0);
}

void func_00598A90(void) {
    McActMain();
    McActResult();
}

/* The same code as func_001B9060, other symbols. */
void func_00598AC0(s32 n) {
    func_1BE830(0, n);
}

void *memcpy(void *, const void *, int);
extern u8 D_0035E270[];
void check_sum_set_cn_file(void *);
void McActSaveSet(int, void *);

void ui_ctx_init_blob(void *dst) {
    memcpy(dst, D_0035E270, 0x1BEC);
    check_sum_set_cn_file(dst);
    McActSaveSet(0, dst);
}

void func_00598B20(void) {
    McActCheckSet();
}

void AdxVSyncCallBack__Fv(void) {
    McActFormatSet(0);
}

void func_00598B70(void) {
    func_001BF610();
}

void func_005996A0();

extern u8 D_005F80E0[], D_0035C580[];
void func_001A8E10(u8 *, u8 *, s32, s32);

void halt_baddata_stub(void) {
    func_001A8E10(D_005F80E0, D_0035C580, 2, 1);
}

/* The same code as func_00540080, other symbols. */
void func_00599570(Task *t) {
    switch (t->step) {
    case 0:
        func_005995C0(t);
        break;
    case 1:
        func_005996A0(t);
        break;
    }
}

void Obj_FreeAll(Task *t);

extern s32 D_0023C0EC, D_0023C0E8;
void func_00599EE0(void);
void func_00599E80(void);
void Obj_FreeUnkept(void);
void StageObj_FreeUnkept(void);
void func_00596CE0(void *);

void func_005996A0(void *a) {
    if (D_0023C0EC == 1) {
        D_0023C0E8++;
        if (D_0023C0E8 == 0x1A5E0) {
            func_00599EE0();
        }
        if (D_0023C0E8 == 0x1A5EA) {
            func_00599E80();
        }
    }
    Obj_FreeUnkept();
    StageObj_FreeUnkept();
    func_00596CE0(a);
}

/* The same code as func_00540080, other symbols. */
void func_00599730(Task *t) {
    switch (t->step) {
    case 0:
        func_00599780(t);
        break;
    case 1:
        Obj_FreeAll(t);
        break;
    }
}

void func_00599E80(void) {
    func_0034AA60();
    D_0023C0EC = 1;
    D_0023C0E8 = 1;
}
