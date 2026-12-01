// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsdmx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/mps.h"
#include "dw4/cri/mpsbits.h"


/* matching construct: hand search — int return type with no return value (implicit-int style); with void
   the epilogue restores are scheduled differently */
// src: DW4 src/cri/mpsdmx.c MPS_SetPesSw
int MPS_SetPesSw(MpsHn *mps, int sw) {
    if (MPSLIB_CheckHn(mps) != 0) {
        MPSLIB_SetErr(0, 0xFF020302);
        return;
    }
    mps->pesSw = sw;
}

void MPS_SetSysHdFn(MpsHn *mps, MpsSysHdFn fn, void *obj);

void MPS_SetAuxFn(MpsHn *mps, MpsCbFn fn, void *obj);

void MPS_SetPesFn(MpsHn *mps, MpsCbFn fn, void *obj);

int MPS_DecodeChunk(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);

int mpsdmx_DecodeUnit(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);

int mpsdmx_Decode(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);

void mpsdmx_ParsePack(MpsHn *mps, unsigned char *pos, int *len);
void mpsdmx_ParseSysHd(MpsHn *mps, unsigned char *pos, int *len);
void mpsdmx_ParsePes(MpsHn *mps, unsigned char *pos, int *len, int pesSw);

int mpsdmx_DecodeUnit(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);

void mpsdmx_ParsePack(MpsHn *mps, unsigned char *pos, int *len);

void mpsdmx_ParseSysHd(MpsHn *mps, unsigned char *pos, int *len);

void mpsdmx_ParsePes(MpsHn *mps, unsigned char *pos, int *len, int pesSw);

int MPS_GetStartCodeKind(unsigned char *p);

unsigned char *mpsdmx_SearchStartCode(unsigned char *p, int size, unsigned char code);

int MPS_IsMpeg1(unsigned char *buf, int size);

unsigned char *mpsdmx_SearchStartCode(unsigned char *p, int size, unsigned char code);

void mpsdmx_Init(void);

void mpsdmx_Finish(void);
