// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_fini.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_fini.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/common_11.h"
#include "cri/adx_fini.h"

#include "cri/cri_adxf_2.h"
#include "cri/cri_xpts.h"

#include "cri/string_5.h"

extern Char8* volatile adxf_build;
extern Sint32 adxf_init_cnt;
ADX_FS adxf_obj[ADXF_OBJ_MAX] = {0};
ADXF_PTINFO* adxf_ptinfo[ADXF_PART_MAX] = {0};
Sint32 adxf_ocbi_fg = 0;
ADXF_CMD_HSTRY adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX] = {0};
Sint16 adxf_cmd_ncall[ADXF_CMD_NUM_MAX] = {0};
Sint32 adxf_hstry_no = 0;
Sint32 adxf_flno = 0;
ADXF adxf_ldptnw_hn = 0;
Sint32 adxf_ldptnw_ptid = 0;


/* Starts the part of the sound library that opens files, including files inside AFS archives. (An AFS archive is one
   big disc file holding many sounds; the game keeps its music and voices in them.) The first caller clears the
   records; later callers are only counted. ADXT_Init runs it when the game starts the sound library at start-up.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fini.c ADXF_Init
void ADXF_Init() {
    adxf_build;

    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        adxf_hstry_no = 0;
        adxf_ocbi_fg = 0;
        adxf_flno = 0;
        adxf_ldptnw_hn = NULL;
        adxf_ldptnw_ptid = -1;
    }

    adxf_init_cnt += 1;
}


/* Counts one user of the file part out. The last one closes every open file and clears the records.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fini.c ADXF_Finish
void ADXF_Finish() {
    if (--adxf_init_cnt == 0) {
        ADXF_CloseAll();
        adxf_ldptnw_ptid = -1;
        adxf_ldptnw_hn = NULL;
        adxf_flno = 0;
        adxf_ocbi_fg = 0;
        adxf_hstry_no = 0;
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_obj, 0, sizeof(adxf_obj));
    }
}
