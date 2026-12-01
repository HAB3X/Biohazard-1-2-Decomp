// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define dvCiGetDvdLayer EVP_PKEY_assign
#define dvCiIsExistFcache EVP_PKEY_new
#define dvCiSetDvdLayer EVP_PKEY_reference_inc
#include "dw4/cri/adx_ps2.h"
#include "dw4/stdio.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/mfci.h"

extern volatile char adxrt_build[16];
extern volatile char adxrt_build_ver[29];

void adxps2_err_dvd(void *obj, const char *msg, int code);

void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm);

int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm);

int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen);

void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm);


// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) __asm__("SSL_EVP_PKEY_new");
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}


// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) __asm__("SSL_EVP_PKEY_reference_inc");
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}


// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) __asm__("SSL_EVP_PKEY_assign");
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

int ADXPS2_SeekDvd(int lsn);

void ADXT_StartMfs(void *adxt, void *addr, unsigned int size);

void ADXT_EntryMfs(void *adxt, void *addr, unsigned int size);

void *ADXF_OpenMfs(void *addr, unsigned int size, void *dir);

void ADXT_SetSrdRmodeSw(int sw);

int ADXT_GetSrdRmodeSw(void);
