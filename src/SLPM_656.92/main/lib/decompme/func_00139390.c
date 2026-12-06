// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/w9xhE): w9xhE.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SRD_GetStat srd_get_request_state_signed_byte
#define dvCiExecHndl dvci_update_handle_from_request_state
#define NULL 0

typedef char s8;

typedef int s32;

typedef signed int Sint32;

extern ;

typedef void* SRD;

void SRD_Destroy(SRD srd);

Sint32 SRD_GetStat(SRD srd);

void SVM_LockVar();

void SVM_UnlockVar();

typedef struct {
    /* 0x00 */ s8 used;
    /* 0x01 */ char pad1[1];
    /* 0x02 */ s8 unk2;                             /* inferred */
    /* 0x03 */ char pad3[9];                        /* maybe part of unk2[0xA]? */
    /* 0x0C */ s32 unkC;                            /* inferred */
    /* 0x10 */ s32 unk10;                           /* inferred */
    /* 0x14 */ s32 unk14;                           /* inferred */
    /* 0x18 */ char pad18[4];
    /* 0x1C */ SRD srd;                         /* inferred */
    /* 0x20 */ char pad20[0x28];                    /* maybe part of unk1C[0xB]? */
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

void dvCiExecHndl(DVG_CI dvg_ci);

// src: DECOMPME w9xhE.c dvCiExecHndl
void dvCiExecHndl(DVG_CI dvg_ci)  {
    if (dvg_ci->srd == NULL) {
        return;
    }
    
    SVM_LockVar();

    switch (SRD_GetStat(dvg_ci->srd)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;

    case 9:
        dvg_ci->unk2 = 3;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    case 3:
        dvg_ci->unk14 = dvg_ci->unk10;
        dvg_ci->unk2 = 1;
        dvg_ci->unkC += dvg_ci->unk10;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    case 0:
        dvg_ci->unk2 = 0;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;
    }

    SVM_UnlockVar();
}
