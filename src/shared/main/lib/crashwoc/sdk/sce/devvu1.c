// cc: ee-gcc2.96 -O2 -G0
/* From Crash Bandicoot: The Wrath of Cortex's decomp (denzi-gh/crashwoc-decomp-ps2, GPL-3.0, used with the owner's permission; its licence is in LICENSE beside this file): src/sdk/sce/devvu1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceVu0MemReadQ func_001023C0

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    u_long128 vf[32];
    u_int status;
    u_int mac;
    u_int clipping;
    u_int r;
    u_int i;
    u_int q;
    u_int p;
    u_short vi[16];
} sceDevVu1Cnd;

typedef union {
    u_long128 qword;
    u_long dword[2];
    u_int word[4];
    u_short hword[8];
} Vu1RegData;

int sceVuCheckBusy(void);
void sceVu0MemWriteQ(u_short addr, Vu1RegData data);
Vu1RegData sceVu0MemReadQ(u_short addr);
int sceDevVu1Sync(void);
void sceDevVu1Exec(u_short addr);
u_short sceDevVu1GetTpc(void);

#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))

#define VU_FBRST "$vi28"
#define VU_VPU_STAT "$vi29"
#define VU_CMSAR1 "$vi31"

#define VU1_VF_ADDR       0x400 /* VU1 VF00..VF31 */
#define VU1_VI_ADDR       0x420 /* VU1 VI00..VI15 */
#define VU1_STATUS_ADDR   0x430
#define VU1_MAC_ADDR      0x431
#define VU1_CLIPPING_ADDR 0x432
#define VU1_R_ADDR        0x434
#define VU1_I_ADDR        0x435
#define VU1_Q_ADDR        0x436
#define VU1_P_ADDR        0x437
#define VU1_TPC_ADDR      0x43A /* VU1 TPC, mapped into VU0 register space */

int sceVuCheckBusy(void);

void sceVu0MemWriteQ(u_short addr, Vu1RegData data);

// src: CRASHWOC src/sdk/sce/devvu1.c sceVu0MemReadQ
Vu1RegData sceVu0MemReadQ(u_short addr) {
    Vu1RegData data;
    u_int saved_vi1;
    u_long128 saved_vf1;
    u_long128 value;

    __asm__ ("cfc2 %0, $vi1" : "=r" (saved_vi1));
    __asm__ ("qmfc2 %0, $vf1" : "=r" (saved_vf1));
    CTC2(addr, "$vi1");
    __asm__ volatile ("vlqi.xyzw $vf1, ($vi1++)");
    __asm__ volatile ("qmfc2 %0, $vf1" : "=r" (value));
    CTC2(saved_vi1, "$vi1");
    __asm__ volatile ("qmtc2 %0, $vf1" : : "r" (saved_vf1));
    data.qword = value;
    return data;
}

void sceDevVu1Reset(void);

int sceDevVu1Pause(void);

int sceDevVu1Continue(void);

void sceDevVu1PutDBit(int bit);

void sceDevVu1PutTBit(int bit);

int sceDevVu1GetDBit(void);

int sceDevVu1GetTBit(void);

int sceDevVu1Sync(void);

void sceDevVu1Exec(u_short addr);

u_short sceDevVu1GetTpc(void);

int sceDevVu1GetCnd(sceDevVu1Cnd *cnd);

int sceDevVu1PutCnd(sceDevVu1Cnd *cnd);
