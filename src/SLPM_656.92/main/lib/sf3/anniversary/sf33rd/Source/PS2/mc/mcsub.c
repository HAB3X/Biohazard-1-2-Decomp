// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/Source/PS2/mc/mcsub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define mc_act_format func_001C0760
#define mc_format func_001BF730
#include "sf3/sf33rd/Source/PS2/mc/mcsub.h"
#include "sf3/common.h"

#include "sf3/libmc.h"

#include "sf3/cri_adxt.h"

#include "sf3/stdio.h"
#include "sf3/string.h"

typedef void (*act_jmp_ptr)(memcard_work*);

void mc_act_stop(memcard_work* mw);
void mc_act_return(memcard_work* mw);
void mc_act_check(memcard_work* mw);
void mc_act_exist(memcard_work* mw);
void mc_act_load(memcard_work* mw);
void mc_act_save0(memcard_work* mw);
void mc_act_save(memcard_work* mw);
void mc_act_format(memcard_work* mw);
void mc_act_unformat(memcard_work* mw);
void mc_act_delete(memcard_work* mw);
void mc_act_remove(memcard_work* mw);
void mc_act_list(memcard_work* mw);

void day_of_week(memcard_date* md);
void mc_icon_sys_set(memcard_work* mw);

extern _memcard_file mc_file_game;

extern _memcard_file mc_file_sysdir;

extern _memcard_file mc_file_replay;

extern _memcard_file* mc_file_tbl[3];

extern act_jmp_ptr mc_act_jmp[11];

extern memcard_work MemcardWork;

extern sceMcTblGetDir mc_dir;
extern s8 mc_path[64];

void MemcardInit();

s32 mc_sync(memcard_work* mw);

s32 mc_check_card(memcard_work* mw);

s32 mc_check_file(memcard_work* mw);

s32 mc_read_file(memcard_work* mw);

s32 mc_mkdir(memcard_work* mw);

s32 mc_create_file(memcard_work* mw);

s32 mc_write_file(memcard_work* mw);

s32 mc_delete_file(memcard_work* mw);

s32 mc_format(memcard_work* mw);

s32 mc_unformat(memcard_work* mw);

s32 mc_delete_dir(memcard_work* mw);

s32 mc_get_dir(memcard_work* mw);

void McActInit(s32 file_type, s32 file_no);

void McActMain();

void McActStopSet();

void mc_act_stop(memcard_work* mw);

void mc_act_return(memcard_work* mw);


// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/mcsub.c McActCheckSet
void McActCheckSet() {
    memcard_work* mw = &MemcardWork;

    mw->act_no = 1;
    mw->result = -1;
    mw->r_no_0 = 0;
    mw->r_no_1 = 0;
    mw->port = 0;
}

void mc_act_check(memcard_work* mw);

void McActExistSet(s32 port, void* bufs);

void mc_act_exist(memcard_work* mw);

void McActLoadSet(s32 port, void* bufs);

void mc_act_load(memcard_work* mw);

void McActSave0Set(s32 port, void* bufs, s32 mode);

void mc_act_save0(memcard_work* mw);

void McActSaveSet(s32 port, void* bufs);

void mc_act_save(memcard_work* mw);

void McActFormatSet(s32 port);


// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/mcsub.c mc_act_format
void mc_act_format(memcard_work* mw) {
    switch (mw->r_no_0) {
    case 0:
        switch (mc_format(mw)) {
        case 0:
            mw->result = 0;
            break;

        case 1:
            mw->result = -0x100;
            break;
        }

        break;
    }

    mc_act_return(mw);
}

void mc_act_unformat(memcard_work* mw);

void mc_act_delete(memcard_work* mw);

void mc_act_remove(memcard_work* mw);

void mc_act_list(memcard_work* mw);

s32 McActResult();

s32 McActConChk(s32 port);

void McActNewClr();

s32 McActNewChk(s32 port);

s32 McActAvailSet(s32* ico);

void McActLastDate(memcard_date* date);

void McActZenNum(s32 num, s8* buf, s32 mode, s32 max);

void* McActIconTexAdrs(s32 file_type, s32 num);

void day_of_week(memcard_date* md);

void mc_icon_sys_set(memcard_work* mw);
