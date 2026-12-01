/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/mc/f_mc.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define MemcardWork D_00308D74

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/mcw.h"
extern u8 keep_rtc[8];
extern u8 info_attr[];
extern u8 mc_dir[];
extern char mc_path[];
extern char lit_421_00384300[], lit_422_00384308[], lit_423_00384310[];
void *memset();
void *memcpy();
int sceCdReadClock();
int sceMcInit();
int sceMcSync();
int sceMcGetInfo();
int sceMcGetDir(int, int, char *, unsigned, int, void *);
int sceMcOpen();
int sceMcRead();
int sceMcWrite();
int sceMcClose();
int sceMcMkdir();
int sceMcSetFileInfo();
int sceMcFormat();
int sceMcDelete();
void sceScfGetLocalTimefromRTC();
int sprintf();
int mc_sync();
#define BCD(x) (((x) & 0xF) + ((((s32)(x)) >> 4) & 0xF) * 10)

extern s8 adx_cont_flag;
extern char lit_421_00384300[], lit_422_00384308[], lit_423_00384310[], lit_808_00384318[];
void ADXM_Lock();
void ADXM_Unlock();
char *strcpy();
int strlen();
int mc_check_card();
int mc_check_file();
int mc_read_file();
int mc_write_file();
int mc_mkdir();
int mc_create_file();
int mc_attr_file();
int mc_format();
int mc_unformat();
int mc_delete_dir();
int mc_get_dir();
void McActStopSet();
void mc_act_return();
void mc_icon_sys_set();
extern void (*mc_act_jmp[])();
#define MCFI(f, i) ((MCF *)((i) * 16 + (u8 *)(f)))
#define MCFJ(f, i) ((MCF *)(((i) << 4) + (int)(f)))

void MemcardInit(void);

void McReadClock();

int mc_sync();

int mc_check_card();

int mc_check_file();

int mc_read_file();

int mc_mkdir();

int mc_create_file();

int mc_write_file();

int mc_attr_file();

int mc_format();

int mc_unformat();

int mc_delete_dir();

int mc_get_dir();

void McActInit();

void McActMain(void);

void McActStopSet(void);

void mc_act_stop(void);

void mc_act_return();

void McActCheckSet(void);

void mc_act_check();

void McActLoadSet();

void mc_act_load();

void McActSave0Set();

void mc_act_save0();

void McActSaveSet();

void mc_act_save();

void McActFormatSet();

void mc_act_format();

void mc_act_unformat();

void mc_act_delete();

void mc_act_remove();

void McActListSet();

void mc_act_list();

int McActResult(void);


// src: MH1 0x00280D00
int McActConChk(port)
int port; {
    return MemcardWork.state[port];
}

void McActNewClr(void);

int McActNewChk();

void McActAvailSet(s32 *img);

void mc_icon_sys_set();

