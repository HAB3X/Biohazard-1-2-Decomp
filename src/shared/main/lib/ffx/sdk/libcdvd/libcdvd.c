// cc: ee-gcc2.9-991111-01 -O2 -G0 -DINCLUDE_ASM_USE_MACRO_INC=0
/* From Final Fantasy X's decomp (khasinski/final-fantasy-x-decomp, used with the owner's permission): src/sdk/libcdvd/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_005663E8 _sceCd_ncmd_semid
#define D_005663F0 _sceCd_c_cb_sem
#define D_00566414 sceCdCbfunc_num
#define D_00567590 _sceCd_cd_ncmd
#define func_002E0790 _sceCd_cd_callback
#define func_002E0F98 _sceCd_ncmd_prechk
#define func_002E1108 sceCdNcmdDiskReady
#define func_002E1C70 sceCdStandby
#define func_002F8400 SignalSema
#define func_002FB4C8 sceSifCallRpc
#include "ffx/common.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/u5.h"

void func_002E06D0(u16 ms);

CdCallback func_002E0738(CdCallback cb);

void func_002E0790(volatile int *p);

void func_002E0830(void *arg);

int func_002E08F0(int prio, void *stack, int size);

void func_002E09C8(void *data);


extern s32 _m2c_func_002E0B00_D_005663D4 __asm__("D_005663D4");
extern s32 _m2c_func_002E0B00_D_005663E0 __asm__("D_005663E0");
extern s32 _m2c_func_002E0B00_D_005663E8 __asm__("_sceCd_ncmd_semid");
extern s32 _m2c_func_002E0B00_D_005663EC __asm__("D_005663EC");
extern s32 _m2c_func_002E0B00_D_00566414 __asm__("sceCdCbfunc_num");
void func_002E0B00(void);

void *func_002E0B80(void (*func)(int), int arg);

void func_002E0BF0(void);

s32 func_002E0C30(void);

typedef struct CdFileInfo {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} CdFileInfo;

typedef struct CdFileBuf {
    CdFileInfo info;
    char path[0x100];
    void *self;
} CdFileBuf;

extern int D_005663DC;
extern int D_005663F8;
extern int D_00566400;
extern int D_00566404;
extern int D_0056640C;
extern int D_00566410;
extern CdFileBuf D_0078D680;
extern int D_0078D7C0[];
extern int D_0078D800[];
extern int D_0078D828[];
extern int D_0078D850[];
extern int D_0078D880[];
extern int D_0078D890[];
extern char D_00576BF0[];
extern char D_00576C10[];
extern char D_00576C28[];
extern char D_00576C38[];
extern char D_00576C48[];
extern char D_00576D00[];
extern char D_00576D20[];
extern char D_00576D30[];
extern char D_00576D40[];
extern char D_00576D60[];
void func_002FAC88(int mode);
int func_002F8430(int sid);
int func_002FB2F8(void *cd, u32 sid, int mode);

int func_002E0C98(CdFileInfo *fp, const u8 *name);

extern int D_005663DC;
extern int D_005663F8;
extern char D_00576C60[];
extern char D_00576C88[];
void func_002FAC88(int mode);
int func_002F8430(int sid);
int func_002FB2F8(void *cd, u32 sid, int mode);

int func_002E0F98(int cmd);

int func_002E1108(void);

int func_002E11A0(int mode);

int func_002E1240(int mode);

extern int D_005663D8;
extern int D_00566408;
extern char D_00576CC0[];
extern char D_00576CE8[];

int func_002E12B0(int cmd);


int func_002E1700(int mode);

int func_002E18F8(int a);

int func_002E19C0(int lbn, int sectors, void *buf, R7CdMode *mode);

int func_002E1BA0(int lbn);

// src: FFX src/sdk/libcdvd/libcdvd.c func_002E1C70
s32 func_002E1C70(void) {
    if (func_002E1108() != 6) {
        if (func_002E0F98(0xA) != 0) {
            register s32 *p414 __asm__("$3");
            D_00566414 = 5;
            __asm__ volatile("" : "=r"(p414) : "0"(&D_00566414) : "$2");
            D_005663F0 = 1;
            if (func_002FB4C8(D_00567590, 6, 1, 0, 0, 0, 0, func_002E0790, p414) >= 0) {
                goto ret1;
            }
            {
                register s32 r2 __asm__("$2");
                __asm__ volatile("" : : "r"(r2) : "$3");
            }
            D_00566414 = 0;
            __asm__ volatile("" : : : "$2");
            __asm__ volatile("" : : : "$3");
            D_005663F0 = 0;
            func_002F8400(D_005663E8);
            goto block_6;
        }
block_6:
        return 0;
    }
    return 0;
ret1:
    return 1;
}

s32 func_002E1D20(void);

int func_002E1DD0(void);

int func_002E1E68(void);

int func_002E1F00(void);

int func_002E1FB8(void);

int func_002E2070(int *out);

int func_002E2128(R7Pair *out);
