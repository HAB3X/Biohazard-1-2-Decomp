// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"
#include "dw4/cri/sfd.h"

typedef struct SfdMpaHdr {
    unsigned char layer;
    unsigned char protection;
    unsigned char bitrate;
    unsigned char sfreq;
    unsigned char padding;
    unsigned char priv;
    unsigned char mode;
    unsigned char modeExt;
    unsigned char copyright;
    unsigned char original;
    unsigned char emphasis;
} SfdMpaHdr;

extern char sfmps_handler[];
extern char sfmpv_handler[];
extern int sfana_frame_rates[];
extern int sfana_mpa_nch[4];
extern int sfana_mpa_sfreqs[4];
extern int sfana_mpa_bitrates[4][16];
extern int sfana_mpa_frame_samples[4];
extern SfdMpaHdr sfana_mpa_hdr;
extern unsigned char sfana_adx_buf[2048];
extern SfdHdrInf sfana_hdr;

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_SetDflCreInf(SfdAnaInf *inf);
int sfana_ChkReserved(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate);
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr);
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind);
unsigned char *sfcre_GetPketData(unsigned char *pes, int size);
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf);
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size);
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p);
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);


/* Outbreak's takes the library's lock and drops a video too big for its decoder (1621 macroblocks and more) */
// src: DW4 src/cri/sfdana.c SFD_AnalyCreInf
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    int cs[4];

    SFLIB_LockCs(cs);
    sfcre_AnalyCreInf(buf, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->packSize == -1) {
        inf->found = 1;
    }
    if (inf->video == sfmpv_handler && ((inf->width + 15) / 16) * ((inf->height + 15) / 16) >= 0x655) {
        inf->video = 0;
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->isAv = 1;
    }
    SFLIB_UnlockCs(cs);
}

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);

void sfcre_SetDflCreInf(SfdAnaInf *inf);

int sfana_ChkReserved(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate);

void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);

void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf);

void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr);

void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf);

unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind);

unsigned char *sfcre_GetPketData(unsigned char *pes, int size);

int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf);

int SFCRE_AnalyMpaBitrate(unsigned char *p, int size);

int SFCRE_AnalyAauSiz(unsigned char *p, int size);

int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);

unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size);

void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p);

int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);
